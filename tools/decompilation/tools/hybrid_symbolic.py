#!/usr/bin/env python3
"""Conservative MIPS-I leaf reconstruction and field-access evidence. Never promotes code."""
import argparse, collections, csv, json, re, sys
from pathlib import Path
from hybrid_match import Retail, fields, words, mnemonic, target, s16, hx, write_json, REG, SHA

MASK = 0xffffffff
# Expression nodes are immutable tuples; all arithmetic is uint32_t.
def const(x): return ('const', x & MASK)
def arg(n): return ('arg', n)
def binary(op,a,b):
    if a[0]=='const' and b[0]=='const': return const(calc(op,a[1],b[1]))
    if op in ('+','-','|','^','<<','>>','sra') and b==const(0): return a
    if op in ('+','|','^') and a==const(0): return b
    if op=='&' and b==const(MASK): return a
    if op in ('-','^','slt','sltu') and a==b: return const(0)
    return (op,a,b)
def calc(op,a,b):
    if op=='+': return (a+b)&MASK
    if op=='-': return (a-b)&MASK
    if op=='&': return a&b
    if op=='|': return a|b
    if op=='^': return a^b
    if op=='nor': return ~(a|b)&MASK
    if op=='<<': return (a<<(b&31))&MASK
    if op=='>>': return a>>(b&31)
    if op=='sra': return ((a if a<0x80000000 else a-2**32)>>(b&31))&MASK
    if op=='slt': return int((a^0x80000000)<(b^0x80000000))
    if op=='sltu': return int(a<b)
    raise ValueError(op)
def eval_expr(e,args):
    if e[0]=='const': return e[1]
    if e[0]=='arg': return args[e[1]]
    return calc(e[0],eval_expr(e[1],args),eval_expr(e[2],args))
def render_op(op,a,b):
    if op=='sra': return f'asr32({a}, {b})'
    if op=='slt': return f'((u32)(({a} ^ 0x80000000u) < ({b} ^ 0x80000000u)))'
    if op=='sltu': return f'((u32)({a} < {b}))'
    if op=='nor': return f'(~({a} | {b}))'
    if op in ('<<','>>'): return f'({a} {op} ({b} & 31u))'
    return f'({a} {op} {b})'
def expression(e):
    if e[0]=='const': return f'0x{e[1]:x}u'
    if e[0]=='arg': return f'a{e[1]}'
    return render_op(e[0],expression(e[1]),expression(e[2]))
def reconstruct(ws):
    """Only accept one straight-line integer-return leaf with trailing jr ra and delay slot."""
    if len(ws)<2 or len(ws)>128: raise ValueError('unsupported leaf length')
    if ws[-2]!=0x03e00008: raise ValueError('no terminal jr ra with delay slot')
    regs={0:const(0),**{i+4:arg(i) for i in range(4)}}
    def read(n):
        if n not in regs: raise ValueError(f'unknown incoming register {REG[n]}')
        return regs[n]
    def put(n,v):
        if n==0: return
        if n not in (2,*range(4,16),24,25): raise ValueError(f'non-supported register write {REG[n]}')
        regs[n]=v
    for idx,w in enumerate(ws):
        if idx==len(ws)-2 or w==0: continue
        op,s,t,d,sh,f,i=fields(w)
        if op==0 and f in (0,2,3): put(d,binary({0:'<<',2:'>>',3:'sra'}[f],read(t),const(sh)))
        elif op==0 and f in (4,6,7): put(d,binary({4:'<<',6:'>>',7:'sra'}[f],read(t),read(s)))
        elif op==0 and f in (33,35,36,37,38,39,42,43): put(d,binary({33:'+',35:'-',36:'&',37:'|',38:'^',39:'nor',42:'slt',43:'sltu'}[f],read(s),read(t)))
        elif op in (9,10,11,12,13,14): put(t,binary({9:'+',10:'slt',11:'sltu',12:'&',13:'|',14:'^'}[op],read(s),const(i if op>=12 else s16(i))))
        elif op==15 and s==0: put(t,const(i<<16))
        else: raise ValueError(f'unsupported instruction {idx}: {mnemonic(w)}')
    if 2 not in regs: raise ValueError('no defined scalar return')
    # Bound expression expansion, avoiding pathological DAG duplication.
    def size(e,limit):
        if limit<=0: raise ValueError('expression too large')
        if e[0] in ('arg','const'): return 1
        x=size(e[1],limit-1); return 1+x+size(e[2],limit-1-x)
    size(regs[2],4096)
    return regs[2]

def c_source(e,symbol,style):
    if not re.fullmatch(r'[A-Za-z_][A-Za-z0-9_]*',symbol): raise ValueError('invalid C identifier')
    pre='/* Generated hypothesis only: scalar MIPS-I leaf; not historical C. */\ntypedef unsigned int u32;\n'
    expr=expression(e)
    if 'asr32(' in expr:
        pre+='static inline u32 asr32(u32 a, u32 b) { b &= 31u; return (a >> b) | ((0u - (a >> 31u)) & ~(0xffffffffu >> b)); }\n'
    used={int(x) for x in re.findall(r'\ba([0-3])\b',expr)}
    params=', '.join(f'u32 a{i}' for i in range(max(used)+1)) if used else 'void'
    if style=='inline': body=f'    return {expr};\n'
    else:
        lines=[]; cache={}
        def emit(n):
            if n[0] in ('const','arg'): return expression(n)
            if n not in cache:
                a,b=emit(n[1]),emit(n[2]); v=f't{len(lines)}'; lines.append(f'    u32 {v} = {render_op(n[0],a,b)};'); cache[n]=v
            return cache[n]
        result=emit(e); body='\n'.join(lines)+f'\n    return {result};\n'
    return pre+f'u32 {symbol}({params}) {{\n{body}}}\n'

MEM={32:('read',1,'signed'),33:('read',2,'signed'),35:('read',4,'word'),36:('read',1,'unsigned'),37:('read',2,'unsigned'),40:('write',1,'byte'),41:('write',2,'half'),43:('write',4,'word')}
def control(w):
    op,s,t,d,sh,f,i=fields(w)
    return op in (1,2,3,4,5,6,7) or (op==0 and f in (8,9)) or (16<=op<=19 and s==8)
def field_evidence(ws,start):
    """Within-block origin tracking only. No inter-block propagation or type inference."""
    end=start+4*len(ws); leaders={start}; transfers=[]
    for idx,w in enumerate(ws):
        pc=start+idx*4
        if not control(w): continue
        dst=target(pc,w); slot=pc+4
        if dst is not None and start<=dst<end: leaders.add(dst)
        if pc+8<end: leaders.add(pc+8)
        transfers.append({'pc':hx(pc),'kind':mnemonic(w),'target':hx(dst) if dst is not None else None,'delay_slot_present':slot<end,'control_in_delay_slot':idx+1<len(ws) and control(ws[idx+1])})
    # A later instruction may branch back to entry: entry argument inference is then unsafe
    # for a joined block, so suppress provenance on all internal incoming targets, even entry.
    incoming={int(x['target'],16) for x in transfers if x['target'] is not None and start<=int(x['target'],16)<end}
    origins={}; pending=None; accesses=[]
    for idx,w in enumerate(ws):
        pc=start+idx*4; op,s,t,d,sh,f,i=fields(w)
        if pc in leaders:
            origins={0:('absolute',0)}
            if pc==start and pc not in incoming: origins.update({i+4:(f'arg{i}',0) for i in range(4)}); origins[29]=('entry_sp',0)
            pending=None
        # MIPS load delay: the immediately following instruction sees the pre-load value.
        old=origins.copy(); writes={}; load=None
        if op in MEM:
            mode,width,ext=MEM[op]; origin,delta=old.get(s,('unknown',0)); offset=s16(i)
            accesses.append({'pc':hx(pc),'base_register':REG[s],'raw_offset':offset,'origin':origin,'origin_offset':((delta+offset)&MASK) if origin=='absolute' else delta+offset if origin!='unknown' else None,'mode':mode,'width':width,'extension':ext})
            if mode=='read' and t: load=t
        elif op in (34,38):
            if t: load=t
        elif w==0: pass
        elif op==15: writes[t]=('absolute',i<<16)
        elif op==9 and s in old:
            k,v=old[s]; writes[t]=(k,(v+s16(i))&MASK if k=='absolute' else v+s16(i))
        elif op==13 and s in old and old[s][0]=='absolute': writes[t]=('absolute',old[s][1]|i)
        elif op==0 and f in (33,37) and (s==0 or t==0): writes[d]=old.get(t if s==0 else s)
        elif control(w):
            if mnemonic(w) in ('jal','jalr','bltzal','bgezal'): writes[31 if op!=0 else d]=None
        elif op in (8,9,10,11,12,13,14): writes[t]=None
        elif op==0 and f in (0,2,3,4,6,7,16,18,32,33,34,35,36,37,38,39,42,43): writes[d]=None
        elif op in (42,46) or 56<=op<=59: pass # stores have no GPR destination
        else: # unknown/coprocessor operations: discard inferred origins rather than guess
            writes.update({r:None for r in origins if r})
        if pending is not None: origins.pop(pending,None)
        for reg,val in writes.items():
            if reg:
                if val is None: origins.pop(reg,None)
                else: origins[reg]=val
        pending=load
    return {'blocks':len(leaders),'transfers':transfers,'accesses':accesses}

def scan(rt,out,only=None):
    out=Path(out); out.mkdir(parents=True,exist_ok=False); rows=[]; mem=[]; clusters=collections.defaultdict(list); candidates=out/'candidates'; candidates.mkdir()
    ranges=[rt.section(only)] if only else [r for r in rt.rows if r['kind']=='asm']
    for r in ranges:
        ws=words(rt.bytes(r)); evidence=field_evidence(ws,r['start']); addr=hx(r['start']); symbol='candidate_'+addr[2:]
        row={'name':r['name'],'address':addr,'bytes':len(ws)*4,'blocks':evidence['blocks'],'transfers':len(evidence['transfers']),'memory_accesses':len(evidence['accesses'])}
        try:
            e=reconstruct(ws); row.update(status='generated',reason='',symbol=symbol)
            for style in ('inline','ssa'): (candidates/f'{symbol}_{style}.c').write_text(c_source(e,symbol,style))
        except ValueError as exc: row.update(status='unsupported',reason=str(exc),symbol='')
        rows.append(row)
        for a in evidence['accesses']:
            mem.append({'function':r['name'],'address':addr,**a})
            if a['origin'].startswith('arg'):
                clusters[(addr,r['name'],a['origin'],a['origin_offset'])].append(a)
    def table(name,items,fields):
        with (out/name).open('w',newline='') as f:
            w=csv.DictWriter(f,fieldnames=fields); w.writeheader(); w.writerows(items)
    table('leaf_inventory.csv',rows,list(rows[0])); table('memory_accesses.csv',mem,['function','address','pc','base_register','raw_offset','origin','origin_offset','mode','width','extension'])
    fields_rows=[dict(address=k[0],function=k[1],argument=k[2],offset=k[3],accesses=len(v),widths=';'.join(map(str,sorted({a['width'] for a in v}))),modes=';'.join(sorted({a['mode'] for a in v}))) for k,v in sorted(clusters.items())]
    table('argument_fields.csv',fields_rows,['address','function','argument','offset','accesses','widths','modes'])
    if only: write_json(out/'control_flow.json',evidence)
    generated=[r for r in rows if r['status']=='generated']; summary={'retail_sha256':SHA,'layout_sha256':rt.layout_sha256,'ranges':len(rows),'generated_ranges':len(generated),'generated_bytes':sum(r['bytes'] for r in generated),'candidate_files':2*len(generated),'memory_accesses':len(mem),'argument_relative_accesses':sum(a['origin'].startswith('arg') for a in mem),'argument_field_groups':len(fields_rows),'scope':'Heuristic evidence; no promotions. C restricted to side-effect-free scalar straight-line leaves.'}
    write_json(out/'summary.json',summary); return summary

def main():
    p=argparse.ArgumentParser(description=__doc__); p.add_argument('--baserom',required=True); p.add_argument('--layout',required=True); p.add_argument('--target'); p.add_argument('--out',required=True); a=p.parse_args()
    try: print(json.dumps(scan(Retail(a.baserom,a.layout),a.out,a.target),indent=2)); return 0
    except (OSError,ValueError,KeyError) as e: print(f'error: {e}',file=sys.stderr); return 2
if __name__=='__main__': raise SystemExit(main())

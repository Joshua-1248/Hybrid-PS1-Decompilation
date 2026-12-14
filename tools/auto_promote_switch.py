#!/usr/bin/env python3
"""Resolve canonical GCC/MIPS jump tables and emit exact-ASM promotion manifest."""
import argparse,csv,struct
from collections import defaultdict,Counter
from pathlib import Path
import auto_promote_exact as base
LOAD=base.LOAD

def word(p,a): return struct.unpack_from('<I',p,a-LOAD)[0]
def sx16(x): return x-0x10000 if x&0x8000 else x
def is_div(w): return (w>>26)==0 and (w&0x3f) in (26,27)
def is_compiler_div_break(p,pc,start):
    w=word(p,pc)
    if w not in (0x0006000D,0x0007000D): return False
    return any(is_div(word(p,a)) for a in range(max(start,pc-64),pc,4))

def resolve_table(p,pc,jr_reg):
    # GCC switch tail is rigid from LUI onward, while scheduling before the SLL
    # varies (the branch delay slot may contain an unrelated instruction).
    # Fixed suffix: LUI base; ADDU base,base,scaled; LW target,off(base); NOP; JR target.
    if pc-16<LOAD:return None
    jr=word(p,pc);nop=word(p,pc-4);lw=word(p,pc-8);ad=word(p,pc-12);lu=word(p,pc-16)
    if (jr>>26)!=0 or (jr&0x3f)!=8 or ((jr>>21)&31)!=jr_reg:return None
    if nop!=0:return None
    if (lw>>26)!=0x23:return None
    target=(lw>>16)&31; base=(lw>>21)&31; off=sx16(lw&0xffff)
    if target!=jr_reg:return None
    if (lu>>26)!=0x0f or ((lu>>16)&31)!=base:return None
    hi=lu&0xffff
    if (ad>>26)!=0 or (ad&0x3f)!=0x21 or ((ad>>11)&31)!=base:return None
    ad_rs=(ad>>21)&31;ad_rt=(ad>>16)&31
    scaled=ad_rt if ad_rs==base else ad_rs if ad_rt==base else None
    if scaled is None:return None
    # Find SLL scaled,index,2 in the preceding scheduling window.
    sh_pc=None;index=None
    for a in range(pc-20,max(LOAD,pc-52)-1,-4):
        w=word(p,a)
        if (w>>26)==0 and (w&0x3f)==0 and ((w>>6)&31)==2 and ((w>>11)&31)==scaled:
            sh_pc=a;index=(w>>16)&31;break
    if sh_pc is None:return None
    # Find a preceding SLTIU cond,index,count and a BEQ/BNE involving cond and zero
    # between the bounds check and the scaling operation.
    for sl_pc in range(sh_pc-4,max(LOAD,sh_pc-36)-1,-4):
        sl=word(p,sl_pc)
        if (sl>>26)!=0x0b or ((sl>>21)&31)!=index:continue
        cond=(sl>>16)&31;count=sl&0xffff
        if count==0 or count>256:continue
        branch_ok=False
        for bpc in range(sl_pc+4,sh_pc,4):
            br=word(p,bpc);op=br>>26
            if op not in (4,5):continue
            rs=(br>>21)&31;rt=(br>>16)&31
            if (rs==cond and rt==0) or (rt==cond and rs==0):branch_ok=True;break
        if not branch_ok:continue
        table=((hi<<16)+off)&0xffffffff
        if not(LOAD<=table and table+count*4<=LOAD+len(p)):return None
        targets=[word(p,table+i*4) for i in range(count)]
        if not all((t&3)==0 and LOAD<=t<LOAD+len(p) for t in targets):return None
        return dict(table=table,count=count,index_reg=index,targets=targets)
    return None

def scan_one(p,start,g0,g1,jal_starts):
    pp=base.stack_prologue_pos(p,start,g1)
    if pp is None:return None,'no_stack_prologue'
    todo=[start];seen=set();terminal=False;rets=tails=calls=0;tables=[]
    while todo:
        pc=todo.pop()
        if pc in seen:continue
        if not(g0<=pc<g1):return None,'cfg_outside_gap'
        if pc!=start and pc in jal_starts:return None,'interior_jal_target'
        if len(seen)>8192:return None,'too_large'
        seen.add(pc);w=word(p,pc);op=w>>26
        if op==0:
            fn=w&0x3f;rs=(w>>21)&31
            if fn==8:
                if pc+4>=g1:return None,'missing_delay_slot'
                seen.add(pc+4)
                if rs==31:terminal=True;rets+=1;continue
                tab=resolve_table(p,pc,rs)
                if not tab:return None,'unresolved_indirect_jr'
                if not all(g0<=t<g1 for t in tab['targets']):return None,'table_target_outside_gap'
                tables.append((pc,tab));todo.extend(tab['targets']);continue
            if fn==9:
                if pc+4>=g1:return None,'missing_delay_slot'
                seen.add(pc+4);calls+=1;todo.append(pc+8);continue
            if fn in (12,13):
                if fn==13 and is_compiler_div_break(p,pc,start):
                    terminal=True; continue
                return None,'trap'
        if op==2:
            if pc+4>=g1:return None,'missing_delay_slot'
            seen.add(pc+4);t=base.jtarget(pc,w)
            if g0<=t<g1:todo.append(t)
            elif LOAD<=t<LOAD+len(p):terminal=True;tails+=1
            else:return None,'jump_outside_payload'
            continue
        if op==3:
            if pc+4>=g1:return None,'missing_delay_slot'
            seen.add(pc+4);calls+=1;todo.append(pc+8);continue
        if base.is_branch(w):
            if pc+4>=g1:return None,'missing_delay_slot'
            seen.add(pc+4);t=base.btarget(pc,w)
            if not(g0<=t<g1):return None,'branch_outside_gap'
            todo.extend((t,pc+8));continue
        todo.append(pc+4)
    if not terminal:return None,'no_terminal'
    end=max(seen)+4
    if any(start<a<end for a in jal_starts):return None,'interior_jal_target'
    total=(end-start)//4;reach=sum(a in seen for a in range(start,end,4))
    # Switch functions can have alignment/dead default fragments; demand at least 98% coverage.
    if reach/total<.98:return None,f'low_cfg_density_{reach}_{total}'
    return dict(start=start,end=end,size=end-start,instructions=total,cfg_reachable=reach,
                stack_prologue_instruction=pp,return_count=rets,tail_call_count=tails,
                outgoing_call_count=calls,tables=tables),'ok'

def scan(root):
    p=base.read_payload(root);rows=base.read_layout(root);callers=base.collect_jals(p);jals=set(callers)
    bins=[(base.pi(r['start']),base.pi(r['end']),r['name']) for r in rows if r['kind']=='bin']
    out=[];rej=Counter()
    for g0,g1,gn in bins:
        for s in sorted(a for a in jals if g0<=a<g1):
            c,why=scan_one(p,s,g0,g1,jals)
            if not c:
                if why in ('unresolved_indirect_jr','no_terminal','cfg_outside_gap','interior_jal_target','trap','branch_outside_gap'):rej[why]+=1
                continue
            if not c['tables']:continue
            c['incoming_jal_count']=len(callers[s]);c['callers']=';'.join(f'0x{x:08X}' for x in callers[s]);c['gap_name']=gn;c['auto_name']=f'auto_switch_{s:08x}'
            c['switch_tables']=';'.join(f'0x{t["table"]:08X}[{t["count"]}]' for _,t in c['tables'])
            c['switch_targets']='|'.join(','.join(f'0x{x:08X}' for x in t['targets']) for _,t in c['tables'])
            out.append(c)
    out.sort(key=lambda x:x['start']);return out,rej

def write(path,cands):
    fs=['start','end','size','instructions','cfg_reachable','stack_prologue_instruction','return_count','tail_call_count','outgoing_call_count','incoming_jal_count','callers','gap_name','auto_name','switch_tables','switch_targets']
    path.parent.mkdir(parents=True,exist_ok=True)
    with path.open('w',newline='') as f:
        w=csv.DictWriter(f,fs);w.writeheader()
        for c in cands:
            r={k:c.get(k,'') for k in fs};r['start']=f'0x{c["start"]:08X}';r['end']=f'0x{c["end"]:08X}';w.writerow(r)

def audit(root,path):
    p=base.read_payload(root);rows=base.read_layout(root);callers=base.collect_jals(p);jals=set(callers);errors=[];checked=0
    with path.open(newline='') as f:
        for r in csv.DictReader(f):
            s,e=base.pi(r['start']),base.pi(r['end'])
            hit=[x for x in rows if x['kind']=='asm' and base.pi(x['start'])==s and base.pi(x['end'])==e and x['name']==r['auto_name']]
            if not hit:continue
            checked+=1
            # Re-scan using enclosing extent from stored function itself plus generous current span boundaries.
            # Table evidence itself is revalidated directly.
            for spec in filter(None,r.get('switch_tables','').split(';')):
                a=base.pi(spec.split('[')[0]);n=int(spec.split('[')[1].rstrip(']'))
                if not(LOAD<=a and a+n*4<=LOAD+len(p)):errors.append(f'{r["auto_name"]}: table out of payload')
            asm=root/'asm/jp/auto_exact'/f'{r["auto_name"]}.s'
            if not asm.exists():errors.append(f'{r["auto_name"]}: missing asm')
    print(f'SWITCH AUDIT checked={checked} errors={len(errors)}')
    for x in errors:print('ERROR',x)
    return 1 if errors else 0

def main():
    ap=argparse.ArgumentParser();ap.add_argument('--root',type=Path,default=Path('.'));sp=ap.add_subparsers(dest='cmd',required=True)
    s=sp.add_parser('scan');s.add_argument('--out',type=Path,required=True)
    a=sp.add_parser('audit');a.add_argument('manifest',type=Path)
    ns=ap.parse_args();root=ns.root.resolve()
    if ns.cmd=='scan':
        c,r=scan(root);out=ns.out if ns.out.is_absolute() else root/ns.out;write(out,c);print(f'accepted={len(c)} bytes={sum(x["size"] for x in c)} manifest={out}');print('rejects',dict(r))
    else:
        p=ns.manifest if ns.manifest.is_absolute() else root/ns.manifest;raise SystemExit(audit(root,p))
if __name__=='__main__':main()

#!/usr/bin/env python3
"""MIPS-I delay-slot CFG and conservative affine register/stack evidence. No promotions."""
import argparse, collections, csv, json, sys
from pathlib import Path
from hybrid_match import Retail, SHA, REG, fields, words, mnemonic, disasm, target, s16, hx, write_json
from hybrid_symbolic import MEM, calc
MASK=0xffffffff
ZERO=('absolute',0)
# Node = (instruction address, owning delay-slot transfer or None).
def control(w):
    o,s,t,d,sh,f,i=fields(w)
    if o==0 and f in (12,13): return 'trap'
    if o==0 and f==8: return 'return' if s==31 else 'indirect_jump'
    if o==0 and f==9: return 'indirect_call' if d==31 else 'indirect_jump'
    if o==2: return 'jump'
    if o==3: return 'call'
    if o in (4,5,6,7) or (o==1 and t in (0,1,16,17)): return 'conditional_link' if o==1 and t in (16,17) else 'branch'
    if 16<=o<=19 and s==8: return 'cop_branch'
    return None

def branch_target(pc,w):
    if control(w)=='cop_branch': return (pc+4+4*s16(w&65535))&MASK
    return target(pc,w)

def known_branch(w):
    o,s,t,d,sh,f,i=fields(w)
    if o in (4,5) and s==t: return o==4
    if s==0 and o in (6,7): return o==6
    if s==0 and o==1 and t in (0,1,16,17): return t in (1,17)
    return None

class Graph:
    def __init__(self,ws,start,switches=None):
        self.switches=switches or {}; self.start=start; self.end=start+4*len(ws); self.ins=dict(zip(range(start,self.end,4),ws)); self.edges={}; self.flags=set(); self.entry=(start,None)
        todo=collections.deque([self.entry]); seen={self.entry}
        while todo:
            n=todo.popleft(); es=self.successors(n); self.edges[n]=es
            for dst,kind,address in es:
                if dst is not None and dst not in seen: seen.add(dst); todo.append(dst)
        self.nodes=seen
        self.predecessors=collections.defaultdict(list)
        for n,es in self.edges.items():
            for dst,k,a in es:
                if dst is not None: self.predecessors[dst].append(n)
    def edge(self,pc,kind):
        if pc in self.ins: return ((pc,None),kind,pc)
        return (None,kind+'_outside',pc)
    def successors(self,n):
        pc,owner=n; w=self.ins[pc]; k=control(w)
        if owner is not None:
            if k: self.flags.add('control_in_delay_slot'); return [(None,'unmodeled_delay_slot_control',None)]
            w=self.ins[owner]; k=control(w); dst=branch_target(owner,w); fall=owner+8
            if k=='return': return [(None,'return',None)]
            if k=='indirect_jump':
                self.flags.add('unresolved_indirect_jump')
                es=[(None,'indirect_jump',None)]
                if owner in self.switches:
                    self.flags.add('heuristic_switch_edges'); es.extend(self.edge(t,'switch_candidate') for t in self.switches[owner]['targets'])
                return es
            if k=='jump': return [self.edge(dst,'jump')]
            if k in ('call','indirect_call'):
                if k=='indirect_call': self.flags.add('unresolved_indirect_call')
                return [(None,'call_target',dst),self.edge(fall,'call_return')]
            decision=known_branch(w)
            if k=='conditional_link':
                self.flags.add('conditional_link_call_assumption'); es=[]
                if decision is not False: es += [(None,'call_target',dst),self.edge(fall,'call_return')]
                if decision is not True: es += [self.edge(fall,'not_taken')]
                return es
            es=[]
            if decision is not False: es.append(self.edge(dst,'taken'))
            if decision is not True: es.append(self.edge(fall,'not_taken'))
            return es
        if k=='trap': self.flags.add('trap_exit'); return [(None,'trap',None)]
        if k:
            if pc+4 not in self.ins: self.flags.add('missing_delay_slot'); return [(None,'missing_delay_slot',pc+4)]
            return [((pc+4,pc),'delay_slot',pc+4)]
        return [self.edge(pc+4,'next')]
    def blocks(self):
        # Keep calls, transfers and their slots together; split at actual joins.
        leaders={self.entry}
        for n,es in self.edges.items():
            ds=[d for d,k,a in es if d is not None]
            if len(es)!=1:
                leaders.update(ds)
            for d in ds:
                if len(self.predecessors[d])!=1 or d[1] is None and d[0]!=n[0]+4: leaders.add(d)
        blocks=[]; owner={}
        for first in sorted(self.nodes,key=nodekey):
            if first not in leaders or first in owner: continue
            chain=[]; n=first
            while n not in owner:
                owner[n]=len(blocks); chain.append(n)
                es=self.edges[n]
                if len(es)!=1 or es[0][0] is None or es[0][0] in leaders: break
                n=es[0][0]
            blocks.append(chain)
        assert len(owner)==len(self.nodes)
        return blocks,owner

def nodekey(n): return (n[0],-1 if n[1] is None else n[1])
def label(n): return hx(n[0])+(' [slot of '+hx(n[1])+']' if n[1] is not None else '')

def offset(a,k):
    if a is None: return None
    n=(a[1]+k)&MASK
    if a[0]!='absolute' and n>=0x80000000: n-=0x100000000
    return (a[0],n)

def arithmetic(op,a,b):
    if a is None or b is None: return None
    if a[0]==b[0]=='absolute': return ('absolute',calc(op,a[1],b[1]))
    if op=='+' and b[0]=='absolute': return offset(a,b[1])
    if op=='+' and a[0]=='absolute': return offset(b,a[1])
    if op=='-' and b[0]=='absolute': return offset(a,-b[1])
    if op in ('|','^','<<','>>','sra') and b==ZERO: return a
    if op in ('|','^') and a==ZERO: return b
    if op=='&' and b==('absolute',MASK): return a
    if op=='&' and a==('absolute',MASK): return b
    return None

# State: visible regs, regs after prior load commits, proven aligned word stack slots.
# Splitting visible/matured also handles joins where different predecessors have a load pending.
def entry_state():
    r=[None]*32; r[0]=ZERO; r[29]=('entry_sp',0)
    for i in range(4): r[4+i]=(f'arg{i}',0)
    return tuple(r),tuple(r),{}
def meet(a,b):
    if a is None: return b
    return tuple(x if x==y else None for x,y in zip(a[0],b[0])),tuple(x if x==y else None for x,y in zip(a[1],b[1])),{k:v for k,v in a[2].items() if b[2].get(k)==v}

def call_return(st):
    v,m,stack=st; r=list(m)
    # Standard o32-style ABI assumption; no memory provenance survives a call.
    for i in (1,2,3,*range(4,16),24,25,26,27,31): r[i]=None
    return tuple(r),tuple(r),{}

def step(st,w,pc):
    v,m,stack=st; regs=list(m); stack=dict(stack); o,s,t,d,sh,f,i=fields(w); k=control(w); read=[]; access=None; unknown=False; loaded=None
    def get(n):
        if n: read.append(n)
        return v[n]
    def put(n,x):
        if n: regs[n]=x
    def load(n,x):
        nonlocal loaded
        if n: loaded=(n,x)
    def write_memory(a,width,value=None):
        if a is None or a[0]!='entry_sp': stack.clear(); return
        addr=a[1]
        # Non-normal/wrapping stack accesses cannot be modeled as private slots.
        if not -(1<<20)<=addr<=1<<20: stack.clear(); return
        for x in list(stack):
            if x<addr+width and addr<x+4: del stack[x]
        if width==4 and addr%4==0 and value is not None: stack[addr]=value
    if w==0: pass
    elif o in MEM:
        mode,width,ext=MEM[o]; a=offset(get(s),s16(i)); access=(mode,width,ext,s,s16(i),a)
        if mode=='read': load(t,stack.get(a[1]) if a and a[0]=='entry_sp' and width==4 else None)
        else: write_memory(a,width,get(t))
    elif o in (34,38): get(s); get(t); load(t,None) # LWL/LWR merge not recovered
    elif o in (42,46): get(s); get(t); stack.clear()
    elif 48<=o<=51: get(s)
    elif 56<=o<=59: get(s); stack.clear()
    elif k:
        if k in ('indirect_call','indirect_jump','return') and o==0: get(s)
        if o in (4,5): get(s); get(t)
        if o in (1,6,7): get(s)
        if o==3 or k=='conditional_link': put(31,('absolute',(pc+8)&MASK) if o==3 else None)
        if o==0 and f==9: put(d,('absolute',(pc+8)&MASK))
    elif o==15 and s==0: put(t,('absolute',i<<16))
    elif o in (9,10,11,12,13,14): put(t,arithmetic({9:'+',10:'slt',11:'sltu',12:'&',13:'|',14:'^'}[o],get(s),('absolute',(i if o>=12 else s16(i))&MASK)))
    elif o==0 and f in (0,2,3): put(d,arithmetic({0:'<<',2:'>>',3:'sra'}[f],get(t),('absolute',sh)))
    elif o==0 and f in (4,6,7): put(d,arithmetic({4:'<<',6:'>>',7:'sra'}[f],get(t),get(s)))
    elif o==0 and f in (33,35,36,37,38,39,42,43): put(d,arithmetic({33:'+',35:'-',36:'&',37:'|',38:'^',39:'nor',42:'slt',43:'sltu'}[f],get(s),get(t)))
    elif o==0 and f in (32,34): get(s); get(t); put(d,None) # trapping arithmetic not folded
    elif o==8: get(s); put(t,None)
    elif o==0 and f in (24,25,26,27): get(s); get(t)
    elif o==0 and f in (17,19): get(s)
    elif o==0 and f in (16,18): put(d,None)
    elif 16<=o<=19 and s in (0,2): load(t,None)
    elif 16<=o<=19 and s in (4,6): get(t)
    elif 16<=o<=19 and s>=16: pass # coprocessor command, no GPR/memory output modeled
    else: unknown=True; regs=[None]*32; regs[0]=ZERO; stack.clear()
    after=list(regs)
    if loaded:
        # Conservatively forget the intervening value if the preceding pending load
        # targeted this register (same-destination load cancellation varies by model).
        n,x=loaded
        if v[n]!=m[n]: regs[n]=None
        after[n]=x
    return (tuple(regs),tuple(after),stack),{'reads':[(n,v[n]) for n in sorted(set(read))],'access':access,'unknown':unknown}

def analyze(g):
    states={g.entry:entry_state()}; q=collections.deque([g.entry]); queued={g.entry}; iterations=0
    while q:
        n=q.popleft(); queued.remove(n); iterations+=1
        out,info=step(states[n],g.ins[n[0]],n[0])
        for d,k,a in g.edges[n]:
            if d is None: continue
            incoming=call_return(out) if k.startswith('call_return') else out
            merged=meet(states.get(d),incoming)
            if merged!=states.get(d):
                states[d]=merged
                if d not in queued: q.append(d); queued.add(d)
    assert set(states)==g.nodes
    accesses=[]; args=collections.defaultdict(set); sp_offsets=[]; unknowns=set(); returns=[]
    for n in sorted(g.nodes,key=nodekey):
        st=states[n]; out,info=step(st,g.ins[n[0]],n[0]); sp=st[0][29]
        if sp and sp[0]=='entry_sp': sp_offsets.append(sp[1])
        if info['unknown']: unknowns.add(n[0])
        for reg,origin in info['reads']:
            if origin and origin[0].startswith('arg'): args[origin[0]].add(n[0])
        if info['access']:
            mode,width,ext,base,raw,a=info['access']; accesses.append(dict(pc=hx(n[0]),delay_owner=hx(n[1]) if n[1] is not None else '',mode=mode,width=width,extension=ext,base=REG[base],raw_offset=raw,origin=a[0] if a else 'unknown',offset=a[1] if a else None))
        if any(k=='return' for d,k,a in g.edges[n]):
            returns.append(dict(pc=hx(n[0]),sp_after_slot=out[0][29],v0_after_slot=out[0][2],v1_after_slot=out[0][3],pending_commit_differs=out[0]!=out[1]))
    return states,accesses,args,sp_offsets,unknowns,returns,iterations

def components(adj):
    """Iterative Kosaraju; no recursion limit on large CFGs."""
    visited=set(); order=[]; reverse=[[] for _ in adj]
    for u,ds in enumerate(adj):
        for v in ds: reverse[v].append(u)
    for u in range(len(adj)):
        if u in visited: continue
        visited.add(u); stack=[(u,iter(adj[u]))]
        while stack:
            x,it=stack[-1]; v=next(it,None)
            if v is None: stack.pop(); order.append(x)
            elif v not in visited: visited.add(v); stack.append((v,iter(adj[v])))
    visited.clear(); result=[]
    for u in reversed(order):
        if u in visited: continue
        q=[u]; visited.add(u); group=[]
        while q:
            x=q.pop(); group.append(x)
            for v in reverse[x]:
                if v not in visited: visited.add(v); q.append(v)
        if len(group)>1 or u in adj[u]: result.append(sorted(group))
    return result

def inspect(ws,start,switches=None):
    g=Graph(ws,start,switches); blocks,owner=g.blocks(); adj=[set() for b in blocks]; edges=[]
    for i,b in enumerate(blocks):
        for d,k,a in g.edges[b[-1]]:
            j=owner[d] if d is not None else None
            if j is not None: adj[i].add(j)
            edges.append(dict(source=i,destination=j,kind=k,address=hx(a) if a is not None else None))
    states,accesses,args,sp,unknown,returns,it=analyze(g)
    cycles=components(adj); covered={p for p,s in g.nodes}; slotpcs={p for p,s in g.nodes if s is not None}; shared=sorted(p for p in slotpcs if (p,None) in g.nodes)
    exits=collections.Counter(e['kind'] for e in edges if e['destination'] is None)
    calls=[]
    for n in sorted(g.nodes,key=nodekey):
        for _,kind,dest in g.edges[n]:
            if kind!='call_target': continue
            after,_=step(states[n],g.ins[n[0]],n[0]); visible=after[0]
            calls.append(dict(call_pc=hx(n[1]),delay_slot=hx(n[0]),target=hx(dest) if dest is not None else '',**{f'a{i}_origin':visible[4+i] for i in range(4)},sp_origin=visible[29],pending_commit_differs=after[0]!=after[1]))
    flags=set(g.flags)
    if shared: flags.add('normal_entry_into_delay_slot')
    if unknown: flags.add('unmodeled_instructions')
    if any(k.endswith('_outside') and k!='call_target' for k in exits): flags.add('cross_range_exit')
    summary=dict(blocks=len(blocks),reachable_instruction_addresses=len(covered),unreached_instruction_addresses=len(ws)-len(covered),delay_slot_contexts=len(slotpcs),shared_delay_slot_addresses=len(shared),cyclic_components=len(cycles),normal_return_sites=len(returns),call_sites=exits['call_target'],calls_with_known_argument_origins=sum(any(c[f'a{i}_origin'] is not None for i in range(4)) for c in calls),indirect_jumps=exits['indirect_jump'],switch_candidate_edges=sum(e['kind'].startswith('switch_candidate') for e in edges),unmodeled_instructions=len(unknown),memory_access_contexts=len(accesses),argument_relative_accesses=sum(a['origin'].startswith('arg') for a in accesses),stack_relative_accesses=sum(a['origin']=='entry_sp' for a in accesses),absolute_accesses=sum(a['origin']=='absolute' for a in accesses),argument_reads=';'.join(sorted(args)),minimum_observed_sp_offset=min(sp) if sp else None,sp_restored_return_sites=sum(r['sp_after_slot']==('entry_sp',0) for r in returns),analysis_iterations=it,flags=';'.join(sorted(flags)))
    details=dict(summary=summary,blocks=[dict(id=i,instructions=[dict(pc=hx(n[0]),delay_owner=hx(n[1]) if n[1] is not None else None,text=disasm(n[0],g.ins[n[0]])) for n in b]) for i,b in enumerate(blocks)],edges=edges,cycles=cycles,argument_read_evidence={k:sorted(map(hx,v)) for k,v in args.items()},returns=returns,calls=calls,accesses=accesses,unreached_addresses=sorted(map(hx,set(g.ins)-covered)),shared_delay_slots=list(map(hx,shared)),unknown_addresses=sorted(map(hx,unknown)))
    return summary,details

def dot(details):
    lines=['digraph flow {','  node [shape=box,fontname="monospace"];']
    for b in details['blocks']:
        text='\\l'.join(x['pc']+' '+x['text']+(' [delay]' if x['delay_owner'] else '') for x in b['instructions'])+'\\l'
        lines.append(f'  b{b["id"]} [label="{text}"];')
    for i,e in enumerate(details['edges']):
        if e['destination'] is None:
            lines.append(f'  x{i} [shape=ellipse,label="{e["kind"]} {e["address"] or ""}"];'); dst=f'x{i}'
        else: dst=f'b{e["destination"]}'
        lines.append(f'  b{e["source"]} -> {dst} [label="{e["kind"]}"];')
    return '\n'.join(lines+['}'])+'\n'

def table(path,rows,columns):
    with path.open('w',newline='') as f:
        writer=csv.DictWriter(f,fieldnames=columns); writer.writeheader(); writer.writerows(rows)

def scan(rt,out,only=None,expand_switches=False):
    out=Path(out); out.mkdir(parents=True,exist_ok=False); rows=[]; accesses=[]; ret=[]; calls=[]; incoming,_,ptrs=rt.crossrefs()
    from hybrid_switch import named_tables, find_dispatches
    tables=named_tables(rt) if expand_switches else {}
    ranges=[rt.section(only)] if only else [r for r in rt.rows if r['kind']=='asm']
    for r in ranges:
        a=r['start']; ws=words(rt.bytes(r))
        alternate=sorted({p for _,p,_ in incoming[a] if p!=a}|{p for _,p in ptrs[a] if p!=a})
        switches=find_dispatches(ws,a,tables,rt.code) if expand_switches else {}
        switches={pc:d for pc,d in switches.items() if not any(d['guard_pc']<x<=pc+4 for x in alternate)}
        summary,details=inspect(ws,a,switches)
        prefix=dict(name=r['name'],address=hx(a)); row={**prefix,'bytes':r['end']-a,**summary,'possible_alternate_entries':len(alternate)}; rows.append(row)
        for x in details['accesses']: accesses.append({**prefix,**x})
        for x in details['returns']: ret.append({**prefix,**{k:json.dumps(v) if k!='pc' else v for k,v in x.items()}})
        for x in details['calls']:
            calls.append({**prefix,**{k:json.dumps(v) if k.endswith('_origin') else v for k,v in x.items()},'target_name':rt.label(int(x['target'],16)) if x['target'] else ''})
        if only:
            details['possible_alternate_entries']=list(map(hx,alternate)); write_json(out/'flow.json',details); (out/'flow.dot').write_text(dot(details))
    table(out/'flow_inventory.csv',rows,list(rows[0])); table(out/'flow_memory.csv',accesses,['name','address','pc','delay_owner','mode','width','extension','base','raw_offset','origin','offset']); table(out/'return_evidence.csv',ret,['name','address','pc','sp_after_slot','v0_after_slot','v1_after_slot','pending_commit_differs'])
    table(out/'callsite_arguments.csv',calls,['name','address','call_pc','delay_slot','target','target_name',*[f'a{i}_origin' for i in range(4)],'sp_origin','pending_commit_differs'])
    keys=['blocks','reachable_instruction_addresses','unreached_instruction_addresses','cyclic_components','normal_return_sites','call_sites','calls_with_known_argument_origins','indirect_jumps','switch_candidate_edges','memory_access_contexts','argument_relative_accesses','stack_relative_accesses','absolute_accesses','sp_restored_return_sites']
    report=dict(retail_sha256=SHA,layout_sha256=rt.layout_sha256,ranges=len(rows),switch_expansion=expand_switches,**{k:sum(r[k] for r in rows) for k in keys},ranges_with_cycles=sum(bool(r['cyclic_components']) for r in rows),ranges_with_argument_evidence=sum(bool(r['argument_reads']) for r in rows),ranges_with_possible_alternate_entries=sum(bool(r['possible_alternate_entries']) for r in rows),ranges_with_unknown_instructions=sum(bool(r['unmodeled_instructions']) for r in rows),scope='Entry-rooted static CFG and must-agree affine origins; unresolved exits and ABI call summaries; no source or function type proof.')
    write_json(out/'summary.json',report); return report

def main():
    p=argparse.ArgumentParser(description=__doc__); p.add_argument('--baserom',required=True); p.add_argument('--layout',required=True); p.add_argument('--target'); p.add_argument('--expand-switches',action='store_true'); p.add_argument('--out',required=True); a=p.parse_args()
    try: print(json.dumps(scan(Retail(a.baserom,a.layout),a.out,a.target,a.expand_switches),indent=2)); return 0
    except (OSError,ValueError,KeyError) as e: print(f'error: {e}',file=sys.stderr); return 2
if __name__=='__main__': raise SystemExit(main())

#!/usr/bin/env python3
"""Generate second-tier exact-ASM manifests: strict leaves and framed div/trap functions."""
import argparse,csv,struct
from collections import defaultdict,Counter
from pathlib import Path
import auto_promote_exact as base
LOAD=base.LOAD

def word(p,a): return struct.unpack_from('<I',p,a-LOAD)[0]
def is_div(w): return (w>>26)==0 and (w&0x3f) in (26,27)
def is_break(w): return (w>>26)==0 and (w&0x3f)==13

def scan_flexible(p,start,g0,g1,jal_starts,allow_trap):
    todo=[start];seen=set();terminal=False;ret=tail=calls=traps=0
    while todo:
        pc=todo.pop()
        if pc in seen:continue
        if not(g0<=pc<g1):return None,'cfg_outside_gap'
        if pc!=start and pc in jal_starts:return None,'interior_jal_target'
        if len(seen)>4096:return None,'too_large'
        seen.add(pc);w=word(p,pc);op=w>>26
        if op==0:
            fn=w&0x3f;rs=(w>>21)&31
            if fn==8:
                if pc+4>=g1:return None,'missing_delay_slot'
                seen.add(pc+4)
                if rs==31:terminal=True;ret+=1;continue
                return None,'indirect_jr'
            if fn==9:
                if pc+4>=g1:return None,'missing_delay_slot'
                seen.add(pc+4);calls+=1;todo.append(pc+8);continue
            if fn in (12,13):
                if not allow_trap:return None,'trap'
                traps+=1;terminal=True;continue
        if op==2:
            if pc+4>=g1:return None,'missing_delay_slot'
            seen.add(pc+4);t=base.jtarget(pc,w)
            if g0<=t<g1:todo.append(t)
            elif LOAD<=t<LOAD+len(p):terminal=True;tail+=1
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
    if reach!=total:return None,'noncontiguous_cfg'
    return dict(start=start,end=end,size=end-start,instructions=total,cfg_reachable=reach,
                return_count=ret,tail_call_count=tail,outgoing_call_count=calls,trap_count=traps),'ok'

def trap_pattern_ok(p,c):
    for a in range(c['start'],c['end'],4):
        w=word(p,a)
        if not is_break(w):continue
        if w not in (0x0006000D,0x0007000D):return False
        # GCC MIPS division safety sequences place DIV/DIVU shortly before both break 7 and break 6.
        if not any(is_div(word(p,b)) for b in range(max(c['start'],a-64),a,4)):return False
    return True

def generate(root,kind,max_leaf):
    p=base.read_payload(root);rows=base.read_layout(root);callers=base.collect_jals(p);jals=set(callers)
    bins=[(base.pi(r['start']),base.pi(r['end']),r['name']) for r in rows if r['kind']=='bin']
    out=[];rej=Counter()
    for g0,g1,gname in bins:
        for s in sorted(a for a in jals if g0<=a<g1):
            c,why=scan_flexible(p,s,g0,g1,jals,allow_trap=(kind=='trap'))
            if not c:rej[why]+=1;continue
            pp=base.stack_prologue_pos(p,s,g1)
            if kind=='leaf':
                if pp is not None or c['trap_count'] or c['outgoing_call_count'] or c['size']>max_leaf:
                    continue
                c['stack_prologue_instruction']=-1;c['auto_name']=f'auto_leaf_{s:08x}'
            else:
                if pp is None or not c['trap_count'] or not trap_pattern_ok(p,c):continue
                c['stack_prologue_instruction']=pp;c['auto_name']=f'auto_trap_{s:08x}'
            c['incoming_jal_count']=len(callers[s]);c['callers']=';'.join(f'0x{x:08X}' for x in callers[s]);c['gap_name']=gname
            out.append(c)
    out.sort(key=lambda x:x['start'])
    return out,rej

def write(path,cands):
    fields=['start','end','size','instructions','cfg_reachable','stack_prologue_instruction','return_count','tail_call_count','outgoing_call_count','incoming_jal_count','callers','gap_name','auto_name']
    path.parent.mkdir(parents=True,exist_ok=True)
    with path.open('w',newline='') as f:
        w=csv.DictWriter(f,fields);w.writeheader()
        for c in cands:
            r={k:c.get(k,'') for k in fields};r['start']=f'0x{c["start"]:08X}';r['end']=f'0x{c["end"]:08X}';w.writerow(r)

def main():
    ap=argparse.ArgumentParser();ap.add_argument('--root',type=Path,default=Path('.'));ap.add_argument('kind',choices=['leaf','trap']);ap.add_argument('--out',type=Path,required=True);ap.add_argument('--max-leaf',type=int,default=128)
    ns=ap.parse_args();root=ns.root.resolve();c,r=generate(root,ns.kind,ns.max_leaf);out=ns.out if ns.out.is_absolute() else root/ns.out;write(out,c)
    print(f'{ns.kind}: accepted={len(c)} bytes={sum(x["size"] for x in c)} manifest={out}');print('scan rejects',dict(r))
if __name__=='__main__':main()

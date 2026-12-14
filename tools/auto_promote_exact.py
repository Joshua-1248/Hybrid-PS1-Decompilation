#!/usr/bin/env python3
"""Conservative exact-ASM promotion helper for Hybrid JP 5.877.

This tool does NOT claim recovered C. It finds direct-call-target MIPS functions that
are still inside preserved binary ranges and whose control-flow graph can be bounded
without ambiguity. Applied candidates are emitted as exact .word assembly copied from
the canonical JP payload. A manifest preserves the evidence for manual review.
"""
from __future__ import annotations
import argparse,csv,struct,shutil,sys
from collections import Counter,defaultdict
from pathlib import Path
LOAD=0x80010000
JR_RA=0x03E00008

def read_payload(root:Path)->bytes:
    p=root/'build/jp/payload.bin'
    if not p.exists():
        raise SystemExit(f'missing {p}; run make setup/build first')
    return p.read_bytes()

def read_layout(root:Path):
    with (root/'config/jp_layout.csv').open(newline='') as f:return list(csv.DictReader(f))

def pi(s): return int(s,0)
def u32(p,addr): return struct.unpack_from('<I',p,addr-LOAD)[0]
def jtarget(pc,w): return ((pc+4)&0xF0000000)|((w&0x03ffffff)<<2)
def btarget(pc,w):
    imm=w&0xffff
    if imm&0x8000: imm-=0x10000
    return pc+4+(imm<<2)
def is_branch(w):
    op=w>>26
    if op in (1,4,5,6,7): return True
    if op in (16,17,18,19) and ((w>>21)&0x1f)==8: return True
    return False

def collect_jals(p:bytes):
    callers=defaultdict(list)
    for off in range(0,len(p)-3,4):
        pc=LOAD+off; w=struct.unpack_from('<I',p,off)[0]
        if w>>26==3:
            t=jtarget(pc,w)
            if LOAD<=t<LOAD+len(p): callers[t].append(pc)
    return callers

def stack_prologue_pos(p,start,g1):
    # Allow ordinary compiler setup (argument spills, global loads, multiplies, etc.)
    # before the stack allocation, but never scan past the first control transfer.
    # The 16-instruction cap prevents a later unrelated frame from being mistaken
    # for this function's prologue.
    for i in range(16):
        a=start+i*4
        if a>=g1:return None
        w=u32(p,a); op=w>>26; rs=(w>>21)&31; rt=(w>>16)&31
        imm=w&0xffff; simm=imm-0x10000 if imm&0x8000 else imm
        if op==9 and rs==29 and rt==29 and simm<0:return i
        if op in (1,2,3,4,5,6,7) or (op==0 and (w&0x3f) in (8,9)):return None
    return None

def scan_one(p,start,g0,g1,jal_starts,max_ins=4096):
    pp=stack_prologue_pos(p,start,g1)
    if pp is None:return None,'no_stack_prologue'
    todo=[start]; seen=set(); terminal=False; ret_count=0; tail_count=0; calls=0
    while todo:
        pc=todo.pop()
        if pc in seen:continue
        if pc<g0 or pc>=g1 or (pc-LOAD)%4:return None,'cfg_outside_gap'
        if len(seen)>max_ins:return None,'too_large'
        if pc!=start and pc in jal_starts:return None,'interior_jal_target'
        seen.add(pc); w=u32(p,pc); op=w>>26
        if op==0:
            funct=w&0x3f; rs=(w>>21)&31
            if funct==8:
                if pc+4>=g1:return None,'missing_delay_slot'
                seen.add(pc+4)
                if rs==31:
                    terminal=True; ret_count+=1; continue
                return None,'indirect_jr'
            if funct==9:
                if pc+4>=g1:return None,'missing_delay_slot'
                seen.add(pc+4); calls+=1; todo.append(pc+8); continue
            if funct in (12,13):return None,'trap'
        if op==2:
            if pc+4>=g1:return None,'missing_delay_slot'
            seen.add(pc+4); t=jtarget(pc,w)
            if g0<=t<g1:todo.append(t)
            elif LOAD<=t<LOAD+len(p): terminal=True; tail_count+=1
            else:return None,'jump_outside_payload'
            continue
        if op==3:
            if pc+4>=g1:return None,'missing_delay_slot'
            seen.add(pc+4); calls+=1; todo.append(pc+8); continue
        if is_branch(w):
            if pc+4>=g1:return None,'missing_delay_slot'
            seen.add(pc+4); t=btarget(pc,w)
            if not(g0<=t<g1):return None,'branch_outside_gap'
            todo.extend((t,pc+8)); continue
        todo.append(pc+4)
    if not terminal:return None,'no_terminal'
    end=max(seen)+4
    if end<=start or end>g1:return None,'bad_end'
    if any(start<a<end for a in jal_starts):return None,'interior_jal_target'
    total=(end-start)//4; reach=sum(a in seen for a in range(start,end,4))
    if reach!=total:return None,f'noncontiguous_cfg_{reach}_{total}'
    finalok=False
    for a in range(max(start,end-32),end,4):
        w=u32(p,a)
        if w==JR_RA:finalok=True
        if w>>26==2 and not(start<=jtarget(a,w)<end):finalok=True
    if not finalok:return None,'no_final_return'
    return dict(start=start,end=end,size=end-start,instructions=total,cfg_reachable=reach,
                stack_prologue_instruction=pp,return_count=ret_count,tail_call_count=tail_count,
                outgoing_call_count=calls),'ok'

def scan(root:Path):
    p=read_payload(root); rows=read_layout(root); callers=collect_jals(p); jal_starts=set(callers)
    bins=[(pi(r['start']),pi(r['end']),r['name']) for r in rows if r['kind']=='bin']
    cand=[]; rej=Counter()
    for g0,g1,gname in bins:
        for s in sorted(a for a in jal_starts if g0<=a<g1):
            c,why=scan_one(p,s,g0,g1,jal_starts)
            if not c: rej[why]+=1; continue
            c['incoming_jal_count']=len(callers[s]); c['callers']=';'.join(f'0x{x:08X}' for x in callers[s])
            c['gap_name']=gname; c['auto_name']=f'auto_func_{s:08x}'
            cand.append(c)
    # Reject overlapping inferred bodies, although scan normally prevents this via interior JAL targets.
    cand.sort(key=lambda x:(x['start'],x['end']))
    accepted=[]
    for i,c in enumerate(cand):
        if any(i!=j and max(c['start'],d['start'])<min(c['end'],d['end']) for j,d in enumerate(cand)):
            rej['overlap']+=1
        else:accepted.append(c)
    return accepted,rej

def write_manifest(path:Path,cands):
    fields=['start','end','size','instructions','cfg_reachable','stack_prologue_instruction','return_count',
            'tail_call_count','outgoing_call_count','incoming_jal_count','callers','gap_name','auto_name']
    path.parent.mkdir(parents=True,exist_ok=True)
    with path.open('w',newline='') as f:
        w=csv.DictWriter(f,fieldnames=fields); w.writeheader()
        for c in cands:
            r=dict(c); r['start']=f'0x{c["start"]:08X}'; r['end']=f'0x{c["end"]:08X}'; w.writerow(r)

def load_manifest(path:Path):
    out=[]
    with path.open(newline='') as f:
        for r in csv.DictReader(f):
            r['start']=pi(r['start']);r['end']=pi(r['end']);r['size']=int(r['size']);out.append(r)
    return out

def emit_asm(root,p,c):
    name=c['auto_name']; start=c['start'];end=c['end']
    out=['.set noreorder','.set noat','',f'.section .text.{name},"ax",@progbits','.balign 4','',f'.globl {name}',f'{name}:']
    for a in range(start,end,4):out.append(f'    .word 0x{u32(p,a):08x}  # {a:08x}')
    out.append('')
    dst=root/'asm/jp/auto_exact'/f'{name}.s';dst.parent.mkdir(parents=True,exist_ok=True);dst.write_text('\n'.join(out))

def apply(root:Path,manifest:Path,limit=None,max_bytes=None):
    p=read_payload(root); all_cands=load_manifest(manifest); rows=read_layout(root)
    # Resume-friendly: candidates already present with the same exact range/name are skipped.
    pending=[]
    for c in all_cands:
        already=any(r['kind']=='asm' and pi(r['start'])==c['start'] and pi(r['end'])==c['end'] and r['name']==c['auto_name'] for r in rows)
        if already: continue
        hits=[r for r in rows if r['kind']=='bin' and pi(r['start'])<=c['start'] and c['end']<=pi(r['end'])]
        if len(hits)!=1: raise SystemExit(f'{c["auto_name"]}: neither already applied nor wholly inside one current bin range')
        pending.append(c)
    cands=pending
    if limit is not None:cands=cands[:limit]
    if max_bytes is not None:
        take=[];n=0
        for c in cands:
            if take and n+c['size']>max_bytes:break
            if not take and c['size']>max_bytes:
                take.append(c);n+=c['size'];break
            take.append(c);n+=c['size']
        cands=take
    selected={(c['start'],c['end']):c for c in cands}
    by_gap=defaultdict(list)
    for c in cands:
        for idx,r in enumerate(rows):
            if r['kind']=='bin' and pi(r['start'])<=c['start'] and c['end']<=pi(r['end']):by_gap[idx].append(c);break
    new=[]
    for idx,r in enumerate(rows):
        if idx not in by_gap:new.append(r);continue
        pos=pi(r['start']);rend=pi(r['end']);seq=sorted(by_gap[idx],key=lambda c:c['start']);piece=0
        for c in seq:
            if c['start']<pos:raise SystemExit('overlapping manifest candidates')
            if pos<c['start']:
                new.append(dict(start=f'0x{pos:08X}',end=f'0x{c["start"]:08X}',kind='bin',name=f'{r["name"]}_auto{piece:03d}'));piece+=1
            new.append(dict(start=f'0x{c["start"]:08X}',end=f'0x{c["end"]:08X}',kind='asm',name=c['auto_name']))
            pos=c['end']; emit_asm(root,p,c)
        if pos<rend:new.append(dict(start=f'0x{pos:08X}',end=f'0x{rend:08X}',kind='bin',name=f'{r["name"]}_auto{piece:03d}'))
    # contiguous-layout hard check
    for a,b in zip(new,new[1:]):
        if pi(a['end'])!=pi(b['start']):raise SystemExit(f'layout discontinuity {a} -> {b}')
    if pi(new[0]['start'])!=LOAD or pi(new[-1]['end'])!=LOAD+len(p):raise SystemExit('layout does not cover payload')
    lpath=root/'config/jp_layout.csv'; backup=root/'config/jp_layout.csv.pre_auto_exact'
    if not backup.exists():shutil.copy2(lpath,backup)
    with lpath.open('w',newline='') as f:
        w=csv.DictWriter(f,fieldnames=['start','end','kind','name']);w.writeheader();w.writerows(new)
    return cands

def audit(root:Path,manifest:Path):
    p=read_payload(root); rows=read_layout(root); callers=collect_jals(p); jals=set(callers)
    cands=load_manifest(manifest); errors=[]; checked=0
    amap={(pi(r['start']),pi(r['end'])):r for r in rows if r['kind']=='asm'}
    for c in cands:
        key=(c['start'],c['end'])
        if key not in amap:continue
        checked+=1
        r=amap[key]
        if r['name']!=c['auto_name']:errors.append(f'{c["auto_name"]}: layout name mismatch')
        # Re-run structural evidence using the original enclosing gap bounds saved indirectly by finding nearest current span.
        if c['start'] not in jals:errors.append(f'{c["auto_name"]}: no longer a JAL target')
        # Leaf-tier manifests use -1 to explicitly record that no stack frame is expected.
        if str(c.get('stack_prologue_instruction','0')).strip() != '-1' and stack_prologue_pos(p,c['start'],c['end']) is None:
            errors.append(f'{c["auto_name"]}: prologue check failed')
        f=root/'asm/jp/auto_exact'/f'{c["auto_name"]}.s'
        if not f.exists():errors.append(f'{c["auto_name"]}: missing asm file');continue
        # Parse emitted .word lines and compare every word to canonical payload.
        words=[]
        for line in f.read_text().splitlines():
            s=line.strip()
            if s.startswith('.word '):words.append(int(s.split()[1],16))
        exp=[u32(p,a) for a in range(c['start'],c['end'],4)]
        if words!=exp:errors.append(f'{c["auto_name"]}: emitted words differ from canonical payload')
    # full layout coverage
    for a,b in zip(rows,rows[1:]):
        if pi(a['end'])!=pi(b['start']):errors.append(f'layout discontinuity at {a["end"]}/{b["start"]}')
    print(f'AUDIT checked_auto_functions={checked} errors={len(errors)}')
    for e in errors:print('ERROR',e)
    return 1 if errors else 0

def main():
    ap=argparse.ArgumentParser();ap.add_argument('--root',type=Path,default=Path('.'))
    sub=ap.add_subparsers(dest='cmd',required=True)
    s=sub.add_parser('scan');s.add_argument('--out',type=Path,default=Path('docs/auto_exact_candidates.csv'))
    a=sub.add_parser('apply');a.add_argument('manifest',type=Path);a.add_argument('--limit',type=int);a.add_argument('--max-bytes',type=int)
    u=sub.add_parser('audit');u.add_argument('manifest',type=Path)
    ns=ap.parse_args();root=ns.root.resolve()
    if ns.cmd=='scan':
        c,r=scan(root);out=ns.out if ns.out.is_absolute() else root/ns.out;write_manifest(out,c)
        print(f'accepted={len(c)} bytes={sum(x["size"] for x in c)} manifest={out}')
        print('rejected:',dict(r))
    elif ns.cmd=='apply':
        m=ns.manifest if ns.manifest.is_absolute() else root/ns.manifest;c=apply(root,m,ns.limit,ns.max_bytes)
        print(f'applied={len(c)} bytes={sum(x["size"] for x in c)}')
    else:
        m=ns.manifest if ns.manifest.is_absolute() else root/ns.manifest;raise SystemExit(audit(root,m))
if __name__=='__main__':main()

#!/usr/bin/env python3
"""Read-only named PS1 jump-table inventory and strict guarded dispatch-pattern leads."""
import argparse, collections, json, sys
from pathlib import Path
from hybrid_match import Retail, SHA, fields, words, target, s16, hx, write_json, disasm

def named_tables(rt):
    tables={}
    for r in rt.rows:
        if r['kind']!='data' or not any(s in r['name'].lower() for s in ('jump_table','switch_table','jumptable')): continue
        if r['start']%4 or r['end']%4: continue
        entries=words(rt.bytes(r)); tables[r['start']]=dict(name=r['name'],start=r['start'],end=r['end'],entries=entries,valid=sum(v in rt.code for v in entries))
    return tables

def guard_slot_safe(w,index):
    # Deliberately narrow: NOP or nontrapping register ALU op not writing the index.
    if w==0: return True
    o,s,t,d,sh,f,i=fields(w)
    if o==0 and f in (0,2,3,4,6,7,33,35,36,37,38,39,42,43): return d!=index
    if o in (9,10,11,12,13,14,15): return t!=index
    return False

def find_dispatches(ws,start,tables,code):
    """Require exact sequence: sltiu, beq zero, safe slot, sll/lui, addu, lw, nop, jr, slot.
    A bounded guard and a known data interval are necessary; no arbitrary pointer scanning.
    """
    result={}
    for n in range(len(ws)-9):
        guard,branch,slot,x,y,add,load,nop,jump,jumpslot=ws[n:n+10]; pc=start+n*4
        o,index,g,_,_,_,count=fields(guard)
        if o!=11 or not 0<count<0x8000 or not index or not g or g==index: continue
        o,s,t,*_=fields(branch)
        if o!=4 or {s,t}!={g,0} or not guard_slot_safe(slot,index): continue
        default=target(pc+4,branch)
        # Reject default paths into the dispatch sequence itself.
        if pc+12<=default<=pc+36: continue
        a,b=fields(x),fields(y)
        if a[0]==15: a,b=b,a; lui_first=True
        else: lui_first=False
        if not (a[0]==0 and a[1]==0 and a[2]==index and a[4]==2 and a[5]==0 and a[3] and b[0]==15 and b[1]==0 and b[2]): continue
        scaled,base,hi=a[3],b[2],b[6]
        if scaled==base or (lui_first and base==index): continue
        o,s,t,d,sh,f,i=fields(add)
        if o!=0 or f!=33 or sh!=0 or {s,t}!={scaled,base} or not d: continue
        o,s,t,_,_,_,lo=fields(load)
        if o!=35 or s!=d or not t or nop!=0: continue
        jo,js,jt,jd,jsh,jf,ji=fields(jump)
        if jo!=0 or jf!=8 or js!=t or js==31 or jt or jd or jsh: continue
        table=(hi<<16)+s16(lo); table&=0xffffffff
        r=tables.get(table)
        if not r or count>len(r['entries']): continue
        entries=r['entries'][:count]
        if not all(v in code for v in entries): continue
        # Additional static transfers within this range directly into the middle are unsafe.
        if any(pc+12<=dst<=pc+36 for i,w in enumerate(ws) if (dst:=target(start+i*4,w)) is not None): continue
        result[pc+32]=dict(guard_pc=pc,jump_pc=pc+32,default=default,index_register=index,table=table,table_name=r['name'],count=count,targets=sorted(set(entries)),entries=entries)
    return result

def scan(rt,out):
    out=Path(out); out.mkdir(parents=True,exist_ok=False); tables=named_tables(rt); rows=[]; dispatch=[]
    for r in rt.rows:
        if r['kind'] not in ('asm','c'): continue
        for pc,d in find_dispatches(words(rt.bytes(r)),r['start'],tables,rt.code).items():
            dispatch.append(dict(function=r['name'],kind=r['kind'],address=hx(r['start']),**{k:(hx(v) if k in ('guard_pc','jump_pc','default','table') else list(map(hx,v)) if k in ('targets','entries') else v) for k,v in d.items()}))
    for a,t in tables.items():
        targets=collections.Counter(rt.label(v) if v in rt.code else hx(v) for v in t['entries']); rows.append(dict(name=t['name'],start=hx(a),end=hx(t['end']),entry_count=len(t['entries']),code_pointer_entries=t['valid'],unique_entries=len(targets),target_counts=dict(targets)))
    write_json(out/'tables.json',rows); write_json(out/'dispatches.json',dispatch)
    report=dict(retail_sha256=SHA,layout_sha256=rt.layout_sha256,named_tables=len(rows),table_entries=sum(r['entry_count'] for r in rows),code_pointer_entries=sum(r['code_pointer_entries'] for r in rows),guarded_dispatch_leads=len(dispatch),unmatched_dispatch_leads=sum(r['kind']=='asm' for r in dispatch),scope='Static bounded pattern + named table evidence, assumes immutable retail table and normal guard path; not a proof of runtime control flow.')
    write_json(out/'summary.json',report); return report

def main():
    p=argparse.ArgumentParser(description=__doc__); p.add_argument('--baserom',required=True); p.add_argument('--layout',required=True); p.add_argument('--out',required=True); a=p.parse_args()
    try: print(json.dumps(scan(Retail(a.baserom,a.layout),a.out),indent=2)); return 0
    except (OSError,ValueError,KeyError) as e: print(f'error: {e}',file=sys.stderr); return 2
if __name__=='__main__': raise SystemExit(main())

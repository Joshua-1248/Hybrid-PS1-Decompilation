#!/usr/bin/env python3
"""Rank exact-ASM functions for historical-GCC matching-C sweeps.

This tool does not promote anything.  It only identifies small, self-contained
functions that are good candidates for genuine C once a historical PSX GCC is
available.  Distinct addresses are always kept as distinct rows, even if their
machine code is identical.
"""
from pathlib import Path
import csv, struct, hashlib

ROOT=Path(__file__).resolve().parents[1]
CAT=ROOT/'config/jp_functions.csv'
BASE=ROOT/'baserom.jp.exe'
OUT=ROOT/'docs/re_pass22/matching_c_historical_queue.csv'
LOAD=0x80010000

def words(blob):
    return list(struct.unpack('<'+'I'*(len(blob)//4),blob)) if len(blob)%4==0 else []

def op(w): return w>>26

def rs(w): return (w>>21)&31

def rt(w): return (w>>16)&31

def funct(w): return w&63

def is_jal(w): return op(w)==3

def is_j(w): return op(w)==2

def is_jr(w): return op(w)==0 and funct(w)==8

def classify(name,ws):
    if name.startswith(('shared_entry_prefix_','fallthrough_prefix_')):
        return 'shared_entry','exclude',0
    if not ws: return 'unaligned','exclude',0
    # No jump/jr means this catalog range is a shared-entry/fallthrough prefix,
    # not a self-contained C function.  Do not send it to compiler matching.
    if not any(is_j(w) or is_jr(w) for w in ws):
        return 'fallthrough_prefix','exclude',0
    # BIOS call veneers: li t2, vector; jr t2; li t1, callno
    if len(ws)>=3 and (ws[0]&0xffff0000) in (0x240a0000,) and any(is_jr(w) and rs(w)==10 for w in ws):
        return 'bios_veneer','asm_only',0
    # COP2/GTE register operations are better represented by SDK intrinsics/asm.
    if any(op(w) in (0x12,0x32,0x3a) for w in ws):
        return 'cop2_gte','asm_or_intrinsic',0
    # direct jump tail wrappers often depend heavily on old compiler scheduling.
    if any(is_j(w) for w in ws):
        return 'tailcall_wrapper','historical_gcc',35
    calls=sum(is_jal(w) for w in ws)
    mem=[]
    for w in ws:
        if op(w) in (0x20,0x21,0x23,0x24,0x25,0x28,0x29,0x2b): mem.append((op(w),rs(w),rt(w)))
    uses_gp=any(b==28 for _,b,_ in mem)
    uses_a0=any(b==4 for _,b,_ in mem)
    if len(ws)==2 and ws[0]==0x03e00008:
        return 'two_instruction_leaf','current_or_historical',100
    if calls==0 and len(ws)<=8:
        if uses_gp: return 'small_gp_leaf','historical_gcc_G8',90
        if uses_a0: return 'small_struct_leaf','historical_gcc',85
        return 'small_arithmetic_leaf','historical_gcc',88
    if calls==0 and len(ws)<=16:
        if uses_gp: return 'gp_leaf','historical_gcc_G8',78
        if uses_a0: return 'struct_leaf','historical_gcc',75
        return 'arithmetic_leaf','historical_gcc',72
    if calls==1 and len(ws)<=16:
        return 'small_call_wrapper','historical_gcc',60
    if len(ws)<=32: return 'small_function','historical_gcc',50
    if len(ws)<=64: return 'medium_function','historical_gcc',30
    return 'large_function','later',5

def main():
    exe=BASE.read_bytes()
    if exe[:8]!=b'PS-X EXE': raise SystemExit('missing/invalid baserom.jp.exe')
    payload=exe[0x800:]
    rows=[]
    with CAT.open(newline='') as f:
        for r in csv.DictReader(f):
            if r['status']!='exact_asm': continue
            a=int(r['address'],0); e=int(r['end'],0); n=e-a
            blob=payload[a-LOAD:e-LOAD]; ws=words(blob)
            cls,profile,score=classify(r['name'],ws)
            if score<=0: continue
            rows.append({
                'priority_score':score,'address':f'0x{a:08X}','end':f'0x{e:08X}',
                'size':n,'name':r['name'],'class':cls,'compiler_profile':profile,
                'calls':sum(is_jal(w) for w in ws),'sha256':hashlib.sha256(blob).hexdigest(),
                'note':'distinct physical address retained; never deduplicate identical bodies',
            })
    rows.sort(key=lambda r:(-int(r['priority_score']),int(r['size']),int(r['address'],0)))
    OUT.parent.mkdir(parents=True,exist_ok=True)
    with OUT.open('w',newline='') as f:
        w=csv.DictWriter(f,fieldnames=rows[0].keys()); w.writeheader(); w.writerows(rows)
    print(f'wrote {len(rows)} historical-GCC matching-C candidates to {OUT.relative_to(ROOT)}')
    for r in rows[:30]: print(f"{r['priority_score']:>3} {r['address']} {r['size']:>4} {r['class']:<22} {r['name']}")
if __name__=='__main__': main()

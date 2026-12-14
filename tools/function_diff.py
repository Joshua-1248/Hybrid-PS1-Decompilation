#!/usr/bin/env python3
"""Compare a promoted JP function against a candidate object/flat binary.

For ELF/object candidates, llvm-objcopy extracts .text to a temporary flat file.
Target bytes come from the user's baserom.jp.exe, never from distributed game data.
"""
import argparse, csv, hashlib, struct, subprocess, tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CATALOG = ROOT / 'config/jp_functions.csv'
BASEROM = ROOT / 'baserom.jp.exe'
LOAD = 0x80010000

def lookup(name):
    with CATALOG.open(newline='') as f:
        for r in csv.DictReader(f):
            if r['name'] == name:
                return int(r['address'],0), int(r['end'],0)
    raise SystemExit(f'unknown promoted symbol: {name}')

def target_bytes(start,end):
    data=BASEROM.read_bytes()
    if data[:8] != b'PS-X EXE': raise SystemExit('baserom.jp.exe is not a PS-X EXE')
    load=struct.unpack_from('<I',data,0x18)[0]
    if load != LOAD: raise SystemExit(f'unexpected load address {load:#x}')
    return data[0x800+start-LOAD:0x800+end-LOAD]

def candidate_bytes(path: Path, objcopy: str):
    raw=path.read_bytes()
    if raw[:4] == b'\x7fELF':
        with tempfile.TemporaryDirectory() as td:
            out=Path(td)/'text.bin'
            subprocess.run([objcopy,'-O','binary','--only-section=.text',str(path),str(out)],check=True)
            return out.read_bytes()
    return raw

def pct(a,b): return 100.0*a/b if b else 100.0

def main():
    ap=argparse.ArgumentParser()
    ap.add_argument('symbol')
    ap.add_argument('candidate',type=Path)
    ap.add_argument('--objcopy',default='llvm-objcopy')
    ap.add_argument('--max-mismatches',type=int,default=12)
    ns=ap.parse_args()
    if not BASEROM.exists(): raise SystemExit('missing baserom.jp.exe; run make setup first')
    start,end=lookup(ns.symbol); ref=target_bytes(start,end); cand=candidate_bytes(ns.candidate,ns.objcopy)
    n=min(len(ref),len(cand)); bm=sum(x==y for x,y in zip(ref[:n],cand[:n]))
    words=min(len(ref),len(cand))//4
    wm=0; mism=[]
    for i in range(words):
        rw=struct.unpack_from('<I',ref,i*4)[0]; cw=struct.unpack_from('<I',cand,i*4)[0]
        if rw==cw: wm+=1
        elif len(mism)<ns.max_mismatches: mism.append((i*4,rw,cw))
    print(f'{ns.symbol}: target 0x{start:08X}-0x{end:08X} ({len(ref)} bytes)')
    print(f'candidate: {len(cand)} bytes; compare span: {n}')
    print(f'byte match: {bm}/{n} ({pct(bm,n):.2f}%)')
    print(f'word match: {wm}/{words} ({pct(wm,words):.2f}%)')
    print(f'target sha256:    {hashlib.sha256(ref).hexdigest()}')
    print(f'candidate sha256: {hashlib.sha256(cand).hexdigest()}')
    if len(ref)!=len(cand): print(f'LENGTH MISMATCH: {len(cand)-len(ref):+d} bytes')
    for off,rw,cw in mism:
        print(f'  +0x{off:04X}: target {rw:08X}  candidate {cw:08X}')
    if len(ref)==len(cand) and ref==cand:
        print('EXACT MATCH')

if __name__=='__main__': main()

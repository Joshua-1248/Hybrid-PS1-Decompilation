#!/usr/bin/env python3
import argparse,csv,struct
from pathlib import Path
LOAD=0x80010000

def parse_int(s): return int(s,0)

def read_payload(exe: Path):
    data=exe.read_bytes()
    if data[:8] != b'PS-X EXE': raise SystemExit(f'{exe}: not PS-X EXE')
    load=struct.unpack_from('<I',data,0x18)[0]
    size=struct.unpack_from('<I',data,0x1c)[0]
    if load != LOAD: raise SystemExit(f'load {load:#x}, expected {LOAD:#x}')
    return data[0x800:0x800+size]

def main():
    ap=argparse.ArgumentParser()
    ap.add_argument('exe',type=Path)
    ap.add_argument('start',type=parse_int)
    ap.add_argument('end',type=parse_int)
    ap.add_argument('section')
    ap.add_argument('output',type=Path)
    ap.add_argument('--labels',type=Path)
    ns=ap.parse_args()
    if ns.start%4 or ns.end%4 or ns.end<=ns.start: raise SystemExit('range must be aligned')
    payload=read_payload(ns.exe)
    labels={}
    if ns.labels:
        with ns.labels.open(newline='') as f:
            for r in csv.DictReader(f):
                a=parse_int(r['address']); n=r['name'].strip()
                if ns.start <= a < ns.end:
                    labels.setdefault(a,[]).append(n)
    out=['.set noreorder','.set noat','',f'.section .text.{ns.section},"ax",@progbits','.balign 4']
    for addr in range(ns.start,ns.end,4):
        for name in labels.get(addr,[]):
            if name.startswith('.L'):
                out += ['',f'{name}:']
            else:
                out += ['',f'.globl {name}',f'{name}:']
        off=addr-LOAD
        word=struct.unpack_from('<I',payload,off)[0]
        out.append(f'    .word 0x{word:08x}  # {addr:08x}')
    out.append('')
    ns.output.parent.mkdir(parents=True,exist_ok=True)
    ns.output.write_text('\n'.join(out))
    print(f'wrote {ns.output}: {(ns.end-ns.start)} bytes, {sum(len(v) for v in labels.values())} labels')
if __name__=='__main__': main()

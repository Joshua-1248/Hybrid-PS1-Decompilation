#!/usr/bin/env python3
import csv
from pathlib import Path
TOTAL=0xCA800
rows=list(csv.DictReader(Path('config/jp_layout.csv').open()))
asm=sum(int(r['end'],0)-int(r['start'],0) for r in rows if r['kind']=='asm')
data=sum(int(r['end'],0)-int(r['start'],0) for r in rows if r['kind']=='data')
c=sum(int(r['end'],0)-int(r['start'],0) for r in rows if r['kind']=='c')
zero=sum(int(r['end'],0)-int(r['start'],0) for r in rows if r['kind']=='zero')
bss=sum(int(r['end'],0)-int(r['start'],0) for r in rows if r['kind']=='bss')
pad=sum(int(r['end'],0)-int(r['start'],0) for r in rows if r['kind']=='pad')
bin_=sum(int(r['end'],0)-int(r['start'],0) for r in rows if r['kind']=='bin')
print(f"JP payload:        {TOTAL:7d} bytes")
print(f"Matching asm:      {asm:7d} bytes ({asm/TOTAL*100:.4f}%)")
print(f"Recovered data:    {data:7d} bytes ({data/TOTAL*100:.4f}%)")
print(f"Matching C:        {c:7d} bytes ({c/TOTAL*100:.4f}%)")
semantic=asm+data+c
source=semantic+zero+bss+pad
print(f"Semantic reconstructed:{semantic:7d} bytes ({semantic/TOTAL*100:.4f}%)")
print(f"Zero-init/BSS:      {bss:7d} bytes ({bss/TOTAL*100:.4f}%)")
print(f"Explicit zero unknown:{zero:6d} bytes ({zero/TOTAL*100:.4f}%)")
print(f"Resolved pad/reserve:{pad:7d} bytes ({pad/TOTAL*100:.4f}%)")
print(f"Source represented: {source:7d} bytes ({source/TOTAL*100:.4f}%)")
print(f"Opaque preserved:   {bin_:7d} bytes ({bin_/TOTAL*100:.4f}%)")

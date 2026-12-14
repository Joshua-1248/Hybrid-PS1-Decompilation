#!/usr/bin/env python3
"""Recover preserved globals dereferenced directly relative to the PS1 $gp.

Evidence is intentionally narrow: only load/store instructions in already
recovered ASM/C, with base register $gp, using the fixed $gp established by the
JP entry trampoline (0x8009D054).  Only bytes still owned by preserved `bin`
rows are eligible.  Overlapping accesses are merged, but never across a source
bin boundary.
"""
import argparse,csv,struct
from pathlib import Path
LOAD=0x80010000; END=0x800DA800; GP=0x8009D054
OPS={0x20:1,0x21:2,0x23:4,0x24:1,0x25:2,0x28:1,0x29:2,0x2B:4}
def s16(v): return v-0x10000 if v&0x8000 else v
def rows_read(p):
 out=[]
 with p.open(newline='') as f:
  for r in csv.DictReader(f): out.append({**r,'s':int(r['start'],0),'e':int(r['end'],0)})
 return out
def owner(rows,a,w): return next((r for r in rows if r['kind']=='bin' and r['s']<=a and a+w<=r['e']),None)
def discover(rows,pay):
 refs={}
 for r in rows:
  if r['kind'] not in ('asm','c'): continue
  for a in range(r['s'],r['e'],4):
   w=struct.unpack_from('<I',pay,a-LOAD)[0]; op=w>>26; rs=(w>>21)&31
   if op not in OPS or rs!=28: continue
   ad=(GP+s16(w&0xffff))&0xffffffff; wid=OPS[op]
   if not (LOAD<=ad<END): continue
   ow=owner(rows,ad,wid)
   if ow: refs.setdefault((ad,wid),[]).append((a,r['name'],op))
 items=sorted((a,a+w,w,sites,owner(rows,a,w)) for (a,w),sites in refs.items())
 out=[]
 for s,e,w,sites,ow in items:
  key=(ow['s'],ow['e'],ow['name'])
  if out and s<=out[-1]['end'] and out[-1]['owner']==key:
   out[-1]['end']=max(out[-1]['end'],e); out[-1]['sites']+=sites; out[-1]['accesses'].append((s,w))
  else: out.append({'start':s,'end':e,'sites':list(sites),'accesses':[(s,w)],'owner':key})
 return out
def apply(rows,cs):
 out=[]
 for r in rows:
  hits=[c for c in cs if r['s']<=c['start'] and c['end']<=r['e']]
  if not hits: out.append(r); continue
  if r['kind']!='bin': raise SystemExit('non-bin overlap')
  pos=r['s']; i=0
  for c in hits:
   if pos<c['start']:
    out.append({'s':pos,'e':c['start'],'kind':'bin','name':f'{r["name"]}_gp{i:03d}'}); i+=1
   out.append({'s':c['start'],'e':c['end'],'kind':'data','name':f'gp_global_{c["start"]:08x}'})
   pos=c['end']
  if pos<r['e']: out.append({'s':pos,'e':r['e'],'kind':'bin','name':f'{r["name"]}_gp{i:03d}'})
 return sorted(out,key=lambda x:x['s'])
def main():
 ap=argparse.ArgumentParser(); ap.add_argument('--layout',type=Path,default=Path('config/jp_layout.csv')); ap.add_argument('--payload',type=Path,default=Path('build/jp/payload.bin')); ap.add_argument('--apply',action='store_true'); ns=ap.parse_args()
 rows=rows_read(ns.layout); pay=ns.payload.read_bytes(); cs=discover(rows,pay)
 print(f'{len(cs)} gp-relative data objects, {sum(c["end"]-c["start"] for c in cs)} bytes eligible; GP=0x{GP:08X}')
 if not ns.apply: return
 asm=Path('asm/jp/data/gp_globals.s'); asm.parent.mkdir(parents=True,exist_ok=True)
 lines=['.set noreorder','.set noat','']
 for c in cs:
  nm=f'gp_global_{c["start"]:08x}'; b=pay[c['start']-LOAD:c['end']-LOAD]
  lines += [f'.section .data.{nm},"aw",@progbits','.balign 1',f'.globl {nm}',f'{nm}:']
  for i in range(0,len(b),16): lines.append('    .byte '+','.join(f'0x{x:02x}' for x in b[i:i+16]))
  lines += [f'    # {len(c["sites"])} recovered-code $gp dereference(s); GP=0x{GP:08X}','']
 asm.write_text('\n'.join(lines))
 doc=Path('docs/re_pass18/gp_globals.csv'); doc.parent.mkdir(parents=True,exist_ok=True)
 with doc.open('w',newline='') as f:
  w=csv.writer(f); w.writerow(['name','start','end','bytes','dereference_count','first_dereference','accesses','gp','evidence'])
  for c in cs:
   w.writerow([f'gp_global_{c["start"]:08x}',f'0x{c["start"]:08X}',f'0x{c["end"]:08X}',c['end']-c['start'],len(c['sites']),f'0x{c["sites"][0][0]:08X}',';'.join(f'0x{a:08X}/{wid}' for a,wid in c['accesses']),f'0x{GP:08X}','recovered-code load/store with base $gp + signed 16-bit displacement'])
 new=apply(rows,cs)
 with ns.layout.open('w',newline='') as f:
  w=csv.writer(f); w.writerow(['start','end','kind','name'])
  for r in new: w.writerow([f'0x{r["s"]:08X}',f'0x{r["e"]:08X}',r['kind'],r['name']])
if __name__=='__main__': main()

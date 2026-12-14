#!/usr/bin/env python3
"""Recover preserved data bytes directly dereferenced by already recovered code.

Conservative evidence: local constant propagation only within straight-line basic
blocks; a candidate requires LUI[/ADDIU|ORI] absolute address formation followed
by an actual load/store of known width.  Control flow resets the constant map.
"""
import argparse,csv,struct
from pathlib import Path
LOAD=0x80010000; END=0x800DA800
LOADOPS={0x20:1,0x21:2,0x23:4,0x24:1,0x25:2,0x28:1,0x29:2,0x2b:4}
def op(w):return w>>26
def rs(w):return (w>>21)&31
def rt(w):return (w>>16)&31
def rd(w):return (w>>11)&31
def imm(w):return w&0xffff
def s16(v):return v-0x10000 if v&0x8000 else v
def read_rows(p):
 out=[]
 with p.open(newline='') as f:
  for r in csv.DictReader(f):out.append({**r,'s':int(r['start'],0),'e':int(r['end'],0)})
 return out
def owner(rows,a,w):return next((r for r in rows if r['kind']=='bin' and r['s']<=a and a+w<=r['e']),None)
def discover(rows,pay):
 refs={}
 def word(a):return struct.unpack_from('<I',pay,a-LOAD)[0]
 for row in rows:
  if row['kind'] not in ('asm','c'):continue
  const={}
  for a in range(row['s'],row['e'],4):
   w=word(a);o=op(w);sr=rs(w);tr=rt(w)
   if o in LOADOPS and sr in const:
    ad=(const[sr]+s16(imm(w)))&0xffffffff;wid=LOADOPS[o]
    ow=owner(rows,ad,wid) if LOAD<=ad<END else None
    if ow:refs.setdefault((ad,wid),[]).append((a,row['name'],o))
   isctl=o in (1,2,3,4,5,6,7) or (o==0 and (w&0x3f) in (8,9))
   if isctl:const={};continue
   if o==0x0f:const[tr]=(imm(w)<<16)&0xffffffff
   elif o==0x09 and sr in const:const[tr]=(const[sr]+s16(imm(w)))&0xffffffff
   elif o==0x0d and sr in const:const[tr]=const[sr]|imm(w)
   elif o in (0x08,0x0c,0x0e):const.pop(tr,None)
   elif o in LOADOPS:
    if o in (0x20,0x21,0x23,0x24,0x25):const.pop(tr,None)
   elif o==0:
    d=rd(w)
    if d:const.pop(d,None)
   elif o not in (0x28,0x29,0x2b):const.pop(tr,None)
 # merge overlapping/contiguous accesses but never cross source bin owner boundaries
 items=sorted((a,a+w,w,sites,owner(rows,a,w)) for (a,w),sites in refs.items())
 out=[]
 for s,e,w,sites,ow in items:
  key=(ow['s'],ow['e'],ow['name'])
  if out and s<=out[-1]['end'] and out[-1]['owner']==key:
   out[-1]['end']=max(out[-1]['end'],e);out[-1]['sites']+=sites;out[-1]['accesses'].append((s,w))
  else:out.append({'start':s,'end':e,'sites':list(sites),'accesses':[(s,w)],'owner':key})
 return out
def apply(rows,cs):
 out=[]
 for r in rows:
  hits=[c for c in cs if r['s']<=c['start'] and c['end']<=r['e']]
  if not hits:out.append(r);continue
  if r['kind']!='bin':raise SystemExit('non-bin overlap')
  pos=r['s'];i=0
  for c in hits:
   if pos<c['start']:out.append({'s':pos,'e':c['start'],'kind':'bin','name':f'{r["name"]}_gx{i:03d}'});i+=1
   out.append({'s':c['start'],'e':c['end'],'kind':'data','name':f'code_xref_global_{c["start"]:08x}'});pos=c['end']
  if pos<r['e']:out.append({'s':pos,'e':r['e'],'kind':'bin','name':f'{r["name"]}_gx{i:03d}'})
 return sorted(out,key=lambda x:x['s'])
def main():
 ap=argparse.ArgumentParser();ap.add_argument('--layout',type=Path,default=Path('config/jp_layout.csv'));ap.add_argument('--payload',type=Path,default=Path('build/jp/payload.bin'));ap.add_argument('--apply',action='store_true');ns=ap.parse_args()
 rows=read_rows(ns.layout);pay=ns.payload.read_bytes();cs=discover(rows,pay)
 print(f'{len(cs)} code-referenced data objects, {sum(c["end"]-c["start"] for c in cs)} bytes eligible')
 if not ns.apply:return
 asm=Path('asm/jp/data/code_referenced_globals.s');lines=['.set noreorder','.set noat','']
 for c in cs:
  nm=f'code_xref_global_{c["start"]:08x}';b=pay[c['start']-LOAD:c['end']-LOAD]
  lines += [f'.section .data.{nm},"aw",@progbits','.balign 1',f'.globl {nm}',f'{nm}:']
  for i in range(0,len(b),16): lines.append('    .byte '+','.join(f'0x{x:02x}' for x in b[i:i+16]))
  lines.append(f'    # {len(c["sites"])} recovered-code dereference(s); widths/offsets recorded in CSV');lines.append('')
 asm.write_text('\n'.join(lines))
 doc=Path('docs/re_pass18/code_referenced_globals.csv')
 with doc.open('w',newline='') as f:
  w=csv.writer(f);w.writerow(['name','start','end','bytes','dereference_count','first_dereference','accesses','evidence'])
  for c in cs:w.writerow([f'code_xref_global_{c["start"]:08x}',f'0x{c["start"]:08X}',f'0x{c["end"]:08X}',c['end']-c['start'],len(c['sites']),f'0x{c["sites"][0][0]:08X}',';'.join(f'0x{a:08X}/{wid}' for a,wid in c['accesses']),'straight-line absolute-address formation + recovered-code load/store dereference'])
 new=apply(rows,cs)
 with ns.layout.open('w',newline='') as f:
  w=csv.writer(f);w.writerow(['start','end','kind','name'])
  for r in new:w.writerow([f'0x{r["s"]:08X}',f'0x{r["e"]:08X}',r['kind'],r['name']])
if __name__=='__main__':main()

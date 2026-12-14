#!/usr/bin/env python3
"""Recover zero-initialized LibCD cache/storage arrays with code-proven shape."""
import csv
from pathlib import Path
LOAD=0x80010000
RANGES=[
 ('libcd_file_cache',0x800D8170,0x800D8770,64,24,'CdSearchFile/CdCacheFile: 64 iterations, 0x18-byte record stride'),
 ('libcd_directory_cache',0x800D8770,0x800D9D70,128,44,'CD_newmedia/CD_searchdir: 128 records, 0x2C-byte stride'),
 ('libcd_sector_buffer',0x800D9D70,0x800DA570,1,2048,'CD_newmedia: 2048-byte media sector work buffer; upper bound 0x800DA570'),
]
def rr(p):
 out=[]
 with p.open(newline='') as f:
  for r in csv.DictReader(f):out.append({**r,'s':int(r['start'],0),'e':int(r['end'],0)})
 return out
def main():
 root=Path('.');layout=root/'config/jp_layout.csv';rows=rr(layout);pay=(root/'build/jp/payload.bin').read_bytes()
 for nm,s,e,c,st,ev in RANGES:
  if e-s!=c*st:raise SystemExit(f'{nm} shape mismatch')
  if any(pay[s-LOAD:e-LOAD]):raise SystemExit(f'{nm} not zero initialized')
  if not any(r['kind']=='bin' and r['s']<=s and e<=r['e'] for r in rows):raise SystemExit(f'{nm} not wholly preserved')
 lines=['.set noreorder','.set noat','']
 for nm,s,e,c,st,ev in RANGES:
  lines += [f'.section .data.{nm},"aw",@progbits','.balign 1',f'.globl {nm}',f'{nm}:',f'    .zero 0x{e-s:X}',f'    # {c} x {st}-byte object(s): {ev}','']
 (root/'asm/jp/data/libcd_runtime_data.s').write_text('\n'.join(lines))
 with (root/'docs/re_pass18/libcd_runtime_data.csv').open('w',newline='') as f:
  w=csv.writer(f);w.writerow(['name','start','end','bytes','count','stride','zero_initialized','evidence'])
  for nm,s,e,c,st,ev in RANGES:w.writerow([nm,f'0x{s:08X}',f'0x{e:08X}',e-s,c,st,'yes',ev])
 out=[]
 for r in rows:
  hits=[x for x in RANGES if r['s']<=x[1] and x[2]<=r['e']]
  if not hits:out.append(r);continue
  if r['kind']!='bin':raise SystemExit(f'non-bin overlap {r}')
  pos=r['s'];i=0
  for nm,s,e,*_ in sorted(hits,key=lambda x:x[1]):
   if pos<s:out.append({'s':pos,'e':s,'kind':'bin','name':f'{r["name"]}_lcd{i:02d}'});i+=1
   out.append({'s':s,'e':e,'kind':'data','name':nm});pos=e
  if pos<r['e']:out.append({'s':pos,'e':r['e'],'kind':'bin','name':f'{r["name"]}_lcd{i:02d}'})
 with layout.open('w',newline='') as f:
  w=csv.writer(f);w.writerow(['start','end','kind','name'])
  for r in sorted(out,key=lambda x:x['s']):w.writerow([f'0x{r["s"]:08X}',f'0x{r["e"]:08X}',r['kind'],r['name']])
 print(f'promoted {sum(e-s for _,s,e,*_ in RANGES)} LibCD runtime bytes')
if __name__=='__main__':main()

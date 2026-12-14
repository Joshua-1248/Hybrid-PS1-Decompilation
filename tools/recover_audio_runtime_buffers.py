#!/usr/bin/env python3
"""Recover the code-sized zero-initialized MUSAK/SFX load buffers.

Bounds are not inferred from zero runs. They are literal buffer pointers and
maximum byte counts passed by the recovered JP loader code to cd_load_file.
"""
import csv,struct
from pathlib import Path
LOAD=0x80010000
RANGES=[
 ('musak_sample_header_buffer',0x800C22C8,0x800C49D8,'cd_load_file at 0x80067844: buffer 0x800C22C8, max 0x2710; .VH / MUSAK SAMPLE HEADER'),
 ('musak_sample_bank_handle',0x800C49D8,0x800C49DC,'loader result word used adjacent to MUSAK buffers'),
 ('musak_sample_data_buffer',0x800C49DC,0x800CDE4C,'cd_load_file at 0x80067984: buffer 0x800C49DC, max 0x9470; .VB / MUSAK SAMPLE DATA'),
 ('sfx_sample_header_buffer',0x800CDEFC,0x800D7754,'loader at 0x80067E14: buffer 0x800CDEFC, max 0x9858; SFX SAMPLE HEADER/DATA path'),
 ('sfx_sample_bank_handle',0x800D7754,0x800D7758,'loader result word adjacent to SFX sample buffer'),
]
def read_rows(p):
 out=[]
 with p.open(newline='') as f:
  for r in csv.DictReader(f):out.append({**r,'s':int(r['start'],0),'e':int(r['end'],0)})
 return out
def apply(rows):
 out=[]
 for r in rows:
  hits=[x for x in RANGES if r['s']<=x[1] and x[2]<=r['e']]
  if not hits: out.append(r);continue
  if r['kind']!='bin':raise SystemExit(f'non-bin overlap {r}')
  pos=r['s'];i=0
  for nm,s,e,ev in sorted(hits,key=lambda x:x[1]):
   if pos<s:out.append({'s':pos,'e':s,'kind':'bin','name':f'{r["name"]}_aud{i:02d}'});i+=1
   out.append({'s':s,'e':e,'kind':'data','name':nm});pos=e
  if pos<r['e']:out.append({'s':pos,'e':r['e'],'kind':'bin','name':f'{r["name"]}_aud{i:02d}'})
 return sorted(out,key=lambda x:x['s'])
def main():
 root=Path('.'); layout=root/'config/jp_layout.csv'; pay=(root/'build/jp/payload.bin').read_bytes(); rows=read_rows(layout)
 for nm,s,e,ev in RANGES:
  b=pay[s-LOAD:e-LOAD]
  if any(b):raise SystemExit(f'{nm} is not zero initialized')
  if not any(r['kind']=='bin' and r['s']<=s and e<=r['e'] for r in rows):raise SystemExit(f'{nm} not wholly preserved')
 asm=root/'asm/jp/data/audio_runtime_buffers.s';lines=['.set noreorder','.set noat','']
 for nm,s,e,ev in RANGES:
  lines += [f'.section .data.{nm},"aw",@progbits','.balign 1',f'.globl {nm}',f'{nm}:',f'    .zero 0x{e-s:X}',f'    # {ev}','']
 asm.write_text('\n'.join(lines))
 doc=root/'docs/re_pass18/audio_runtime_buffers.csv'
 with doc.open('w',newline='') as f:
  w=csv.writer(f);w.writerow(['name','start','end','bytes','zero_initialized','evidence'])
  for nm,s,e,ev in RANGES:w.writerow([nm,f'0x{s:08X}',f'0x{e:08X}',e-s,'yes',ev])
 new=apply(rows)
 with layout.open('w',newline='') as f:
  w=csv.writer(f);w.writerow(['start','end','kind','name'])
  for r in new:w.writerow([f'0x{r["s"]:08X}',f'0x{r["e"]:08X}',r['kind'],r['name']])
 print(f'promoted {len(RANGES)} audio runtime objects, {sum(e-s for _,s,e,_ in RANGES)} bytes')
if __name__=='__main__':main()

#!/usr/bin/env python3
"""Recover high-confidence zero-initialized runtime pools with code-proven shapes."""
import argparse,csv
from pathlib import Path
LOAD=0x80010000
POOLS=[
 ('trigger_runtime_pool',0x800A0B94,0x800A4884,'1300 x 0x0C HybridTriggerRuntime; trigger_alloc_entry + Triglim hard limit'),
 ('player_start_pool',0x800A4884,0x800A48E4,'8 x 0x0C HybridPlayerStart; player-start runtime subsystem'),
 ('room_draw_order_offsets',0x800A6088,0x800A6888,'1024 x u16 start offsets; load_level_map + room_get_draw_order_list'),
 ('room_draw_order_pool',0x800A6888,0x800C2088,'0xDC00 x s16 = 56,320 draw-order entries; DRAWORDER POOL OVERRUN hard limit'),
]
def rows(path):
 out=[]
 with path.open(newline='') as f:
  for r in csv.DictReader(f): out.append({**r,'s':int(r['start'],0),'e':int(r['end'],0)})
 return out
def apply_layout(rs,cands):
 out=[]
 for r in rs:
  hits=[c for c in cands if r['s']<=c[1] and c[2]<=r['e']]
  if not hits: out.append(r); continue
  if r['kind']!='bin': raise SystemExit(f'non-bin overlap: {r["name"]}')
  pos=r['s']; k=0
  for nm,s,e,ev in sorted(hits,key=lambda x:x[1]):
   if s<pos: raise SystemExit(f'overlap at {s:#x}')
   if pos<s: out.append({'s':pos,'e':s,'kind':'bin','name':f'{r["name"]}_zp{k:02d}'}); k+=1
   out.append({'s':s,'e':e,'kind':'data','name':nm}); pos=e
  if pos<r['e']: out.append({'s':pos,'e':r['e'],'kind':'bin','name':f'{r["name"]}_zp{k:02d}'})
 return sorted(out,key=lambda r:r['s'])
def main():
 ap=argparse.ArgumentParser(); ap.add_argument('--layout',type=Path,default=Path('config/jp_layout.csv')); ap.add_argument('--payload',type=Path,default=Path('build/jp/payload.bin')); ap.add_argument('--apply',action='store_true'); ns=ap.parse_args()
 rs=rows(ns.layout); pay=ns.payload.read_bytes(); eligible=[]
 for nm,s,e,ev in POOLS:
  own=next((r for r in rs if r['kind']=='bin' and r['s']<=s and e<=r['e']),None)
  if not own: continue
  b=pay[s-LOAD:e-LOAD]
  if any(b): raise SystemExit(f'{nm} is not zero-initialized')
  eligible.append((nm,s,e,ev))
 print(f'{len(eligible)} runtime zero pools, {sum(e-s for _,s,e,_ in eligible)} bytes eligible')
 if not ns.apply:return
 asm=Path('asm/jp/data/runtime_zero_pools.s'); asm.parent.mkdir(parents=True,exist_ok=True)
 lines=['.set noreorder','.set noat','']
 for nm,s,e,ev in eligible:
  lines += [f'.section .data.{nm},"aw",@progbits','.balign 4',f'.globl {nm}',f'{nm}:',f'    .space {e-s}, 0',f'    # {ev}','']
 asm.write_text('\n'.join(lines))
 audit=Path('docs/re_pass18/runtime_zero_pools.csv'); audit.parent.mkdir(parents=True,exist_ok=True)
 with audit.open('w',newline='') as f:
  w=csv.writer(f); w.writerow(['name','start','end','bytes','evidence'])
  for nm,s,e,ev in eligible:w.writerow([nm,f'0x{s:08X}',f'0x{e:08X}',e-s,ev])
 new=apply_layout(rs,eligible)
 with ns.layout.open('w',newline='') as f:
  w=csv.writer(f);w.writerow(['start','end','kind','name'])
  for r in new:w.writerow([f'0x{r["s"]:08X}',f'0x{r["e"]:08X}',r['kind'],r['name']])
if __name__=='__main__':main()

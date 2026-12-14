#!/usr/bin/env python3
"""Recover the JP ECD render-record pool and 652-entry pointer table.

Evidence:
- recovered renderer at 0x8002EFF4 reads ECD+0x4c, multiplies by 4, and
  indexes the pointer table at 0x8008E55C;
- it reads the target record's first halfword, masks low nibble, and range
  checks selector < 14 before switch dispatch;
- all 652 table entries are aligned pointers into one contiguous pool;
- 621 unique targets partition 0x8008CF80..0x8008E55C into aligned records,
  with the final target exactly 4 bytes before the table.
Unknown record payload fields stay raw/neutral.
"""
import argparse,csv,struct,collections
from pathlib import Path
LOAD=0x80010000
POOL_START=0x8008CF80; TABLE_START=0x8008E55C; TABLE_COUNT=652; TABLE_END=TABLE_START+TABLE_COUNT*4

def rows(path):
 out=[]
 with path.open(newline='') as f:
  for r in csv.DictReader(f):out.append({**r,'start_i':int(r['start'],0),'end_i':int(r['end'],0)})
 return out

def owner(rs,s,e):return next((r for r in rs if r['kind']=='bin' and r['start_i']<=s and e<=r['end_i']),None)
def u32(p,a):return struct.unpack_from('<I',p,a-LOAD)[0]
def u16(p,a):return struct.unpack_from('<H',p,a-LOAD)[0]

def apply_layout(rs,cands):
 out=[]
 for r in rs:
  cs=[c for c in cands if r['start_i']<=c[1] and c[2]<=r['end_i']]
  if not cs:out.append(r);continue
  if r['kind']!='bin':raise SystemExit(f'non-bin overlap {r["name"]}')
  pos=r['start_i'];n=0
  for nm,s,e in sorted(cs,key=lambda x:x[1]):
   if s<pos:raise SystemExit(f'overlap at {s:#x}')
   if pos<s:out.append({'start_i':pos,'end_i':s,'kind':'bin','name':f'{r["name"]}_rr{n:02d}'});n+=1
   out.append({'start_i':s,'end_i':e,'kind':'data','name':nm});pos=e
  if pos<r['end_i']:out.append({'start_i':pos,'end_i':r['end_i'],'kind':'bin','name':f'{r["name"]}_rr{n:02d}'})
 return sorted(out,key=lambda r:r['start_i'])

def main():
 ap=argparse.ArgumentParser();ap.add_argument('--layout',type=Path,default=Path('config/jp_layout.csv'));ap.add_argument('--payload',type=Path,default=Path('build/jp/payload.bin'));ap.add_argument('--apply',action='store_true');ns=ap.parse_args()
 rs=rows(ns.layout);p=ns.payload.read_bytes()
 # Hard-code validation of the recovered renderer indexing sequence.
 expected={
  0x8002EFF4:0x8602004c, # lh v0,+0x4c(s0)
  0x8002EFFC:0x00021080, # sll v0,2
  0x8002F000:0x3c018009, # lui at,0x8009
  0x8002F004:0x00220821, # addu at,at,v0
  0x8002F008:0x8c22e55c, # lw v0,-0x1aa4(at) -> 0x8008e55c + index
  0x8002F014:0x94420000, # lhu v0,0(v0)
  0x8002F01C:0x3043000f, # andi v1,v0,0xf
  0x8002F020:0x2c62000e, # sltiu v0,v1,14
 }
 for a,w in expected.items():
  if u32(p,a)!=w:raise SystemExit(f'renderer evidence mismatch at {a:#x}: {u32(p,a):#x} != {w:#x}')
 vals=[u32(p,TABLE_START+i*4) for i in range(TABLE_COUNT)]
 if not all(POOL_START<=v<TABLE_START and v%4==0 for v in vals):raise SystemExit('pointer table has out-of-pool/unaligned target')
 starts=sorted(set(vals))
 if starts[0]!=POOL_START:raise SystemExit(f'pool first target {starts[0]:#x}')
 if starts[-1]!=TABLE_START-4:raise SystemExit(f'pool last target {starts[-1]:#x}')
 recs=[]
 for i,s in enumerate(starts):
  e=starts[i+1] if i+1<len(starts) else TABLE_START
  if (e-s)%4 or not 4<=e-s<=64:raise SystemExit(f'suspicious record size {e-s} at {s:#x}')
  selector=u16(p,s)&0xf
  if selector>=14:raise SystemExit(f'selector {selector} out of renderer range at {s:#x}')
  recs.append((s,e,selector,u16(p,s)))
 print(f'render record pool: {len(recs)} unique records / {TABLE_START-POOL_START} bytes; pointer table: {TABLE_COUNT} entries / {TABLE_END-TABLE_START} bytes')
 print('record sizes:',dict(sorted(collections.Counter(e-s for s,e,_,_ in recs).items())))
 print('selectors:',dict(sorted(collections.Counter(sel for _,_,sel,_ in recs).items())))
 pool_ok=owner(rs,POOL_START,TABLE_START);tab_ok=owner(rs,TABLE_START,TABLE_END)
 print(f'eligible pool={bool(pool_ok)} table={bool(tab_ok)}')
 if not ns.apply:return
 if not (pool_ok and tab_ok):raise SystemExit('run expects pool and table still preserved')
 asm=Path('asm/jp/data/entity_render_records.s');asm.parent.mkdir(parents=True,exist_ok=True)
 lines=['.set noreorder','.set noat','', '.section .data.entity_render_record_pool,"a",@progbits','.balign 4','.globl entity_render_record_pool','entity_render_record_pool:']
 for idx,(s,e,sel,h) in enumerate(recs):
  lab=f'entity_render_record_{s:08x}'
  lines += [f'.globl {lab}',f'{lab}:',f'    # record {idx}: selector={sel}, bytes={e-s}, header=0x{h:04x}']
  blob=p[s-LOAD:e-LOAD]
  for off in range(0,len(blob),2):
   v=struct.unpack_from('<H',blob,off)[0]
   comment='selector/header' if off==0 else 'raw field'
   lines.append(f'    .2byte 0x{v:04x}  # +0x{off:02x} {comment}')
 lines += ['', '.section .data.entity_render_record_ptrs,"a",@progbits','.balign 4','.globl entity_render_record_ptrs','entity_render_record_ptrs:']
 for i,v in enumerate(vals):lines.append(f'    .word 0x{v:08x}  # frame/render index {i}')
 lines.append('')
 asm.write_text('\n'.join(lines))
 audit=Path('docs/re_pass18/entity_render_records.csv');audit.parent.mkdir(parents=True,exist_ok=True)
 with audit.open('w',newline='') as f:
  w=csv.writer(f);w.writerow(['record','start','end','bytes','selector','header','reference_count','evidence'])
  counts=collections.Counter(vals)
  for i,(s,e,sel,h) in enumerate(recs):w.writerow([i,f'0x{s:08X}',f'0x{e:08X}',e-s,sel,f'0x{h:04X}',counts[s],'target of ECD render-record pointer table; boundary from next unique pointer; selector validated against renderer <14 dispatch'])
 ta=Path('docs/re_pass18/entity_render_record_ptrs.csv')
 with ta.open('w',newline='') as f:
  w=csv.writer(f);w.writerow(['index','pointer'])
  for i,v in enumerate(vals):w.writerow([i,f'0x{v:08X}'])
 new=apply_layout(rs,[('entity_render_record_pool',POOL_START,TABLE_START),('entity_render_record_ptrs',TABLE_START,TABLE_END)])
 with ns.layout.open('w',newline='') as f:
  w=csv.writer(f);w.writerow(['start','end','kind','name'])
  for r in new:w.writerow([f'0x{r["start_i"]:08X}',f'0x{r["end_i"]:08X}',r['kind'],r['name']])
if __name__=='__main__':main()

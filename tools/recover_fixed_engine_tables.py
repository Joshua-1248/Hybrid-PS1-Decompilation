#!/usr/bin/env python3
"""Promote fixed-format JP engine tables whose address/shape was established by prior RE."""
import argparse,csv,struct
from pathlib import Path
LOAD=0x80010000
TABLES=[
 ('fx_type_defs',0x800874F4,0x800878F4,'64 x 0x10 HybridFXTypeDef; Pass 9'),
 ('ecd_type_defs',0x800878F4,0x8008967C,'210 x 0x24 HybridECDTypeDef; Pass 8'),
 ('weapon_attack_defs',0x8008968C,0x80089C0C,'32 x 0x2C attack definitions; first 26 overlap weapon-state slots; Pass 10/11/14'),
 ('entity_script_fx_compatibility',0x8008A424,0x8008A460,'60-byte compact-FX opcode compatibility gate; Pass 9/10'),
 ('event_handler_table',0x8008A874,0x8008AA14,'104 retail event handler pointers; Pass 2/4 cross-build boundary'),
]
def rows(path):
 out=[]
 with path.open(newline='') as f:
  for r in csv.DictReader(f): out.append({**r,'start_i':int(r['start'],0),'end_i':int(r['end'],0)})
 return out
def owner(rs,s,e):
 return next((r for r in rs if r['kind']=='bin' and r['start_i']<=s and e<=r['end_i']),None)
def words(blob): return [struct.unpack_from('<I',blob,i)[0] for i in range(0,len(blob),4)]
def emit_fx(blob,nm):
 out=[f'.section .data.{nm},"a",@progbits','.balign 4',f'.globl {nm}',f'{nm}:']
 for i in range(64):
  b=blob[i*16:(i+1)*16]; scale,tp,u6,script,upd=struct.unpack('<IHHII',b)
  out += [f'    # FX type {i}',f'    .word 0x{scale:08x}  # +0x00 scale',f'    .2byte 0x{tp:04x}  # +0x04 type_param',f'    .2byte 0x{u6:04x}  # +0x06',f'    .word 0x{script:08x}  # +0x08 script',f'    .word 0x{upd:08x}  # +0x0c update']
 return out
def emit_ecd(blob,nm):
 out=[f'.section .data.{nm},"a",@progbits','.balign 4',f'.globl {nm}',f'{nm}:']
 for i in range(210):
  b=blob[i*0x24:(i+1)*0x24]; a,b4,script=struct.unpack_from('<III',b,0); hs=struct.unpack_from('<12H',b,0x0c)
  out += [f'    # ECD type {i}',f'    .word 0x{a:08x}  # +0x00 flags',f'    .word 0x{b4:08x}  # +0x04 scale',f'    .word 0x{script:08x}  # +0x08 default_anim_script']
  names=['default_anim_value','unk_0e','armor','hits','speed','y_vel','ht_step','ht','col','unk_1e','unk_20','unk_22']
  for j,(v,fn) in enumerate(zip(hs,names)): out.append(f'    .2byte 0x{v:04x}  # +0x{0x0c+j*2:02x} {fn}')
 return out
def emit_attack(blob,nm):
 out=[f'.section .data.{nm},"a",@progbits','.balign 4',f'.globl {nm}',f'{nm}:']
 for i in range(32):
  b=blob[i*0x2c:(i+1)*0x2c]
  out.append(f'    # weapon/attack record {i}')
  # Keep exact field boundaries; unknown fields remain neutral.
  for off in range(0,0x18,2):
   v=struct.unpack_from('<H',b,off)[0]
   tag='impact_damage' if off==0 else ('projectile_type' if off==0x0e else 'unknown')
   out.append(f'    .2byte 0x{v:04x}  # +0x{off:02x} {tag}')
  v=struct.unpack_from('<I',b,0x18)[0]; out.append(f'    .word 0x{v:08x}  # +0x18 blast_radius')
  for off in range(0x1c,0x2c,2):
   v=struct.unpack_from('<H',b,off)[0]
   tag='blast_damage' if off==0x1c else 'unknown'
   out.append(f'    .2byte 0x{v:04x}  # +0x{off:02x} {tag}')
 return out
def emit_bytes(blob,nm):
 out=[f'.section .data.{nm},"a",@progbits','.balign 1',f'.globl {nm}',f'{nm}:']
 for i,b in enumerate(blob): out.append(f'    .byte 0x{b:02x}  # [{i}]')
 return out
def emit_ptrs(blob,nm):
 out=[f'.section .data.{nm},"a",@progbits','.balign 4',f'.globl {nm}',f'{nm}:']
 for i,v in enumerate(words(blob)): out.append(f'    .word 0x{v:08x}  # handler {i}')
 return out
def apply(rs,cs):
 out=[]
 for r in rs:
  these=[c for c in cs if r['start_i']<=c[1] and c[2]<=r['end_i']]
  if not these: out.append(r); continue
  if r['kind']!='bin': raise SystemExit(f'non-bin overlap {r["name"]}')
  pos=r['start_i']; n=0
  for nm,s,e,ev in sorted(these,key=lambda x:x[1]):
   if pos<s: out.append({'start_i':pos,'end_i':s,'kind':'bin','name':f'{r["name"]}_f{n:02d}'}); n+=1
   out.append({'start_i':s,'end_i':e,'kind':'data','name':nm}); pos=e
  if pos<r['end_i']: out.append({'start_i':pos,'end_i':r['end_i'],'kind':'bin','name':f'{r["name"]}_f{n:02d}'})
 return sorted(out,key=lambda r:r['start_i'])
def main():
 ap=argparse.ArgumentParser();ap.add_argument('--layout',type=Path,default=Path('config/jp_layout.csv'));ap.add_argument('--payload',type=Path,default=Path('build/jp/payload.bin'));ap.add_argument('--apply',action='store_true');ns=ap.parse_args()
 rs=rows(ns.layout); pay=ns.payload.read_bytes(); cs=[]
 for t in TABLES:
  if owner(rs,t[1],t[2]): cs.append(t)
 print(f'{len(cs)} fixed engine tables, {sum(e-s for _,s,e,_ in cs)} bytes eligible')
 if not ns.apply:return
 outasm=Path('asm/jp/data/fixed_engine_tables.s');outasm.parent.mkdir(parents=True,exist_ok=True); lines=['.set noreorder','.set noat','']
 for nm,s,e,ev in cs:
  blob=pay[s-LOAD:e-LOAD]
  if nm=='fx_type_defs': part=emit_fx(blob,nm)
  elif nm=='ecd_type_defs': part=emit_ecd(blob,nm)
  elif nm=='weapon_attack_defs': part=emit_attack(blob,nm)
  elif nm=='event_handler_table': part=emit_ptrs(blob,nm)
  else: part=emit_bytes(blob,nm)
  lines += part+['']
 outasm.write_text('\n'.join(lines))
 audit=Path('docs/re_pass18/fixed_engine_tables.csv');audit.parent.mkdir(parents=True,exist_ok=True)
 with audit.open('w',newline='') as f:
  w=csv.writer(f);w.writerow(['name','start','end','bytes','evidence'])
  for nm,s,e,ev in cs:w.writerow([nm,f'0x{s:08X}',f'0x{e:08X}',e-s,ev])
 new=apply(rs,cs)
 with ns.layout.open('w',newline='') as f:
  w=csv.writer(f);w.writerow(['start','end','kind','name'])
  for r in new:w.writerow([f'0x{r["start_i"]:08X}',f'0x{r["end_i"]:08X}',r['kind'],r['name']])
if __name__=='__main__':main()

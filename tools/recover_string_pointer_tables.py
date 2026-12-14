#!/usr/bin/env python3
"""Recover code-referenced tables made entirely of pointers to printable strings.

Strict evidence:
- table lies wholly in a current preserved `bin` range;
- table is >=4 consecutive aligned in-payload pointers;
- every target is a valid printable NUL-terminated string;
- recovered asm/C contains at least one absolute address reference to the table
  or one of its entries (LUI + memory/addiu/ori pattern).
Referenced target strings are promoted only when wholly preserved and non-overlapping.
"""
import argparse,csv,struct
from pathlib import Path
LOAD=0x80010000; END=0x800DA800
MEMOPS={0x20,0x21,0x23,0x24,0x25,0x28,0x29,0x2b}

def rows(path):
 out=[]
 with path.open(newline='') as f:
  for r in csv.DictReader(f):out.append({**r,'start_i':int(r['start'],0),'end_i':int(r['end'],0)})
 return out

def word(p,a):return struct.unpack_from('<I',p,a-LOAD)[0]
def valid_ptr(v):return LOAD<=v<END and v%2==0
def s16(v):return v-0x10000 if v&0x8000 else v

def parse_string(p,a,maxlen=2048):
 if not LOAD<=a<END:return None
 out=[]
 for i in range(maxlen):
  b=p[a-LOAD+i]
  if b==0:return bytes(out) if out else None
  if b in (9,10,13) or 0x20<=b<=0x7e:out.append(b)
  else:return None
 return None

def bin_owner(rs,s,e):return next((r for r in rs if r['kind']=='bin' and r['start_i']<=s and e<=r['end_i']),None)

def code_refs(p,rs):
 refs=[]
 for r in rs:
  if r['kind'] not in ('asm','c'):continue
  for a in range(r['start_i'],r['end_i'],4):
   w=word(p,a)
   if w>>26!=0x0f:continue
   reg=(w>>16)&31;hi=w&0xffff
   for j in range(1,8):
    b=a+j*4
    if b>=r['end_i']:break
    x=word(p,b);op=x>>26;rsx=(x>>21)&31;rtx=(x>>16)&31;lo=x&0xffff
    if rsx!=reg:continue
    target=None;kind=None
    if op in MEMOPS:
     target=((hi<<16)+s16(lo))&0xffffffff;kind='mem'
    elif rtx==reg and op==0x09:
     target=((hi<<16)+s16(lo))&0xffffffff;kind='addiu'
    elif rtx==reg and op==0x0d:
     target=((hi<<16)|lo)&0xffffffff;kind='ori'
    if target is not None and LOAD<=target<END:refs.append((b,target,r['name'],kind))
 return refs

def discover(p,rs):
 refs=code_refs(p,rs); out=[]
 for r in rs:
  if r['kind']!='bin':continue
  a=(r['start_i']+3)&~3;run=[]
  def flush(run):
   if len(run)<4:return
   strings=[]
   for _,v in run:
    b=parse_string(p,v)
    if b is None:return
    strings.append(b)
   s=run[0][0];e=run[-1][0]+4
   xr=[x for x in refs if s<=x[1]<e]
   if not xr:return
   out.append({'start':s,'end':e,'words':run.copy(),'strings':strings,'xrefs':xr})
  while a+4<=r['end_i']:
   v=word(p,a)
   if valid_ptr(v):run.append((a,v))
   else:flush(run);run=[]
   a+=4
  flush(run)
 return out

def apply_layout(rs,cands):
 out=[]
 for r in rs:
  cs=[c for c in cands if r['start_i']<=c[1] and c[2]<=r['end_i']]
  if not cs:out.append(r);continue
  if r['kind']!='bin':raise SystemExit(f'non-bin overlap {r["name"]}')
  pos=r['start_i'];n=0
  for nm,s,e in sorted(cs,key=lambda x:x[1]):
   if s<pos:raise SystemExit(f'candidate overlap {s:#x}')
   if pos<s:out.append({'start_i':pos,'end_i':s,'kind':'bin','name':f'{r["name"]}_sp{n:03d}'});n+=1
   out.append({'start_i':s,'end_i':e,'kind':'data','name':nm});pos=e
  if pos<r['end_i']:out.append({'start_i':pos,'end_i':r['end_i'],'kind':'bin','name':f'{r["name"]}_sp{n:03d}'})
 return sorted(out,key=lambda r:r['start_i'])

def main():
 ap=argparse.ArgumentParser();ap.add_argument('--layout',type=Path,default=Path('config/jp_layout.csv'));ap.add_argument('--payload',type=Path,default=Path('build/jp/payload.bin'));ap.add_argument('--apply',action='store_true');ns=ap.parse_args()
 rs=rows(ns.layout);p=ns.payload.read_bytes();tabs=discover(p,rs)
 # Unique string intervals from accepted tables that are still preserved.
 smap={}
 for t in tabs:
  for (_,a),body in zip(t['words'],t['strings']):smap[a]=body
 strc=[]
 for a,body in sorted(smap.items()):
  e=a+len(body)+1
  if bin_owner(rs,a,e):strc.append((a,e,body))
 # strict overlap check
 for x,y in zip(strc,strc[1:]):
  if x[1]>y[0]:raise SystemExit(f'overlapping string targets {x[0]:#x} {y[0]:#x}')
 print(f'{len(tabs)} code-referenced string-pointer tables, {sum(t["end"]-t["start"] for t in tabs)} table bytes')
 print(f'{len(smap)} unique target strings; {len(strc)} still preserved / {sum(e-s for s,e,_ in strc)} eligible string bytes')
 if not ns.apply:return
 asm=Path('asm/jp/data/auto_string_pointer_tables.s');asm.parent.mkdir(parents=True,exist_ok=True)
 lines=['.set noreorder','.set noat','']
 # target strings first
 for s,e,body in strc:
  nm=f'table_string_{s:08x}'
  lines += [f'.section .data.{nm},"a",@progbits','.balign 1',f'.globl {nm}',f'{nm}:']
  # byte output avoids assembler escaping ambiguity and is trivially auditable
  for i in range(0,len(body)+1,16):
   chunk=(body+b'\0')[i:i+16]
   lines.append('    .byte '+', '.join(f'0x{x:02x}' for x in chunk))
  preview=body[:100].decode('ascii','replace').replace('\n','\\n').replace('\r','\\r')
  lines.append(f'    # {preview}')
  lines.append('')
 for t in tabs:
  nm=f'string_pointer_table_{t["start"]:08x}'
  lines += [f'.section .data.{nm},"a",@progbits','.balign 4',f'.globl {nm}',f'{nm}:']
  for i,(_,v) in enumerate(t['words']):lines.append(f'    .word 0x{v:08x}  # [{i}]')
  lines.append('')
 asm.write_text('\n'.join(lines))
 audit=Path('docs/re_pass18/string_pointer_tables.csv');audit.parent.mkdir(parents=True,exist_ok=True)
 with audit.open('w',newline='') as f:
  w=csv.writer(f);w.writerow(['table','start','end','entries','bytes','unique_strings','xref_count','first_xref','evidence'])
  for t in tabs:
   w.writerow([f'string_pointer_table_{t["start"]:08x}',f'0x{t["start"]:08X}',f'0x{t["end"]:08X}',len(t['words']),t['end']-t['start'],len(set(v for _,v in t['words'])),len(t['xrefs']),f'0x{t["xrefs"][0][0]:08X}','recovered-code xref + contiguous valid pointers + every target printable NUL string'])
 sa=Path('docs/re_pass18/table_referenced_strings.csv')
 with sa.open('w',newline='') as f:
  w=csv.writer(f);w.writerow(['label','start','end','bytes','text_preview','evidence'])
  for s,e,b in strc:w.writerow([f'table_string_{s:08x}',f'0x{s:08X}',f'0x{e:08X}',e-s,b[:120].decode('ascii','replace'),'referenced by accepted code-referenced string-pointer table'])
 cands=[(f'string_pointer_table_{t["start"]:08x}',t['start'],t['end']) for t in tabs]
 cands += [(f'table_string_{s:08x}',s,e) for s,e,_ in strc]
 new=apply_layout(rs,cands)
 with ns.layout.open('w',newline='') as f:
  w=csv.writer(f);w.writerow(['start','end','kind','name'])
  for r in new:w.writerow([f'0x{r["start_i"]:08X}',f'0x{r["end_i"]:08X}',r['kind'],r['name']])
if __name__=='__main__':main()

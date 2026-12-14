#!/usr/bin/env python3
"""Recover orphan static ASCII strings corroborated by EU and US retail builds."""
import argparse,csv,re
from pathlib import Path
LOAD=0x80010000
def printable(c):return c in (9,10,13) or 0x20<=c<=0x7e
def semantic(raw):
 s=raw.decode('ascii','ignore')
 if s.startswith(('\\','/','$Id:')):return True
 if any(x in s for x in (' ','\n','\r','%','ERROR','Error','failed','WARNING','Sony','PSALM','HYBRID','Hybrid')):return True
 if re.fullmatch(r'[A-Za-z0-9_.@#*:+-]{4,}',s) and sum(ch.isalpha() for ch in s)>=2:return True
 return False
def rows_read(p):
 out=[]
 with p.open(newline='') as f:
  for r in csv.DictReader(f):out.append({**r,'s':int(r['start'],0),'e':int(r['end'],0)})
 return out
def main():
 ap=argparse.ArgumentParser();ap.add_argument('--eu',type=Path,required=True);ap.add_argument('--us',type=Path,required=True);ns=ap.parse_args()
 root=Path('.');layout=root/'config/jp_layout.csv';rows=rows_read(layout);jp=(root/'build/jp/payload.bin').read_bytes();eu=ns.eu.read_bytes()[0x800:];us=ns.us.read_bytes()[0x800:]
 cs=[]
 for r in rows:
  if r['kind']!='bin':continue
  b=jp[r['s']-LOAD:r['e']-LOAD];i=0
  while i<len(b):
   if printable(b[i]) and (i==0 or not printable(b[i-1])):
    j=i
    while j<len(b) and printable(b[j]):j+=1
    if j<len(b) and b[j]==0 and j-i>=4:
     raw=b[i:j];seq=raw+b'\0'
     if semantic(raw):
      ce=eu.count(seq);cu=us.count(seq)
      if ce and cu:cs.append({'start':r['s']+i,'end':r['s']+j+1,'raw':raw,'eu':ce,'us':cu,'owner':r})
     i=j+1;continue
   i+=1
 print(f'{len(cs)} cross-build orphan strings, {sum(c["end"]-c["start"] for c in cs)} bytes eligible')
 lines=['.set noreorder','.set noat','']
 for c in cs:
  nm=f'xbuild_string_{c["start"]:08x}';raw=c['raw']+b'\0'
  lines += [f'.section .data.{nm},"aw",@progbits','.balign 1',f'.globl {nm}',f'{nm}:']
  for i in range(0,len(raw),16):lines.append('    .byte '+','.join(f'0x{x:02x}' for x in raw[i:i+16]))
  lines += [f'    # exact NUL string also present in EU ({c["eu"]}x) and US ({c["us"]}x)','']
 (root/'asm/jp/data/crossbuild_orphan_strings.s').write_text('\n'.join(lines))
 with (root/'docs/re_pass18/crossbuild_orphan_strings.csv').open('w',newline='') as f:
  w=csv.writer(f);w.writerow(['name','start','end','bytes','eu_occurrences','us_occurrences','text','evidence'])
  for c in cs:w.writerow([f'xbuild_string_{c["start"]:08x}',f'0x{c["start"]:08X}',f'0x{c["end"]:08X}',c['end']-c['start'],c['eu'],c['us'],c['raw'].decode('ascii'),'printable NUL-terminated string; exact byte sequence independently present in EU and US retail'])
 out=[]
 byowner={}
 for c in cs:byowner.setdefault((c['owner']['s'],c['owner']['e'],c['owner']['name']),[]).append(c)
 for r in rows:
  hits=byowner.get((r['s'],r['e'],r['name']),[])
  if not hits:out.append(r);continue
  pos=r['s'];i=0
  for c in sorted(hits,key=lambda x:x['start']):
   if pos<c['start']:out.append({'s':pos,'e':c['start'],'kind':'bin','name':f'{r["name"]}_xs{i:03d}'});i+=1
   out.append({'s':c['start'],'e':c['end'],'kind':'data','name':f'xbuild_string_{c["start"]:08x}'});pos=c['end']
  if pos<r['e']:out.append({'s':pos,'e':r['e'],'kind':'bin','name':f'{r["name"]}_xs{i:03d}'})
 with layout.open('w',newline='') as f:
  w=csv.writer(f);w.writerow(['start','end','kind','name'])
  for r in sorted(out,key=lambda x:x['s']):w.writerow([f'0x{r["s"]:08X}',f'0x{r["e"]:08X}',r['kind'],r['name']])
if __name__=='__main__':main()

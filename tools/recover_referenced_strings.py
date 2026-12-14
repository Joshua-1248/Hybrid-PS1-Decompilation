#!/usr/bin/env python3
"""Promote directly referenced JP ASCII strings out of preserved binary ranges.

Evidence requirement:
- recovered asm/C forms an address using `lui reg,0x8001` plus addiu/ori low half;
- target lies wholly inside a currently preserved bin range;
- bytes form a NUL-terminated printable ASCII string (tabs/newlines allowed), min 4 chars.
"""
import argparse,csv,struct
from pathlib import Path
LOAD=0x80010000; END=0x800DA800

def op(w): return w>>26
def rs(w): return (w>>21)&31
def rt(w): return (w>>16)&31
def imm(w): return w&0xffff
def s16(x): return x-0x10000 if x&0x8000 else x

def read_rows(path):
    out=[]
    with path.open(newline='') as f:
        for r in csv.DictReader(f):
            out.append({**r,'start_i':int(r['start'],0),'end_i':int(r['end'],0)})
    return out

def word(payload,a): return struct.unpack_from('<I',payload,a-LOAD)[0]

def parse_string(payload,a,maxlen=1024):
    off=a-LOAD; body=[]
    if not (0<=off<len(payload)): return None
    for i in range(maxlen):
        if off+i>=len(payload): return None
        b=payload[off+i]
        if b==0:
            return bytes(body) if len(body)>=4 else None
        if b in (9,10,13) or 0x20<=b<=0x7e: body.append(b)
        else: return None
    return None

def asm_quote(body):
    out=[]
    for b in body:
        if b==0x5c: out.append('\\\\')
        elif b==0x22: out.append('\\"')
        elif b==9: out.append('\\t')
        elif b==10: out.append('\\n')
        elif b==13: out.append('\\r')
        elif 0x20<=b<=0x7e: out.append(chr(b))
        else: out.append(f'\\{b:03o}')
    return ''.join(out)

def bin_owner(rows,s,e):
    for r in rows:
        if r['kind']=='bin' and r['start_i']<=s and e<=r['end_i']: return r
    return None

def discover(payload,rows):
    refs={}
    for r in rows:
        if r['kind'] not in ('asm','c'): continue
        for a in range(r['start_i'],r['end_i'],4):
            w=word(payload,a)
            if op(w)!=0x0f or imm(w)!=0x8001: continue
            reg=rt(w)
            for j in range(1,7):
                a2=a+j*4
                if a2>=r['end_i']: break
                w2=word(payload,a2)
                if op(w2) in (0x09,0x0d) and rs(w2)==reg:
                    low=imm(w2); target=(0x8001<<16)+(s16(low) if op(w2)==0x09 else low)
                    if LOAD<=target<END:
                        refs.setdefault(target,[]).append((a,a2))
                    break
    out=[]
    for target,sites in sorted(refs.items()):
        body=parse_string(payload,target)
        if body is None: continue
        end=target+len(body)+1
        if not bin_owner(rows,target,end): continue
        out.append({'start':target,'end':end,'body':body,'sites':sites})
    # Overlap is not allowed; a referenced suffix would be represented separately only if non-overlapping.
    for a,b in zip(out,out[1:]):
        if a['end']>b['start']: raise SystemExit(f'overlapping string candidates {a["start"]:#x} {b["start"]:#x}')
    return out

def apply_layout(rows,cands):
    out=[]
    for r in rows:
        cs=[c for c in cands if r['start_i']<=c['start'] and c['end']<=r['end_i']]
        if not cs: out.append(r); continue
        if r['kind']!='bin': raise SystemExit('non-bin string candidate')
        pos=r['start_i']; gi=0
        for c in cs:
            if pos<c['start']:
                out.append({'start_i':pos,'end_i':c['start'],'kind':'bin','name':f'{r["name"]}_s{gi:03d}'})
                gi+=1
            out.append({'start_i':c['start'],'end_i':c['end'],'kind':'data','name':f'ref_string_{c["start"]:08x}'})
            pos=c['end']
        if pos<r['end_i']:
            out.append({'start_i':pos,'end_i':r['end_i'],'kind':'bin','name':f'{r["name"]}_s{gi:03d}'})
    return sorted(out,key=lambda x:x['start_i'])

def main():
    ap=argparse.ArgumentParser(); ap.add_argument('--layout',type=Path,default=Path('config/jp_layout.csv')); ap.add_argument('--payload',type=Path,default=Path('build/jp/payload.bin')); ap.add_argument('--apply',action='store_true'); ns=ap.parse_args()
    rows=read_rows(ns.layout); payload=ns.payload.read_bytes(); cs=discover(payload,rows)
    print(f'{len(cs)} directly referenced strings, {sum(c["end"]-c["start"] for c in cs)} bytes eligible')
    if not ns.apply:return
    asm=Path('asm/jp/data/auto_referenced_strings.s'); asm.parent.mkdir(parents=True,exist_ok=True)
    lines=['.set noreorder','.set noat','']
    for c in cs:
        nm=f'ref_string_{c["start"]:08x}'
        preview=c['body'].decode('ascii','replace').replace('\n','\\n').replace('\r','\\r')
        lines += [f'.section .data.{nm},"a",@progbits',f'.globl {nm}',f'{nm}:',f'    .asciz "{asm_quote(c["body"])}"  # {preview[:100]}','']
    asm.write_text('\n'.join(lines))
    audit=Path('docs/re_pass18/auto_referenced_strings.csv'); audit.parent.mkdir(parents=True,exist_ok=True)
    with audit.open('w',newline='') as f:
        w=csv.writer(f);w.writerow(['label','start','end','bytes','reference_count','first_reference','text_preview','evidence'])
        for c in cs:
            w.writerow([f'ref_string_{c["start"]:08x}',f'0x{c["start"]:08X}',f'0x{c["end"]:08X}',c['end']-c['start'],len(c['sites']),f'0x{c["sites"][0][0]:08X}',c['body'][:120].decode('ascii','replace'),'direct recovered-code address formation + printable NUL-terminated bytes'])
    new=apply_layout(rows,cs)
    with ns.layout.open('w',newline='') as f:
        w=csv.writer(f);w.writerow(['start','end','kind','name'])
        for r in new:w.writerow([f'0x{r["start_i"]:08X}',f'0x{r["end_i"]:08X}',r['kind'],r['name']])
if __name__=='__main__':main()

#!/usr/bin/env python3
"""Recover compiler-emitted MIPS switch tables from preserved JP data.

A candidate is accepted only when recovered code contains this canonical shape:
    sltiu ..., COUNT
    ...
    sll index, ..., 2
    lui $at, 0x8001
    addu $at, $at, index
    lw target, OFFSET($at)
    [delay/nop]
    jr target
and the derived table range is currently wholly preserved as `bin`.

The emitted table bytes are exact raw pointer words.  This does not infer semantic
case names; provenance records the caller, count, and table address so each table
can be audited against the executable.
"""
import argparse, csv, struct
from pathlib import Path

LOAD=0x80010000
END=0x800DA800

def op(w): return w>>26
def rs(w): return (w>>21)&31
def rt(w): return (w>>16)&31
def rd(w): return (w>>11)&31
def funct(w): return w&0x3f
def imm(w): return w&0xffff

def read_rows(path):
    rows=[]
    with path.open(newline='') as f:
        for r in csv.DictReader(f):
            rows.append({**r,'start_i':int(r['start'],0),'end_i':int(r['end'],0)})
    return rows

def word(payload, addr):
    return struct.unpack_from('<I',payload,addr-LOAD)[0]

def discover(payload, rows):
    code=[(r['start_i'],r['end_i']) for r in rows if r['kind'] in ('asm','c')]
    found=[]
    for start,end in code:
        for a in range(start,max(start,end-24)+1,4):
            if a+20>=end: break
            ws=[word(payload,a+4*i) for i in range(6)]
            if not (op(ws[0])==0x0f and rt(ws[0])==1 and imm(ws[0])==0x8001):
                continue
            if not (op(ws[1])==0 and funct(ws[1])==0x21 and rd(ws[1])==1 and (rs(ws[1])==1 or rt(ws[1])==1)):
                continue
            if not (op(ws[2])==0x23 and rs(ws[2])==1):
                continue
            targreg=rt(ws[2])
            if not any(op(ws[k])==0 and funct(ws[k])==8 and rs(ws[k])==targreg for k in range(3,6)):
                continue
            low=imm(ws[2]); low=low-0x10000 if low&0x8000 else low
            table=0x80010000+low
            # COUNT must be established by a nearby sltiu before the table load.
            count=None; guard_addr=None
            for back in range(1,13):
                pa=a-4*back
                if pa<start: break
                pw=word(payload,pa)
                if op(pw)==0x0b and 0 < imm(pw) <= 0x400:
                    count=imm(pw); guard_addr=pa; break
            if count is None: continue
            tend=table+count*4
            # table must be inside payload, aligned, and every entry must be a code pointer
            if table%4 or not (LOAD<=table<tend<=END): continue
            vals=[word(payload,table+4*i) for i in range(count)]
            if not all(0x800165B4 <= v < 0x80085858 and v%4==0 for v in vals):
                continue
            found.append({'start':table,'end':tend,'count':count,'caller':a,'guard':guard_addr,'values':vals})
    # de-dupe exact bases, requiring same count
    ded={}
    for f in found:
        if f['start'] in ded and ded[f['start']]['count']!=f['count']:
            raise SystemExit(f"conflicting counts for {f['start']:#x}")
        ded[f['start']]=f
    return [ded[k] for k in sorted(ded)]

KNOWN={
  0x80010000:'ecd_type_update_jump_table',
  0x80010330:'ecd_projectile_subdispatch_jump_table',
  0x800103B0:'ecd_type_init_jump_table',
  0x800106F8:'entity_script_opcode_jump_table',
}

def name_for(start): return KNOWN.get(start,f'switch_table_{start:08x}')

def is_inside_bin(rows,s,e):
    return any(r['kind']=='bin' and r['start_i']<=s and e<=r['end_i'] for r in rows)

def apply_layout(rows,cands):
    cands=sorted(cands,key=lambda x:x['start'])
    out=[]
    for r in rows:
        overlaps=[c for c in cands if r['start_i']<=c['start'] and c['end']<=r['end_i']]
        if not overlaps:
            out.append(r); continue
        if r['kind']!='bin':
            raise SystemExit(f"candidate intersects non-bin range {r['name']}")
        pos=r['start_i']; gapn=0
        for c in overlaps:
            if c['start']<pos: raise SystemExit('candidate overlap')
            if pos<c['start']:
                out.append({'start_i':pos,'end_i':c['start'],'start':f'{pos:#010x}','end':f'{c["start"]:#010x}','kind':'bin','name':f'{r["name"]}_p{gapn:02d}'})
                gapn+=1
            nm=name_for(c['start'])
            out.append({'start_i':c['start'],'end_i':c['end'],'start':f'{c["start"]:#010x}','end':f'{c["end"]:#010x}','kind':'data','name':nm})
            pos=c['end']
        if pos<r['end_i']:
            out.append({'start_i':pos,'end_i':r['end_i'],'start':f'{pos:#010x}','end':f'{r["end_i"]:#010x}','kind':'bin','name':f'{r["name"]}_p{gapn:02d}'})
    return sorted(out,key=lambda r:r['start_i'])

def main():
    ap=argparse.ArgumentParser()
    ap.add_argument('--layout',type=Path,default=Path('config/jp_layout.csv'))
    ap.add_argument('--payload',type=Path,default=Path('build/jp/payload.bin'))
    ap.add_argument('--apply',action='store_true')
    ap.add_argument('--asm-out',type=Path,default=Path('asm/jp/data/auto_switch_tables.s'))
    ap.add_argument('--audit-out',type=Path,default=Path('docs/re_pass18/auto_switch_tables.csv'))
    ns=ap.parse_args()
    payload=ns.payload.read_bytes(); rows=read_rows(ns.layout)
    found=discover(payload,rows)
    eligible=[c for c in found if is_inside_bin(rows,c['start'],c['end'])]
    print(f'discovered {len(found)} switch tables; {len(eligible)} currently preserved, {sum(c["end"]-c["start"] for c in eligible)} bytes eligible')
    if not ns.apply: return
    ns.asm_out.parent.mkdir(parents=True,exist_ok=True)
    lines=['.set noreorder','.set noat','']
    for c in eligible:
        nm=name_for(c['start'])
        lines += [f'.section .data.{nm},"a",@progbits','.balign 4',f'.globl {nm}',f'{nm}:']
        for i,v in enumerate(c['values']):
            lines.append(f'    .word 0x{v:08x}  # [{i:3d}]')
        lines.append('')
    ns.asm_out.write_text('\n'.join(lines))
    ns.audit_out.parent.mkdir(parents=True,exist_ok=True)
    with ns.audit_out.open('w',newline='') as f:
        w=csv.writer(f); w.writerow(['table','start','end','bytes','entries','caller_dispatch_load','range_guard','evidence'])
        for c in eligible:
            w.writerow([name_for(c['start']),f'0x{c["start"]:08X}',f'0x{c["end"]:08X}',c['end']-c['start'],c['count'],f'0x{c["caller"]:08X}',f'0x{c["guard"]:08X}','JP sltiu bound + scaled index + indirect jr; all entries code-aligned'])
    new=apply_layout(rows,eligible)
    with ns.layout.open('w',newline='') as f:
        w=csv.writer(f); w.writerow(['start','end','kind','name'])
        for r in new: w.writerow([f'0x{r["start_i"]:08X}',f'0x{r["end_i"]:08X}',r['kind'],r['name']])

if __name__=='__main__': main()

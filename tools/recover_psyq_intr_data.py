#!/usr/bin/env python3
"""Recover Psy-Q LIBETC interrupt runtime storage and callback table from JP code-proven bounds."""
import csv,struct
from pathlib import Path
LOAD=0x80010000
ZERO_START=0x80096D10
ZERO_END=0x80097D78
CB_START=0x80097D78
CB_END=0x80097D98

def read_rows(p):
    out=[]
    with p.open(newline='') as f:
        for r in csv.DictReader(f):
            out.append({**r,'s':int(r['start'],0),'e':int(r['end'],0)})
    return out

def u32(payload,a): return struct.unpack_from('<I',payload,a-LOAD)[0]

def main():
    root=Path('.')
    layout=root/'config/jp_layout.csv'
    rows=read_rows(layout)
    payload=(root/'build/jp/payload.bin').read_bytes()

    # Retail startIntr: s0=0x80096D10; jal intr_memclr; delay a1=0x041A words.
    proof={
        0x8006D8B0:0x3C108009,
        0x8006D8B4:0x26106D10,
        0x8006D900:0x0C01B77D,
        0x8006D904:0x2405041A,
        # jump buffer at intr runtime +0x38
        0x8006D908:0x0C02133E,
        0x8006D90C:0x26040038,
        # saved interrupt SP = 0x80096D4C + 0xFDC = 0x80097D28
        0x8006D920:0x3C108009,
        0x8006D924:0x26106D4C,
        0x8006D92C:0x26020FDC,
        0x8006D934:0xAE020000,
    }
    for a,w in proof.items():
        if u32(payload,a)!=w: raise SystemExit(f'JP interrupt proof changed at {a:#x}: {u32(payload,a):#010x}!={w:#010x}')
    if ZERO_END-ZERO_START != 0x41A*4: raise SystemExit('clear-range arithmetic mismatch')
    if any(payload[ZERO_START-LOAD:ZERO_END-LOAD]): raise SystemExit('interrupt clear range is not zero initialized')

    # 32-byte vtable-like callback record immediately follows clear range.
    expected_cb=[0x800159F4,0,0x8006DB6C,0x8006D8A8,0x8006DCC0,0,0x8006DD6C,0x80096D10]
    got=[u32(payload,CB_START+i*4) for i in range(8)]
    if got!=expected_cb: raise SystemExit(f'callback table mismatch: {got}')

    # Public wrappers all dispatch through pointer at 0x80097D98 to table members.
    wrapper_words={
        0x8006D714:0x8C427D98,0x8006D720:0x8C42000C, # Reset -> start
        0x8006D744:0x8C427D98,0x8006D750:0x8C420008, # Interrupt -> set
        0x8006D774:0x8C427D98,0x8006D780:0x8C420004, # DMA
        0x8006D7A8:0x8C427D98,0x8006D7B4:0x8C420014, # VSync
        0x8006D808:0x8C427D98,0x8006D814:0x8C420010, # Stop
        0x8006D838:0x8C427D98,0x8006D844:0x8C420018, # Restart
    }
    for a,w in wrapper_words.items():
        if u32(payload,a)!=w: raise SystemExit(f'wrapper proof changed at {a:#x}')

    # Promote only bytes that are still preserved. Existing code-xref data inside
    # the clear range remain as their prior sections; combined layout covers all.
    promoted=[]
    for r in rows:
        if r['kind']!='bin': continue
        s=max(r['s'],ZERO_START); e=min(r['e'],ZERO_END)
        if s<e: promoted.append((f'psyq_intr_runtime_zero_{s:08x}',s,e,'zero','retail startIntr clears 0x41A words from 0x80096D10'))
        s=max(r['s'],CB_START); e=min(r['e'],CB_END)
        if s<e: promoted.append((f'psyq_intr_callback_table_{s:08x}',s,e,'raw','32-byte callback record proven by LIBETC public wrapper member offsets'))
    if not promoted: raise SystemExit('no preserved interrupt data remains to promote')

    lines=['.set noreorder','.set noat','']
    for nm,s,e,kind,ev in promoted:
        raw=payload[s-LOAD:e-LOAD]
        lines += [f'.section .data.{nm},"aw",@progbits','.balign 1',f'.globl {nm}',f'{nm}:']
        if kind=='zero':
            if any(raw): raise SystemExit(f'{nm} expected zero')
            lines += [f'    .zero 0x{e-s:X}']
        else:
            for i in range(0,len(raw),16): lines.append('    .byte '+','.join(f'0x{x:02x}' for x in raw[i:i+16]))
        lines += [f'    # {ev}','']
    (root/'asm/jp/data/psyq_intr_data.s').write_text('\n'.join(lines))

    with (root/'docs/re_pass18/psyq_intr_data.csv').open('w',newline='') as f:
        w=csv.writer(f);w.writerow(['name','start','end','bytes','kind','evidence'])
        for nm,s,e,kind,ev in promoted:w.writerow([nm,f'0x{s:08X}',f'0x{e:08X}',e-s,kind,ev])

    # Rewrite each affected bin row by carving promoted intervals from it.
    by_owner={}
    for p in promoted:
        _,s,e,*_=p
        owner=next(r for r in rows if r['kind']=='bin' and r['s']<=s and e<=r['e'])
        by_owner.setdefault((owner['s'],owner['e'],owner['name']),[]).append(p)
    out=[]
    for r in rows:
        hits=by_owner.get((r['s'],r['e'],r['name']),[])
        if not hits: out.append(r); continue
        pos=r['s']; n=0
        for nm,s,e,*_ in sorted(hits,key=lambda x:x[1]):
            if pos<s:
                out.append({'s':pos,'e':s,'kind':'bin','name':f'{r["name"]}_intr{n:02d}'})
                n+=1
            out.append({'s':s,'e':e,'kind':'data','name':nm}); pos=e
        if pos<r['e']: out.append({'s':pos,'e':r['e'],'kind':'bin','name':f'{r["name"]}_intr{n:02d}'})
    with layout.open('w',newline='') as f:
        w=csv.writer(f);w.writerow(['start','end','kind','name'])
        for r in sorted(out,key=lambda x:x['s']): w.writerow([f'0x{r["s"]:08X}',f'0x{r["e"]:08X}',r['kind'],r['name']])
    print(f'promoted {sum(e-s for _,s,e,*_ in promoted)} previously-preserved Psy-Q interrupt data bytes in {len(promoted)} sections')

if __name__=='__main__': main()

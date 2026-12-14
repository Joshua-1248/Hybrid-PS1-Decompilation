#!/usr/bin/env python3
"""Recover JP entity/FX script bytecode and the static 12x16 actor script table.

Evidence is intentionally strict:
- script seeds come only from already recovered FX/ECD definition fields and the
  static actor table, whose 192 words must exactly match the independently
  recovered actor-animation CSV;
- each script is parsed as 4-byte {s16 value,s16 param} entries;
- positive entries continue; -2 is a command and must use opcode 0..44;
- -1/-3/-4 terminate the *linear serialized script* for recovery purposes;
- any other negative value rejects the seed;
- promoted byte ranges must be wholly inside currently preserved `bin` ranges.
"""
import argparse,csv,struct
from pathlib import Path

LOAD=0x80010000
SCRIPT_LO=0x80085858
SCRIPT_HI=0x800874F4
FX_BASE=0x800874F4; FX_COUNT=64; FX_SIZE=0x10
ECD_BASE=0x800878F4; ECD_COUNT=210; ECD_SIZE=0x24
ACTOR_TABLE=0x8008B204; ACTOR_ROWS=12; ACTOR_COLS=16; ACTOR_END=ACTOR_TABLE+ACTOR_ROWS*ACTOR_COLS*4


def read_rows(path):
    out=[]
    with path.open(newline='') as f:
        for r in csv.DictReader(f):
            out.append({**r,'start_i':int(r['start'],0),'end_i':int(r['end'],0)})
    return out

def owner(rows,s,e):
    return next((r for r in rows if r['kind']=='bin' and r['start_i']<=s and e<=r['end_i']),None)

def u32(payload,a): return struct.unpack_from('<I',payload,a-LOAD)[0]
def s16pair(payload,a): return struct.unpack_from('<hh',payload,a-LOAD)

def actor_expected(csv_path):
    vals=[]; names=[]
    with csv_path.open(newline='') as f:
        for r in csv.DictReader(f):
            names.append((int(r['ecd_type']),r['name']))
            for i in range(16): vals.append(int(r[f'anim_{i}'],16))
    if len(vals)!=192: raise SystemExit(f'actor CSV has {len(vals)} pointers, expected 192')
    return vals,names

def parse_script(payload,start):
    entries=[]
    for _ in range(512):
        a=start+len(entries)*4
        if a+4>SCRIPT_HI: return None,f'crosses script region end at {a:#x}'
        value,param=s16pair(payload,a)
        entries.append((a,value,param))
        if value>=0: continue
        if value==-2:
            if not 0<=param<45: return None,f'bad command opcode {param} at {a:#x}'
            continue
        if value in (-1,-3,-4): return entries,None
        return None,f'unknown negative control {value} at {a:#x}'
    return None,'over 512 entries without terminator'

def merge_intervals(intervals):
    out=[]
    for s,e in sorted(intervals):
        if out and s<=out[-1][1]: out[-1][1]=max(out[-1][1],e)
        else: out.append([s,e])
    return [tuple(x) for x in out]

def apply_layout(rows,cands):
    """cands: list (name,start,end). May occur in multiple original bin rows."""
    out=[]
    for r in rows:
        cs=[c for c in cands if r['start_i']<=c[1] and c[2]<=r['end_i']]
        if not cs:
            out.append(r); continue
        if r['kind']!='bin': raise SystemExit(f'candidate overlaps non-bin row {r["name"]}')
        pos=r['start_i']; frag=0
        for nm,s,e in sorted(cs,key=lambda x:x[1]):
            if s<pos: raise SystemExit(f'candidate overlap at {s:#x}')
            if pos<s:
                out.append({'start_i':pos,'end_i':s,'kind':'bin','name':f'{r["name"]}_es{frag:02d}'})
                frag+=1
            out.append({'start_i':s,'end_i':e,'kind':'data','name':nm}); pos=e
        if pos<r['end_i']:
            out.append({'start_i':pos,'end_i':r['end_i'],'kind':'bin','name':f'{r["name"]}_es{frag:02d}'})
    return sorted(out,key=lambda r:r['start_i'])

def ctrl_comment(v,p):
    if v>=0:return f'frame/value {v}, duration {p}'
    if v==-1:return 'LOOP / restart script'
    if v==-2:return f'COMMAND opcode {p}'
    if v==-3:return 'TERMINATE / deactivate'
    if v==-4:return 'REWIND one entry'
    return 'unknown'

def main():
    ap=argparse.ArgumentParser()
    ap.add_argument('--layout',type=Path,default=Path('config/jp_layout.csv'))
    ap.add_argument('--payload',type=Path,default=Path('build/jp/payload.bin'))
    ap.add_argument('--actor-csv',type=Path,default=Path('docs/re_pass9/actor_animation_rows_jp.csv'))
    ap.add_argument('--apply',action='store_true')
    ns=ap.parse_args()
    rows=read_rows(ns.layout); payload=ns.payload.read_bytes()

    # Validate static actor table against independently recovered rows.
    expected,row_names=actor_expected(ns.actor_csv)
    actual=[u32(payload,ACTOR_TABLE+i*4) for i in range(192)]
    if actual!=expected:
        for i,(a,b) in enumerate(zip(actual,expected)):
            if a!=b: raise SystemExit(f'actor table mismatch entry {i}: image={a:#x} csv={b:#x}')
        raise SystemExit('actor table mismatch')
    if not owner(rows,ACTOR_TABLE,ACTOR_END):
        # Fine on reruns if already data; but do not silently re-promote.
        actor_eligible=False
    else: actor_eligible=True

    seeds={}
    def add_seed(addr,source):
        if SCRIPT_LO<=addr<SCRIPT_HI and addr%4==0:
            seeds.setdefault(addr,[]).append(source)
    for i in range(FX_COUNT): add_seed(u32(payload,FX_BASE+i*FX_SIZE+8),f'fx_type_defs[{i}].script')
    for i in range(ECD_COUNT): add_seed(u32(payload,ECD_BASE+i*ECD_SIZE+8),f'ecd_type_defs[{i}].default_anim_script')
    for i,a in enumerate(actual): add_seed(a,f'actor_animation_script_table[{i//16}][{i%16}]')

    parsed={}; bad=[]
    for s in sorted(seeds):
        ent,err=parse_script(payload,s)
        if err: bad.append((s,err))
        else: parsed[s]=ent
    if bad:
        for s,e in bad[:20]: print(f'BAD {s:#x}: {e}')
        raise SystemExit(f'{len(bad)} script seeds failed grammar')

    intervals=merge_intervals((s,ent[-1][0]+4) for s,ent in parsed.items())
    # Only promote intervals currently preserved. Reruns simply skip existing data intervals.
    eligible=[]
    for s,e in intervals:
        if owner(rows,s,e): eligible.append((s,e))
        else:
            # allow already fully data on rerun
            covered=[r for r in rows if r['start_i']<=s and e<=r['end_i'] and r['kind']=='data']
            if not covered:
                raise SystemExit(f'script interval {s:#x}-{e:#x} is not wholly one bin/data row; run on a clean current layout')

    print(f'actor table: 192 pointers / {ACTOR_END-ACTOR_TABLE} bytes; eligible={actor_eligible}')
    print(f'script seeds: {len(seeds)}; grammar-valid={len(parsed)}; merged intervals={len(intervals)}; total script bytes={sum(e-s for s,e in intervals)}; eligible bytes={sum(e-s for s,e in eligible)}')
    if not ns.apply:return

    # Emit all script intervals; sections corresponding to already recovered rows are harmless only if layout references them,
    # so emit the canonical full set and use section names consistently.
    asm=Path('asm/jp/data/entity_scripts.s'); asm.parent.mkdir(parents=True,exist_ok=True)
    starts=set(seeds)
    lines=['.set noreorder','.set noat','']
    for s,e in intervals:
        nm=f'entity_scripts_{s:08x}'
        lines += [f'.section .data.{nm},"a",@progbits','.balign 4',f'.globl {nm}',f'{nm}:']
        for a in range(s,e,4):
            if a in starts:
                lab=f'entity_script_{a:08x}'
                lines += [f'.globl {lab}',f'{lab}:']
            v,p=s16pair(payload,a)
            lines.append(f'    .2byte 0x{v & 0xffff:04x}, 0x{p & 0xffff:04x}  # {a:08x}: {ctrl_comment(v,p)}')
        lines.append('')

    # Static table source, exact 12x16 pointers. Use numeric words to preserve an independent table artifact.
    lines += [f'.section .data.actor_animation_script_table,"a",@progbits','.balign 4','.globl actor_animation_script_table','actor_animation_script_table:']
    for row,(ecd_type,name) in enumerate(row_names):
        lines.append(f'    # row {row}: ECD type {ecd_type} / {name}')
        for col in range(16):
            v=actual[row*16+col]
            lines.append(f'    .word 0x{v:08x}  # anim_{col}')
    lines.append('')
    asm.write_text('\n'.join(lines))

    audit=Path('docs/re_pass18/entity_scripts.csv'); audit.parent.mkdir(parents=True,exist_ok=True)
    with audit.open('w',newline='') as f:
        w=csv.writer(f);w.writerow(['script_start','linear_end','bytes','entries','terminator','sources','evidence'])
        for s,ent in sorted(parsed.items()):
            e=ent[-1][0]+4
            w.writerow([f'0x{s:08X}',f'0x{e:08X}',e-s,len(ent),ent[-1][1],' | '.join(seeds[s]),'proven table pointer + valid 4-byte entity-script grammar through linear control terminator'])
    ta=Path('docs/re_pass18/actor_animation_script_table.csv')
    with ta.open('w',newline='') as f:
        w=csv.writer(f);w.writerow(['row','ecd_type','name']+[f'anim_{i}' for i in range(16)])
        for row,(t,n) in enumerate(row_names): w.writerow([row,t,n]+[f'0x{x:08X}' for x in actual[row*16:(row+1)*16]])

    cands=[]
    for s,e in eligible: cands.append((f'entity_scripts_{s:08x}',s,e))
    if actor_eligible:cands.append(('actor_animation_script_table',ACTOR_TABLE,ACTOR_END))
    new=apply_layout(rows,cands)
    with ns.layout.open('w',newline='') as f:
        w=csv.writer(f);w.writerow(['start','end','kind','name'])
        for r in new:w.writerow([f'0x{r["start_i"]:08X}',f'0x{r["end_i"]:08X}',r['kind'],r['name']])

if __name__=='__main__':main()

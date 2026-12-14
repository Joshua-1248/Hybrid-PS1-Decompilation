#!/usr/bin/env python3
import csv, subprocess
from pathlib import Path

ROOT=Path(__file__).resolve().parents[1]
LAYOUT=ROOT/'config/jp_layout.csv'
ELF=ROOT/'build/jp/hybrid.elf'
OUT=ROOT/'config/jp_functions.csv'

def hx(x): return f'0x{x:08X}'

def confidence(name):
    try:
        with (ROOT/'config/jp_known_symbols.csv').open(newline='') as f:
            for r in csv.DictReader(f):
                if r['name'] == name and r.get('confidence') == 'high':
                    return 'high'
    except FileNotFoundError:
        pass
    if name.startswith('func_'):
        return 'structural'
    if name.startswith(('evt_handler_','ecd_action_init_','ecd_action_update_')):
        return 'structural'
    if name in {'GsGetTimInfo','CdInit','SetFogNear','InitGeom','MulMatrix0','MulMatrix','TransMatrix','SetRotMatrix','SetColorMatrix','SetTransMatrix','SetVertex0','SetVertex1','SetVertex2','SetVertexTri','SetRGBfifo','SetIR123','SetIR0','SetSZfifo3','SetSZfifo4','SetSXSYfifo','SetRii','SetMAC123','SetData32','SetDQA','SetDQB','SetFarColor','SetGeomOffset','SetGeomScreen','RotMatrix','RotMatrixYXZ','LoadExec','_bu_init','_96_init','_96_remove','GetConf','SetMem','OpenEvent','CloseEvent','TestEvent','EnableEvent','DisableEvent','EnterCriticalSection','ExitCriticalSection','SetSp','open','lseek','read','write','close','format','firstfile2','nextfile','erase','Krom2RawAdd','ChangeClearPAD','GetSp','InitPAD2','StartPAD2','StopPAD2','PAD_init2','SysEnqIntRP','SysDeqIntRP','FlushCache','_patch_gte','distance_squared_2d'}:
        return 'high'
    if name.startswith('psyq_'):
        return 'candidate'
    if any(k in name for k in ('key','computer','passcard','difficulty','flag','iq_','load_','model_relocate','game_rand16','ecd_set_action','ecd_update_all','ecd_relink_room','ecd_update_by_type','ecd_init_by_type','room_action_dispatch','use_item','mainman')):
        return 'high'
    return 'descriptive'

ranges=[]
with LAYOUT.open(newline='') as f:
    for r in csv.DictReader(f):
        if r['kind'] not in ('asm','c'): continue
        ranges.append((int(r['start'],0),int(r['end'],0),r['name'],r['kind']))

nm=subprocess.check_output(['nm','-n',str(ELF)],text=True)
syms=[]
for line in nm.splitlines():
    parts=line.split()
    if len(parts)!=3 or parts[1] not in ('T','t'): continue
    addr=int(parts[0],16); name=parts[2]
    if name.startswith('.L'):
        continue
    for start,end,module,kind in ranges:
        if start <= addr < end:
            syms.append((addr,name,start,end,module,kind)); break
syms.sort()
rows=[]
for i,(addr,name,start,end,module,kind) in enumerate(syms):
    next_addr=end
    for j in range(i+1,len(syms)):
        if syms[j][4] != module or syms[j][0] >= end:
            break
        if syms[j][0] > addr:
            next_addr=syms[j][0]
            break
    rows.append({
        'address':hx(addr),'end':hx(next_addr),'size':next_addr-addr,
        'name':name,'module':module,'status':('exact_c' if kind=='c' else 'exact_asm'),'confidence':confidence(name),
        'notes':''
    })
with OUT.open('w',newline='') as f:
    w=csv.DictWriter(f,fieldnames=rows[0].keys()); w.writeheader(); w.writerows(rows)
print(f'wrote {OUT}: {len(rows)} promoted symbols')

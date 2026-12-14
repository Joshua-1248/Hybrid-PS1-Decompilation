#!/usr/bin/env python3
from pathlib import Path
import csv, hashlib, math, re, struct, sys

LOAD=0x80010000
END=0x800DA800
PAYLOAD_SIZE=END-LOAD
CANON_SHA='968f3ed561728c4212b44a3593fcf4d5331f9858a6a482e78ba8581bb5b32401'
ROOT=Path(__file__).resolve().parents[1]
LAYOUT=ROOT/'config/jp_layout.csv'
DOC=ROOT/'docs/re_pass18'
ASM_DATA=ROOT/'asm/jp/data'
BASEROM=Path(sys.argv[1]) if len(sys.argv)>1 else ROOT/'baserom.jp.exe'
EU_EXE=Path(sys.argv[2]) if len(sys.argv)>2 else None
US_EXE=Path(sys.argv[3]) if len(sys.argv)>3 else None
BUILD_EXE=ROOT/'build/jp/P69.EXE'
BUILD_PAYLOAD=ROOT/'build/jp/image.bin'
OUT=ROOT/'docs/re_pass20/hard_audit.txt'

checks=[]
def ok(name, detail=''):
    checks.append((name, True, detail))
def fail(name, detail):
    checks.append((name, False, detail)); raise AssertionError(f'{name}: {detail}')
def addr_off(a): return a-LOAD
def u32(*args):
    p,a = (payload,args[0]) if len(args)==1 else args
    return struct.unpack_from('<I',p,addr_off(a))[0]
def u16(p,a): return struct.unpack_from('<H',p,addr_off(a))[0]
def s16pair(p,a): return struct.unpack_from('<hh',p,addr_off(a))
def read_csv(path):
    with path.open(newline='') as f: return list(csv.DictReader(f))
def parse_int(s): return int(s,0)
def printable_c_string(p,a,maxlen=4096):
    if not LOAD <= a < END: return None
    b=[]
    for i in range(maxlen):
        off=addr_off(a)+i
        if off>=len(p): return None
        c=p[off]
        if c==0: return bytes(b)
        # permit common whitespace used by debug strings
        if c not in (9,10,13) and not (0x20 <= c <= 0x7e): return None
        b.append(c)
    return None

def parse_script(p,a):
    pos=a; n=0
    while LOAD <= pos <= END-4 and n<4096:
        v,param=s16pair(p,pos); pos+=4; n+=1
        if v>=0: continue
        if v==-2:
            if not 0 <= param <= 44: return None
            continue
        if v in (-1,-3,-4): return (pos,n,v)
        return None
    return None

# canonical input
if not BASEROM.exists(): fail('canonical baserom exists', str(BASEROM))
ref=BASEROM.read_bytes()
if len(ref)!=831488: fail('canonical baserom size', str(len(ref)))
sha=hashlib.sha256(ref).hexdigest()
if sha!=CANON_SHA: fail('canonical baserom SHA-256', sha)
payload=ref[0x800:0x800+PAYLOAD_SIZE]
ok('canonical baserom identity', f'{len(ref)} bytes, sha256={sha}')

# layout
rows=[]
for r in read_csv(LAYOUT):
    s=parse_int(r['start']); e=parse_int(r['end'])
    rows.append({**r,'s':s,'e':e})
if not rows or rows[0]['s']!=LOAD or rows[-1]['e']!=END: fail('layout bounds', f'{rows[0]["s"]:#x}..{rows[-1]["e"]:#x}')
for i,r in enumerate(rows):
    if not r['s']<r['e']: fail('layout positive spans', r['name'])
    if r['kind'] not in {'bin','asm','data','c','zero','bss','pad'}: fail('layout kind', f'{r["name"]}: {r["kind"]}')
    if i and rows[i-1]['e']!=r['s']: fail('layout continuity', f'{rows[i-1]["name"]} -> {r["name"]}: {rows[i-1]["e"]:#x}!={r["s"]:#x}')
kind_bytes={k:sum(r['e']-r['s'] for r in rows if r['kind']==k) for k in ('asm','data','c','zero','bss','pad','bin')}
if sum(kind_bytes.values())!=PAYLOAD_SIZE: fail('layout byte accounting', repr(kind_bytes))
expected={'asm':458460,'data':366863,'c':328,'zero':0,'bss':0,'pad':3789,'bin':0}
if kind_bytes!=expected: fail('authoritative layout totals', f'{kind_bytes} != {expected}')
ok('layout continuity/accounting', f'{len(rows)} rows; '+', '.join(f'{k}={v}' for k,v in kind_bytes.items()))

# every data row has exactly one emitted .data.NAME section; no orphan emitted data sections
section_re=re.compile(r'^\.section\s+\.data\.([A-Za-z0-9_.$-]+)',re.M)
seen={}
for p in ASM_DATA.glob('*.s'):
    for name in section_re.findall(p.read_text(errors='replace')):
        seen.setdefault(name,[]).append(p.name)
data_names=[r['name'] for r in rows if r['kind']=='data']
missing=[n for n in data_names if n not in seen]
dupe={n:v for n,v in seen.items() if len(v)!=1}
orphans=sorted(set(seen)-set(data_names))
if missing or dupe or orphans: fail('data section ownership', f'missing={missing[:5]} dupes={list(dupe.items())[:5]} orphans={orphans[:5]}')
ok('data section ownership', f'{len(data_names)} layout data rows == {len(seen)} unique emitted sections')

# helper: reconstructed layout interval name/kind
def containing(a, kinds=None):
    for r in rows:
        if r['s']<=a<r['e'] and (kinds is None or r['kind'] in kinds): return r
    return None

def range_fully_kind(s,e,kind):
    pos=s
    for r in rows:
        if r['e']<=s or r['s']>=e: continue
        a=max(s,r['s']); b=min(e,r['e'])
        if a!=pos or r['kind']!=kind: return False
        pos=b
    return pos==e

# switch tables
audit=read_csv(DOC/'auto_switch_tables.csv')
for r in audit:
    s=parse_int(r['start']); e=parse_int(r['end']); entries=int(r['entries'])
    if e-s != entries*4: fail('switch table length', r['table'])
    lr=next((x for x in rows if x['s']==s and x['e']==e and x['kind']=='data' and x['name']==r['table']),None)
    if not lr: fail('switch table layout identity', r['table'])
    for a in range(s,e,4):
        v=u32(a)
        cr=containing(v, {'asm','c'})
        if not cr or v%4: fail('switch table target', f'{r["table"]} {a:#x}->{v:#x}')
ok('switch-table invariants', f'{len(audit)} tables, {sum(int(r["bytes"]) for r in audit)} bytes')

# referenced strings
rs=read_csv(DOC/'auto_referenced_strings.csv')
for r in rs:
    s=parse_int(r['start']); e=parse_int(r['end'])
    b=printable_c_string(payload,s)
    if b is None or s+len(b)+1!=e: fail('referenced string parse', r['label'])
    if int(r['reference_count'])<1: fail('referenced string xref count', r['label'])
ok('direct referenced-string invariants', f'{len(rs)} strings, {sum(int(r["bytes"]) for r in rs)} bytes')

# cross-build orphan strings: JP ownership/bytes plus independent EU+US exact-sequence corroboration
xs=read_csv(DOC/'crossbuild_orphan_strings.csv')
if not EU_EXE or not US_EXE: fail('cross-build retail refs supplied', 'usage: audit_recovered_data.py <JP> <EU> <US>')
if not EU_EXE.exists() or not US_EXE.exists(): fail('cross-build retail refs exist', f'EU={EU_EXE} US={US_EXE}')
eu_raw=EU_EXE.read_bytes()[0x800:]
us_raw=US_EXE.read_bytes()[0x800:]
for r in xs:
    s=parse_int(r['start']); e=parse_int(r['end'])
    b=printable_c_string(payload,s)
    if b is None or s+len(b)+1!=e: fail('cross-build string JP parse', r['name'])
    lr=next((x for x in rows if x['s']==s and x['e']==e and x['kind']=='data' and x['name']==r['name']),None)
    if not lr: fail('cross-build string layout identity', r['name'])
    seq=b+b'\0'
    ce=eu_raw.count(seq); cu=us_raw.count(seq)
    if ce<1 or cu<1: fail('cross-build string retail corroboration', f'{r["name"]}: EU={ce} US={cu}')
    if ce!=int(r['eu_occurrences']) or cu!=int(r['us_occurrences']): fail('cross-build string occurrence counts', f'{r["name"]}: now EU={ce} US={cu} csv={r["eu_occurrences"]}/{r["us_occurrences"]}')
ok('cross-build orphan-string invariants', f'{len(xs)} JP strings / {sum(int(r["bytes"]) for r in xs)} bytes independently present in EU and US')

# fixed engine tables
fx=[('fx_type_defs',0x800874F4,0x800878F4),('ecd_type_defs',0x800878F4,0x8008967C),('weapon_attack_defs',0x8008968C,0x80089C0C),('entity_script_fx_compatibility',0x8008A424,0x8008A460),('event_handler_table',0x8008A874,0x8008AA14)]
fcsv={r['name']:r for r in read_csv(DOC/'fixed_engine_tables.csv')}
for name,s,e in fx:
    r=fcsv.get(name)
    if not r or parse_int(r['start'])!=s or parse_int(r['end'])!=e: fail('fixed engine table bounds', name)
    lr=next((x for x in rows if x['s']==s and x['e']==e and x['kind']=='data' and x['name']==name),None)
    if not lr: fail('fixed engine table layout', name)
# event handlers point to code
for a in range(0x8008A874,0x8008AA14,4):
    v=u32(a)
    if not containing(v, {'asm','c'}): fail('event handler pointer target', f'{a:#x}->{v:#x}')
ok('fixed engine-table invariants', f'{len(fx)} tables, {sum(e-s for _,s,e in fx)} bytes')

# EVT 11x3 lookup matrices
evt_rows=read_csv(DOC/'evt_lookup_matrices.csv')
if len(evt_rows)!=4: fail('EVT lookup matrix count', str(len(evt_rows)))
expected_bases=[0x8008A460,0x8008A4E4,0x8008A568,0x8008A5EC]
for i,(r,s) in enumerate(zip(evt_rows,expected_bases)):
    e=s+0x84
    if parse_int(r['start'])!=s or parse_int(r['end'])!=e or int(r['rows'])!=11 or int(r['columns'])!=3 or int(r['entry_size'])!=4:
        fail('EVT lookup matrix shape', f'{r}')
    lr=next((x for x in rows if x['s']==s and x['e']==e and x['kind']=='data' and x['name']==r['name']),None)
    if not lr: fail('EVT lookup matrix layout identity', r['name'])
# Recovered JP EVT routine materializes all four table bases directly.
evt_src=(ROOT/'asm/jp/game/evt/evt_module_pre_nop.s').read_text(errors='replace').lower()
for lo in ('2442a460','2442a4e4','2442a568','2442a5ec'):
    if lo not in evt_src: fail('EVT lookup matrix JP code xref', lo)
ok('EVT lookup-matrix invariants', '4 matrices x 11 rows x 3 columns x 4 bytes; all four bases directly materialized by recovered JP EVT code')

# actor table must match recovered actor CSV and all values parse as scripts
actor_rows=read_csv(DOC/'actor_animation_script_table.csv')
if len(actor_rows)!=12: fail('actor animation row count', str(len(actor_rows)))
actor_vals=[]
for r in actor_rows:
    for i in range(16): actor_vals.append(parse_int(r[f'anim_{i}']))
static=[u32(payload,0x8008B204+i*4) for i in range(192)]
if static!=actor_vals: fail('static actor animation table bytes', 'CSV != payload')
for v in static:
    if parse_script(payload,v) is None: fail('actor animation script target grammar', f'{v:#x}')
# cross-check original Pass9 rows if present
p9=DOC.parent/'re_pass9'/'actor_animation_rows_jp.csv'
if p9.exists():
    raw=p9.read_text()
    # accept the known pointers appearing textually, ensuring all static ptr values are represented often enough is too strict due duplicates
    missing_unique=[v for v in sorted(set(static)) if f'0x{v:08X}' not in raw and f'0x{v:08x}' not in raw]
    if missing_unique: fail('actor table Pass9 cross-check', f'{len(missing_unique)} unique pointers absent; first {missing_unique[0]:#x}')
ok('static actor-animation table', '0x8008B204..0x8008B504, 12x16 pointers, all script-valid')

# entity scripts CSV grammar
sc=read_csv(DOC/'entity_scripts.csv')
for r in sc:
    s=parse_int(r['script_start']); e=parse_int(r['linear_end'])
    got=parse_script(payload,s)
    if got is None: fail('entity script grammar', f'{s:#x}')
    ge,gn,gt=got
    if ge!=e or gn!=int(r['entries']) or gt!=int(r['terminator']): fail('entity script audit row', f'{s:#x} got={got} csv={(e,int(r["entries"]),int(r["terminator"]))}')
ok('entity-script grammar invariants', f'{len(sc)} unique seeded scripts; every linear parse agrees with audit CSV')

# string pointer tables + target strings
st=read_csv(DOC/'string_pointer_tables.csv')
for r in st:
    s=parse_int(r['start']); e=parse_int(r['end']); n=int(r['entries'])
    if e-s!=n*4 or int(r['xref_count'])<1: fail('string pointer table shape/xref', r['table'])
    for a in range(s,e,4):
        v=u32(a)
        if printable_c_string(payload,v) is None: fail('string pointer table target', f'{r["table"]} {a:#x}->{v:#x}')
trs=read_csv(DOC/'table_referenced_strings.csv')
for r in trs:
    s=parse_int(r['start']); e=parse_int(r['end']); b=printable_c_string(payload,s)
    if b is None or s+len(b)+1!=e: fail('table-referenced string parse', r['label'])
ok('string-pointer table invariants', f'{len(st)} tables + {len(trs)} promoted target strings')

# entity render records + ptr table
rr=read_csv(DOC/'entity_render_records.csv'); rp=read_csv(DOC/'entity_render_record_ptrs.csv')
if len(rp)!=652: fail('render pointer table entry count', str(len(rp)))
vals=[parse_int(r['pointer']) for r in rp]
if len(set(vals))!=621: fail('render pointer unique target count', str(len(set(vals))))
if vals != [u32(payload,0x8008E55C+i*4) for i in range(652)]: fail('render pointer table payload identity','CSV mismatch')
starts=sorted(set(vals))
if starts[0]!=0x8008CF80 or starts[-1]!=0x8008E558: fail('render record pool pointer extrema', f'{starts[0]:#x}..{starts[-1]:#x}')
if len(rr)!=621: fail('render record count',str(len(rr)))
allowed_sizes={4,8,12,16,20,44}
for i,r in enumerate(rr):
    s=parse_int(r['start']); e=parse_int(r['end']); selector=int(r['selector'])
    if s!=starts[i] or (e-s) not in allowed_sizes or selector>=14: fail('render record invariant', f'row {i} {s:#x}-{e:#x} selector={selector}')
    if (u16(payload,s)&0xf)!=selector: fail('render selector payload identity', f'{s:#x}')
ok('ECD render-record invariants', '621 records / 652 pointers; pool 0x8008CF80..0x8008E55C; selectors <14')

# ammo maxima
am=read_csv(DOC/'ammo_maximums.csv')
if len(am)!=7: fail('ammo maximum count',str(len(am)))
expected_am=[200,100,100,800,50,10,15]
for i,r in enumerate(am):
 a=0x80089C0C+i*2
 if parse_int(r['address'])!=a or int(r['max'])!=expected_am[i] or u16(payload,a)!=expected_am[i]: fail('ammo maximum invariant',f'row {i}')
lr=next((x for x in rows if x['s']==0x80089C0C and x['e']==0x80089C1A and x['kind']=='data' and x['name']=='ammo_maximums'),None)
if not lr: fail('ammo maxima layout','missing')
ok('ammo maxima', '7 classes at 0x80089C0C..0x80089C1A')

# direct code-referenced globals
cg=read_csv(DOC/'code_referenced_globals.csv')
for r in cg:
 s=parse_int(r['start']);e=parse_int(r['end'])
 if int(r['dereference_count'])<1 or e<=s: fail('code-referenced global row',r['name'])
 if not range_fully_kind(s,e,'data'): fail('code-referenced global semantic coverage',r['name'])
ok('code-referenced global invariants',f'{len(cg)} objects, {sum(int(r["bytes"]) for r in cg)} bytes with recovered-code dereferences')

# $gp-relative globals
gg=read_csv(DOC/'gp_globals.csv')
GP=0x8009D054
for r in gg:
 s=parse_int(r['start']); e=parse_int(r['end'])
 if parse_int(r['gp'])!=GP or int(r['dereference_count'])<1 or e<=s: fail('gp global row',r['name'])
 if not range_fully_kind(s,e,'data'): fail('gp global semantic coverage',r['name'])
ok('gp-relative global invariants',f'{len(gg)} objects, {sum(int(r["bytes"]) for r in gg)} bytes; GP=0x{GP:08X}')

# code-sized MUSAK/SFX runtime load buffers
ab=read_csv(DOC/'audio_runtime_buffers.csv')
expected_ab={
 'musak_sample_header_buffer':(0x800C22C8,0x800C49D8),
 'musak_sample_bank_handle':(0x800C49D8,0x800C49DC),
 'musak_sample_data_buffer':(0x800C49DC,0x800CDE4C),
 'sfx_sample_header_buffer':(0x800CDEFC,0x800D7754),
 'sfx_sample_bank_handle':(0x800D7754,0x800D7758),
}
if len(ab)!=5: fail('audio runtime object count',str(len(ab)))
for r in ab:
 name=r['name']; s=parse_int(r['start']); e=parse_int(r['end'])
 if name not in expected_ab or (s,e)!=expected_ab[name]: fail('audio runtime bounds',f'{name} {s:#x}-{e:#x}')
 if any(payload[s-LOAD:e-LOAD]): fail('audio runtime retail bytes',name)
 lr=next((x for x in rows if x['s']==s and x['e']==e and x['kind']=='data' and x['name']==name),None)
 if not lr: fail('audio runtime layout identity',name)
# literal pointer/maximum-size evidence in recovered JP loader code
word=lambda a:u32(a)
proof={
 0x8006783C:0x3C05800C,0x80067840:0x24A522C8,0x80067848:0x24062710,
 0x80067974:0x3C10800C,0x80067978:0x261049DC,0x80067988:0x34069470,
 0x80067E0C:0x3C05800D,0x80067E10:0x24A5DEFC,0x80067E18:0x34069858,
 0x80067884:0x3C10800C,0x80067888:0x261049D8,0x80067E54:0x3C10800D,0x80067E58:0x26107754,
}
for a,w in proof.items():
 if word(a)!=w: fail('audio loader literal evidence',f'{a:#x}: {word(a):#010x}!={w:#010x}')
ok('audio runtime buffer invariants',f'5 code-sized zero-initialized objects, {sum(e-s for s,e in expected_ab.values())} bytes')

# LibCD cache/storage arrays
lc=read_csv(DOC/'libcd_runtime_data.csv')
expected_lc={
 'libcd_file_cache':(0x800D8170,0x800D8770,64,24),
 'libcd_directory_cache':(0x800D8770,0x800D9D70,128,44),
 'libcd_sector_buffer':(0x800D9D70,0x800DA570,1,2048),
}
if len(lc)!=3: fail('LibCD runtime object count',str(len(lc)))
for r in lc:
 name=r['name']; s=parse_int(r['start']); e=parse_int(r['end']); c=int(r['count']); st=int(r['stride'])
 if name not in expected_lc or (s,e,c,st)!=expected_lc[name]: fail('LibCD runtime shape',f'{name} {s:#x}-{e:#x} {c}x{st}')
 if any(payload[s-LOAD:e-LOAD]): fail('LibCD runtime retail bytes',name)
 lr=next((x for x in rows if x['s']==s and x['e']==e and x['kind']=='data' and x['name']==name),None)
 if not lr: fail('LibCD runtime layout identity',name)
# selected code-shape proof: file cache stride/count, directory stride/count, sector upper bound
proof={0x80083D18:0x26100018,0x80083D24:0x2A420040,0x800840E8:0x2652002C,0x800840F0:0x2A020080,0x80083FDC:0x28E20080,0x80083FE8:0x3C02800E,0x80083FEC:0x2442A570}
for a,w in proof.items():
 if u32(a)!=w: fail('LibCD code-shape evidence',f'{a:#x}: {u32(a):#010x}!={w:#010x}')
ok('LibCD runtime invariants','64x24 file cache + 128x44 directory cache + 2048-byte sector buffer = 9216 bytes')

# high-confidence zero-initialized runtime pools
zp=read_csv(DOC/'runtime_zero_pools.csv')
expected_zp={
 'trigger_runtime_pool':(0x800A0B94,0x800A4884),
 'player_start_pool':(0x800A4884,0x800A48E4),
 'room_draw_order_offsets':(0x800A6088,0x800A6888),
 'room_draw_order_pool':(0x800A6888,0x800C2088),
}
if len(zp)!=4: fail('runtime zero-pool count',str(len(zp)))
for r in zp:
 name=r['name']; s=parse_int(r['start']); e=parse_int(r['end'])
 if name not in expected_zp or (s,e)!=expected_zp[name]: fail('runtime zero-pool bounds',f'{name} {s:#x}-{e:#x}')
 if any(payload[s-LOAD:e-LOAD]): fail('runtime zero-pool retail bytes',name)
 lr=next((x for x in rows if x['s']==s and x['e']==e and x['kind']=='data' and x['name']==name),None)
 if not lr: fail('runtime zero-pool layout identity',name)
ok('runtime zero-pool invariants',f'4 proven pools, {sum(e-s for s,e in expected_zp.values())} zero-initialized bytes')

# Psy-Q LIBETC interrupt runtime storage + callback table
pi=read_csv(DOC/'psyq_intr_data.csv')
if len(pi)!=3: fail('Psy-Q interrupt data section count',str(len(pi)))
# startIntr proves the clear base and exact 0x41A-word span
intr_proof={
 0x8006D8B0:0x3C108009,0x8006D8B4:0x26106D10,
 0x8006D900:0x0C01B77D,0x8006D904:0x2405041A,
 0x8006D908:0x0C02133E,0x8006D90C:0x26040038,
 0x8006D920:0x3C108009,0x8006D924:0x26106D4C,
 0x8006D92C:0x26020FDC,0x8006D934:0xAE020000,
}
for a,w in intr_proof.items():
 if u32(a)!=w: fail('Psy-Q interrupt JP code proof',f'{a:#x}: {u32(a):#010x}!={w:#010x}')
if 0x80097D78-0x80096D10 != 0x41A*4: fail('Psy-Q interrupt clear-span arithmetic','unexpected size')
if any(payload[0x80096D10-LOAD:0x80097D78-LOAD]): fail('Psy-Q interrupt runtime retail init','clear span contains nonzero bytes')
cb=[u32(payload,0x80097D78+i*4) for i in range(8)]
expected_cb=[0x800159F4,0,0x8006DB6C,0x8006D8A8,0x8006DCC0,0,0x8006DD6C,0x80096D10]
if cb!=expected_cb: fail('Psy-Q interrupt callback record',repr(cb))
wrapper_proof={
 0x8006D714:0x8C427D98,0x8006D720:0x8C42000C,
 0x8006D744:0x8C427D98,0x8006D750:0x8C420008,
 0x8006D774:0x8C427D98,0x8006D780:0x8C420004,
 0x8006D7A8:0x8C427D98,0x8006D7B4:0x8C420014,
 0x8006D808:0x8C427D98,0x8006D814:0x8C420010,
 0x8006D838:0x8C427D98,0x8006D844:0x8C420018,
}
for a,w in wrapper_proof.items():
 if u32(a)!=w: fail('Psy-Q callback-wrapper member proof',f'{a:#x}')
# All three newly emitted rows must retain exact layout ownership.
for r in pi:
 ss=parse_int(r['start']); ee=parse_int(r['end'])
 lr=next((x for x in rows if x['s']==ss and x['e']==ee and x['kind']=='data' and x['name']==r['name']),None)
 if not lr: fail('Psy-Q interrupt layout identity',r['name'])
ok('Psy-Q interrupt runtime invariants','0x41A-word clear block + 32-byte callback table proven by JP startIntr/wrappers')

# Psy-Q packed fixed-point sine/cosine table
sincos_start=0x80098120; sincos_end=0x8009C120
lr=next((x for x in rows if x['s']==sincos_start and x['e']==sincos_end and x['kind']=='data' and x['name']=='psyq_sincos_table'),None)
if not lr: fail('Psy-Q sin/cos table layout identity','missing 0x80098120..0x8009c120 data row')
if sincos_end-sincos_start != 4096*4: fail('Psy-Q sin/cos table size',hex(sincos_end-sincos_start))
# RotMatrix masks angles to 12 bits, scales the index by 4, and loads from 0x80098120.
sincos_code_proof={
 0x8006E8B8:0x31F90FFF, 0x8006E8C8:0x000FC080,
 0x8006E8CC:0x3C19800A, 0x8006E8D4:0x8F398120,
 0x8006E91C:0x31F90FFF, 0x8006E92C:0x000FC080,
 0x8006E930:0x3C19800A, 0x8006E938:0x8F398120,
 0x8006EB48:0x31F90FFF, 0x8006EB58:0x000FC080,
 0x8006EB5C:0x3C19800A, 0x8006EB64:0x8F398120,
}
for a,w in sincos_code_proof.items():
 if u32(a)!=w: fail('Psy-Q sin/cos JP code proof',f'{a:#x}: {u32(a):#010x}!={w:#010x}')
# Each word packs low signed s16 sine and high signed s16 cosine at Q12 scale.
def sc(idx):
 w=u32(payload,sincos_start+idx*4)
 lo=struct.unpack('<h',struct.pack('<H',w&0xffff))[0]
 hi=struct.unpack('<h',struct.pack('<H',(w>>16)&0xffff))[0]
 return lo,hi
quarters={0:(0,4096),1024:(4096,0),2048:(0,-4096),3072:(-4096,0),4095:(0,4096)}
for idx,pair in quarters.items():
 if sc(idx)!=pair: fail('Psy-Q sin/cos quarter-turn values',f'{idx}: {sc(idx)} != {pair}')
# The emitted source must contain exactly 4096 packed words matching the canonical payload.
src=(ASM_DATA/'psyq_sincos_table.s').read_text()
words=[int(x,16) for x in re.findall(r'^\s*\.word\s+0x([0-9a-fA-F]{8})\s*$',src,re.M)]
if len(words)!=4096: fail('Psy-Q sin/cos emitted word count',str(len(words)))
for i,w in enumerate(words):
 if w!=u32(payload,sincos_start+i*4): fail('Psy-Q sin/cos emitted byte identity',f'entry {i}: {w:#x}!={u32(payload,sincos_start+i*4):#x}')
ok('Psy-Q sin/cos table invariants','4096 packed Q12 {sin,cos} entries; JP RotMatrix/RotMatrixYXZ base+mask proof')

# Game Q16 sine lookup table used by movement/angle code
gsin_start=0x8008F91C; gsin_end=0x8009391C
lr=next((x for x in rows if x['s']==gsin_start and x['e']==gsin_end and x['kind']=='data' and x['name']=='game_sin_q16_table'),None)
if not lr: fail('game Q16 sine-table layout identity','missing 0x8008f91c..0x8009391c data row')
if gsin_end-gsin_start != 4096*4: fail('game Q16 sine-table size',hex(gsin_end-gsin_start))
# Recovered gameplay code indexes 0x8008F91C with angle*4; complementary-angle path masks to 12 bits.
gsin_code_proof={
 0x80023854:0x86240052, 0x8002385C:0x00041080,
 0x80023860:0x3C018009, 0x80023868:0x8C22F91C,
 0x800238A4:0x00441023, 0x800238A8:0x30420FFF,
 0x800238AC:0x00021080, 0x800238B0:0x3C018009,
 0x800238B8:0x8C22F91C,
}
for a,w in gsin_code_proof.items():
 if u32(a)!=w: fail('game Q16 sine JP code proof',f'{a:#x}: {u32(a):#010x}!={w:#010x}')
def gs(idx): return struct.unpack('<i',struct.pack('<I',u32(payload,gsin_start+idx*4)))[0]
quarters={0:0,1024:65536,2048:0,3072:-65536,4095:-101}
for idx,v in quarters.items():
 if gs(idx)!=v: fail('game Q16 sine quadrant values',f'{idx}: {gs(idx)} != {v}')
src=(ASM_DATA/'game_sin_q16_table.s').read_text()
words=[int(x,16) for x in re.findall(r'^\s*\.word\s+0x([0-9a-fA-F]{8})\s*$',src,re.M)]
if len(words)!=4096: fail('game Q16 sine emitted word count',str(len(words)))
for i,w in enumerate(words):
 if w!=u32(payload,gsin_start+i*4): fail('game Q16 sine emitted byte identity',f'entry {i}')
ok('game Q16 sine-table invariants','4096 signed Q16 samples; recovered gameplay base/index/mask proof')


# Game arctangent lookup tables + rand8 table + 4x player preset records.
mt=read_csv(DOC/'math_runtime_tail_tables.csv')
if len(mt)!=6: fail('math/runtime tail table count',str(len(mt)))
expected_tail={
 'game_atan_ratio512_table':(0x8009391C,0x8009591C,4096,2),
 'game_atan_ratio16_table':(0x8009591C,0x8009691C,2048,2),
 'game_rand8_table':(0x8009691C,0x80096A1C,256,1),
 'player_runtime_preset_records':(0x80096A1C,0x80096AFC,4,56),
 'password_weapon_encode_map':(0x80096AFC,0x80096BBC,4,48),
 'password_weapon_decode_map':(0x80096BBC,0x80096C0C,4,20),
}
for r in mt:
 name=r['name']; ss=parse_int(r['start']); ee=parse_int(r['end'])
 if name not in expected_tail: fail('math/runtime tail table name',name)
 es,ev,en,esz=expected_tail[name]
 if (ss,ee,int(r['entries']),int(r['entry_size'])) != (es,ev,en,esz):
  fail('math/runtime tail table shape',f'{name}: {(ss,ee,int(r["entries"]),int(r["entry_size"]))}')
 lr=next((x for x in rows if x['s']==ss and x['e']==ee and x['kind']=='data' and x['name']==name),None)
 if not lr: fail('math/runtime tail layout identity',name)
# Both atan tables are exact mathematical lookup tables, not merely pattern-matched bytes.
for base,count,denom,label in [
 (0x8009391C,4096,512.0,'atan ratio512'),
 (0x8009591C,2048,16.0,'atan ratio16'),
]:
 vals=struct.unpack_from('<%dH'%count,payload,base-LOAD)
 for i,v in enumerate(vals):
  exp=round(math.atan(i/denom)*4096/(2*math.pi))
  if v!=exp: fail(f'{label} formula',f'entry {i}: {v}!={exp}')
# Exact whole-table lineage match in both 6.03 retail siblings.
for js,je,es,us,label in [
 (0x8009391C,0x8009591C,0x8009AB44,0x8009AB34,'atan ratio512'),
 (0x8009591C,0x8009691C,0x8009CB44,0x8009CB34,'atan ratio16'),
 (0x8009691C,0x80096AFC,0x8009DB44,0x8009DB34,'rand8 + player presets'),
]:
 jb=payload[js-LOAD:je-LOAD]
 eb=eu_raw[es-LOAD:es-LOAD+len(jb)]; ub=us_raw[us-LOAD:us-LOAD+len(jb)]
 if jb!=eb or jb!=ub: fail('math/runtime tail cross-build identity',label)
# JP game_rand8 proves 8-bit index wrap and table base 0x8009691C.
rand8_proof={
 0x8006A014:0x24420001,0x8006A018:0x304200FF,
 0x8006A024:0x3C018009,0x8006A028:0x00220821,0x8006A02C:0x9022691C,
}
for a,w in rand8_proof.items():
 if u32(a)!=w: fail('game_rand8 JP code proof',f'{a:#x}')
rt=payload[0x8009691C-LOAD:0x80096A1C-LOAD]
if len(rt)!=256: fail('game_rand8 lookup-table size',f'len={len(rt)}')
# JP preset loader computes index*56 and reads the record through +0x32.
preset_proof={
 0x8006B638:0x000410C0,0x8006B63C:0x00441023,0x8006B640:0x000210C0,
 0x8006B644:0x3C038009,0x8006B648:0x24636A1C,0x8006B64C:0x00431021,
 0x8006B680:0x84430032,0x8006B68C:0x84430000,0x8006B7C0:0x84420030,
}
for a,w in preset_proof.items():
 if u32(a)!=w: fail('player preset JP code proof',f'{a:#x}: {u32(a):#010x}!={w:#010x}')
# Password/save carried-weapon maps are directly indexed by recovered encoder/decoder code.
encode_proof={
 0x8006A550:0x3C158009,0x8006A554:0x26B56AFC,
 0x8006A57C:0x00021840,0x8006A580:0x00621821,0x8006A584:0x00031900,
 0x8006A58C:0x00051040,0x8006A590:0x00431021,0x8006A594:0x84420000,
 0x8006A5CC:0x28420018,
}
for a,w in encode_proof.items():
 if u32(a)!=w: fail('password weapon-encode JP code proof',f'{a:#x}')
decode_proof={
 0x8006AD50:0x3C078009,0x8006AD54:0x24E76BBC,
 0x8006AD84:0x00031080,0x8006AD88:0x00431021,0x8006AD8C:0x00021080,
 0x8006AD94:0x00041840,0x8006AD98:0x00621821,0x8006AD9C:0x84620000,
 0x8006ADA4:0x2442FFF8,0x8006ADC4:0x2842000A,
}
for a,w in decode_proof.items():
 if u32(a)!=w: fail('password weapon-decode JP code proof',f'{a:#x}')
# Table-value invariants: encoder emits only -1 or encoded bit 0..9; decoder names weapon slots 8..23.
enc=struct.unpack_from('<96h',payload,0x80096AFC-LOAD)
dec=struct.unpack_from('<40h',payload,0x80096BBC-LOAD)
if any(v < -1 or v > 9 for v in enc): fail('password weapon-encode value range',repr(sorted(set(enc))))
if any(v < 8 or v > 23 for v in dec): fail('password weapon-decode value range',repr(sorted(set(dec))))
# Whole 272-byte map tail is byte-identical in both later retail siblings.
jb=payload[0x80096AFC-LOAD:0x80096C0C-LOAD]
if jb!=eu_raw[0x8009DD24-LOAD:0x8009DE34-LOAD] or jb!=us_raw[0x8009DD14-LOAD:0x8009DE24-LOAD]:
 fail('password weapon-map cross-build identity','EU/US mismatch')
# Emitted source must carry all six data sections exactly once.
for name in expected_tail:
 if name not in seen or len(seen[name])!=1: fail('math/runtime tail emitted section',name)
ok('atan/rand8/player/password-map invariants','12288 atan bytes formula-exact; rand8 + 4 player presets + bidirectional 4-variant password weapon maps')



# Text input work buffer: two independent JP routines prove 16 x u16 storage
# (15 payload entries plus u16 terminator) at 0x800A5428.
twb_start,twb_end=0x800A5428,0x800A5448
lr=next((x for x in rows if x['s']==twb_start and x['e']==twb_end and x['kind']=='data' and x['name']=='text_input_work_buffer'),None)
if not lr: fail('text work-buffer layout identity','0x800A5428..0x800A5448')
if any(payload[twb_start-LOAD:twb_end-LOAD]): fail('text work-buffer retail zero state','non-zero byte')
textbuf_proof={
 0x80044ECC:0x3C03800A,0x80044ED0:0x24635428,0x80044EE4:0x24630002,
 0x80044EEC:0x2842000F,0x80044F0C:0x03E00008,0x80044F10:0xA4600000,
 0x80044FC8:0x3C10800A,0x80044FCC:0x26105428,0x80044FE4:0x26100002,
 0x80044FEC:0x2842000F,0x80045008:0x08011408,0x8004500C:0xA6000000,
}
for a,w in textbuf_proof.items():
 if u32(a)!=w: fail('text work-buffer JP code proof',f'{a:#x}')
ok('text input work-buffer invariants','32 bytes = 16 x u16; +2 stride, 15-entry payload cap, zero terminator')

# 32 x 0x28 runtime-record pool.  auto_static_8001a028 walks exactly 32
# records starting at 0x8009E9B0 and stores the resulting index immediately
# after the pool at 0x8009EEB0.
rp_start,rp_end=0x8009E9B0,0x8009EEB0
lr=next((x for x in rows if x['s']==rp_start and x['e']==rp_end and x['kind']=='data' and x['name']=='runtime_record_pool_8009e9b0'),None)
if not lr: fail('0x8009E9B0 runtime-pool layout identity','missing')
if any(payload[rp_start-LOAD:rp_end-LOAD]): fail('0x8009E9B0 runtime-pool retail zero state','non-zero byte')
rp_proof={
 0x8001A04C:0x3C11800A,0x8001A050:0x2631E9B0,0x8001A06C:0x26310028,
 0x8001A074:0x24120020,0x8001A08C:0x1612FFFA,0x8001A090:0x26310028,
 0x8001A094:0x3C01800A,0x8001A098:0xAC30EEB0,
}
for a,w in rp_proof.items():
 if u32(a)!=w: fail('0x8009E9B0 runtime-pool JP code proof',f'{a:#x}')
if rp_end-rp_start != 32*0x28: fail('0x8009E9B0 runtime-pool shape',hex(rp_end-rp_start))
ok('0x8009E9B0 runtime-pool invariants','32 records x 0x28 bytes; JP loop/base/limit proof')

# 100-entry CdlFILE-compatible pool at 0x8009EF30
cdrows=read_csv(DOC/'cd_file_record_pool.csv')
if len(cdrows)!=1: fail('CD file-record pool row count', str(len(cdrows)))
cr=cdrows[0]; cs=parse_int(cr['start']); ce=parse_int(cr['end'])
if cs!=0x8009EF30 or ce!=0x8009F890 or int(cr['records'])!=100 or int(cr['stride'])!=24 or ce-cs!=100*24:
    fail('CD file-record pool shape', repr(cr))
lr=next((x for x in rows if x['s']==cs and x['e']==ce and x['kind']=='data' and x['name']=='cd_file_record_pool'),None)
if not lr: fail('CD file-record pool layout', 'missing exact data row')
if any(payload[addr_off(cs):addr_off(ce)]): fail('CD file-record pool initialization', 'retail bytes are not all zero')
proof={
 0x8001BD24:0x3C11800A, 0x8001BD28:0x2631EF30, 0x8001BD34:0x00101040,
 0x8001BD38:0x00501021, 0x8001BD3C:0x000280C0, 0x8001BD44:0x0C020EAC,
 0x8001DEC0:0x26420048, 0x8001DEC4:0x3C03800A, 0x8001DEC8:0x2463EF30,
 0x8001DECC:0x00022840, 0x8001DED0:0x00A22821, 0x8001DED4:0x000528C0,
 0x8001D578:0x3C04800A, 0x8001D57C:0x2484F890,
}
for a,want in proof.items():
    got=u32(a)
    if got!=want: fail('CD file-record pool JP code proof', f'{a:#x}: got {got:#010x}, want {want:#010x}')
ok('CD file-record pool invariants', '100 x 24-byte zero records; JP CdSearchFile indexing + independent (slot+72) indexing + next-object base proof')

# 100-entry CdlLOC-compatible TOC table at 0x8009F890.
# Hybrid passes this exact base to the recovered CdGetToc2 path; the routine
# emits 4-byte track-location records. Psy-Q documents a maximum of 100 tracks.
tocrows=read_csv(DOC/'cd_toc_location_table.csv')
if len(tocrows)!=1: fail('CD TOC table row count', str(len(tocrows)))
tr=tocrows[0]; ts=parse_int(tr['start']); te=parse_int(tr['end'])
if ts!=0x8009F890 or te!=0x8009FA20 or int(tr['records'])!=100 or int(tr['stride'])!=4 or te-ts!=400:
    fail('CD TOC table shape',repr(tr))
lr=next((x for x in rows if x['s']==ts and x['e']==te and x['kind']=='data' and x['name']=='cd_toc_location_table'),None)
if not lr: fail('CD TOC table layout','missing exact data row')
if any(payload[addr_off(ts):addr_off(te)]): fail('CD TOC table initialization','retail bytes are not all zero')
tocproof={0x8001D578:0x3C04800A,0x8001D57C:0x2484F890,0x8001D580:0x0C0205FD}
for a,want in tocproof.items():
    if u32(a)!=want: fail('CD TOC table JP caller proof',f'{a:#x}')
ok('CD TOC location-table invariants','100 x 4-byte zero CdlLOC-compatible records; JP CdGetToc2 caller + Psy-Q 100-track maximum')

# High-address code formerly misclassified as an opaque/data-looking region.
# EU and US preserve every normalized instruction in these bodies at one
# consistent relocation delta.  The large tail is CFG-connected to the already
# accepted xbuild_8009DB88 prefix via direct internal branches.
def norm_mips_word(w):
    op=w>>26
    if op==0: return w
    if op in (2,3): return op<<26
    return w & 0xffff0000
hrows=read_csv(DOC/'highaddr_crossbuild_code.csv')
if len(hrows)!=4: fail('high-address cross-build row count',str(len(hrows)))
for hr in hrows:
    js=parse_int(hr['jp_start']); je=parse_int(hr['jp_end']); es=parse_int(hr['eu_start']); uss=parse_int(hr['us_start'])
    # All rows except the shared continuation are exact layout rows. The shared
    # continuation is its own ASM row but semantically continues the xbuild prefix.
    lname=hr['name']
    if lname=='highaddr_shared_continuation': expected='highaddr_shared_entries_8009dbe8'
    else: expected=lname
    lr=next((x for x in rows if x['s']==js and x['e']==je and x['kind']=='asm' and x['name']==expected),None)
    if not lr: fail('high-address code layout',f'{lname}: {js:#x}-{je:#x}')
    for off in range(0,je-js,4):
        jw=u32(payload,js+off)
        ew=int.from_bytes(eu_raw[addr_off(es+off):addr_off(es+off)+4],'little')
        uw=int.from_bytes(us_raw[addr_off(uss+off):addr_off(uss+off)+4],'little')
        if norm_mips_word(jw)!=norm_mips_word(ew) or norm_mips_word(jw)!=norm_mips_word(uw):
            fail('high-address full normalized cross-build identity',f'{lname}+{off:#x}')
# Direct branch chain proves the shared labels are one reachable function body.
hproof={
 0x8009DBB0:0x0501000D, # -> 8009DBE8
 0x8009DBF0:0x14200011, # -> 8009DC38
 0x8009DC78:0x14200014, # -> 8009DCCC
 0x8009DCE8:0x14200050, # -> 8009DE2C
 0x8009E3E4:0x03E00008,
}
for a,want in hproof.items():
    if u32(a)!=want: fail('high-address shared-CFG proof',f'{a:#x}')
ok('high-address cross-build code invariants','2764 newly exposed ASM bytes; full-body normalized identity in EU/US and shared-tail CFG linkage')

# Shared model/format work buffer at 0x8009FC40. model_render loads its
# vertex count as an unsigned byte, backs the destination pointer from FC48 to
# FC40, advances it by 8 per vertex and emits one transformed record each pass.
sbrows=read_csv(DOC/'shared_model_format_work_buffer.csv')
if len(sbrows)!=1: fail('shared model work-buffer row count',str(len(sbrows)))
sbr=sbrows[0]; sbs=parse_int(sbr['start']); sbe=parse_int(sbr['end'])
if sbs!=0x8009FC40 or sbe!=0x800A0438 or int(sbr['records'])!=255 or int(sbr['stride'])!=8 or sbe-sbs!=255*8:
    fail('shared model work-buffer shape',repr(sbr))
lr=next((x for x in rows if x['s']==sbs and x['e']==sbe and x['kind']=='data' and x['name']=='shared_model_format_work_buffer'),None)
if not lr: fail('shared model work-buffer layout','missing exact data row')
if any(payload[addr_off(sbs):addr_off(sbe)]): fail('shared model work-buffer initialization','retail bytes are not all zero')
sbproof={
 0x8002A3DC:0x3C04800A,0x8002A3E0:0x2484FC48,
 0x8002A45C:0x90C20001,0x8002A460:0x2483FFF8,
 0x8002A484:0x24630008,0x8002A4A8:0x2442FFFF,0x8002A4AC:0x1440FFEF,
}
for a,want in sbproof.items():
    if u32(a)!=want: fail('shared model work-buffer JP code proof',f'{a:#x}: got {u32(a):#010x}, want {want:#010x}')
ok('shared model/format work-buffer invariants','255 x 8-byte zero records; u8 POD vertex count + FC48-8 base +8 loop stride prove full extent')

# 360-entry EVT runtime-node pool at 0x800A48E8
erows=read_csv(DOC/'evt_runtime_node_pool.csv')
if len(erows)!=1: fail('EVT runtime-node pool row count', str(len(erows)))
er=erows[0]; es=parse_int(er['start']); ee=parse_int(er['end'])
if es!=0x800A48E8 or ee!=0x800A5428 or int(er['records'])!=360 or int(er['stride'])!=8 or ee-es!=360*8:
    fail('EVT runtime-node pool shape', repr(er))
lr=next((x for x in rows if x['s']==es and x['e']==ee and x['kind']=='data' and x['name']=='evt_runtime_node_pool'),None)
if not lr: fail('EVT runtime-node pool layout', 'missing exact data row')
if any(payload[addr_off(es):addr_off(ee)]): fail('EVT runtime-node pool initialization', 'retail bytes are not all zero')
proof={0x8003A704:0x28A20168,0x8003A738:0x3C03800A,0x8003A73C:0x246348E8,0x8003A744:0x000510C0}
for a,want in proof.items():
    got=u32(a)
    if got!=want: fail('EVT runtime-node pool JP code proof',f'{a:#x}: got {got:#010x}, want {want:#010x}')
ok('EVT runtime-node pool invariants', '360 x 8-byte zero nodes; JP index<360 + index<<3 + exact base/end proof')

# 24 x 0x40 compact weapon sequence/state records
wrows=read_csv(DOC/'weapon_sequence_records.csv')
if len(wrows)!=1: fail('weapon sequence-record row count', str(len(wrows)))
wr=wrows[0]; ws=parse_int(wr['start']); we=parse_int(wr['end'])
if ws!=0x80089C94 or we!=0x8008A294 or int(wr['records'])!=24 or int(wr['stride'])!=64 or we-ws!=24*64:
    fail('weapon sequence-record shape', repr(wr))
lr=next((x for x in rows if x['s']==ws and x['e']==we and x['kind']=='data' and x['name']=='weapon_sequence_records'),None)
if not lr: fail('weapon sequence-record layout', 'missing exact data row')
# JP runtime indexes the table with weapon_index << 6 from base 0x80089C94.
proof={0x80024380:0x3C028009,0x80024384:0x24429C94,0x800243A0:0x00072180}
for a,want in proof.items():
    got=u32(a)
    if got!=want: fail('weapon sequence-record JP code proof', f'{a:#x}: got {got:#010x}, want {want:#010x}')
seq=payload[addr_off(ws):addr_off(we)]
for tag,raw,addr in [('EU',eu_raw,parse_int(wr['eu_address'])),('US',us_raw,parse_int(wr['us_address']))]:
    off=addr-LOAD
    if raw[off:off+len(seq)]!=seq: fail('weapon sequence-record cross-build identity', tag)
ok('weapon sequence-record invariants', '24 x 0x40 rows; JP <<6 indexing; complete block byte-identical in EU and US')

# JP-bounded runtime pools: GTE save stack, 1 KiB I/O buffer, 80x12 audio records
bp=read_csv(DOC/'runtime_bounded_pools_batch2.csv')
if len(bp)!=3: fail('bounded runtime-pool batch row count', str(len(bp)))
for r in bp:
    s0=parse_int(r['start']); e0=parse_int(r['end']); rec=int(r['records']); stride=int(r['stride'])
    if e0-s0!=rec*stride: fail('bounded runtime-pool shape', r['name'])
    lr=next((x for x in rows if x['s']==s0 and x['e']==e0 and x['kind']=='data' and x['name']==r['name']),None)
    if not lr: fail('bounded runtime-pool layout', r['name'])
    if any(payload[addr_off(s0):addr_off(e0)]): fail('bounded runtime-pool initialization', r['name'])
proof={
 # GTE stack: offset<640, base 0x80097E20, +32 push / -32 pop.
 0x8006E458:0x29C10280,0x8006E488:0x3C0F8009,0x8006E490:0x25EF7E20,0x8006E4D8:0x21CE0020,0x8006E524:0x21CEFFE0,
 # I/O buffer: <=1024 chunk, exact base, then source/remaining advance by 1024.
 0x8007CE00:0x2E220401,0x8007CE10:0x24100400,0x8007CE30:0x3C05800A,0x8007CE34:0x24A5C358,0x8007CE48:0x2631FC00,0x8007CE50:0x26520400,
 # Audio pool: base, index*12, limit 80, sentinel at +2.
 0x80067CBC:0x3C05800D,0x80067CC0:0x24A5776C,0x80067CD0:0x00021840,0x80067CD4:0x00621821,0x80067CD8:0x00031880,0x80067CF0:0x28420050,0x80067CF8:0xA4640002,
}
for a,want in proof.items():
    got=u32(a)
    if got!=want: fail('bounded runtime-pool JP code proof',f'{a:#x}: got {got:#010x}, want {want:#010x}')
ok('JP-bounded runtime-pool batch invariants', '20x32 GTE stack + 1024-byte transfer buffer + 80x12 audio records; all retail-zero and code-bounded')

# 128 x 8-byte room-render sorting/work pool
rr=read_csv(DOC/'room_render_sort_pool.csv')
if len(rr)!=1: fail('room render-sort pool row count', str(len(rr)))
r=rr[0]; rs=parse_int(r['start']); re=parse_int(r['end'])
if rs!=0x800A05C0 or re!=0x800A09C0 or int(r['records'])!=128 or int(r['stride'])!=8 or re-rs!=128*8:
    fail('room render-sort pool shape',repr(r))
lr=next((x for x in rows if x['s']==rs and x['e']==re and x['kind']=='data' and x['name']=='room_render_sort_pool'),None)
if not lr: fail('room render-sort pool layout','missing exact data row')
if any(payload[addr_off(rs):addr_off(re)]): fail('room render-sort pool initialization','retail bytes are not all zero')
proof={0x800304A0:0x24080080,0x800304A4:0x3C04800A,0x800304A8:0x248405C0,0x800304E4:0xAC830000,0x800304F0:0xAC820004,0x800304F8:0x24840008,0x80030518:0x3C0B800A,0x8003051C:0x256B05C8}
for a,want in proof.items():
    got=u32(a)
    if got!=want: fail('room render-sort pool JP code proof',f'{a:#x}: got {got:#010x}, want {want:#010x}')
ok('room render-sort pool invariants','128 x 8-byte zero entries; JP collection cap +8 writes and second-entry sort-base proof')


# First glyph/text bitmap work buffer.  The pointer constructor seeds 0x800A5600
# and advances in 0x800-byte units; the renderer explicitly clears its final
# 0x80 bytes at +0x780..+0x7ff.
gb_s,gb_e=0x800A5600,0x800A5E00
lr=next((x for x in rows if x['s']==gb_s and x['e']==gb_e and x['kind']=='data' and x['name']=='text_glyph_bitmap_work_buffer'),None)
if not lr: fail('glyph work-buffer layout identity','missing')
if any(payload[gb_s-LOAD:gb_e-LOAD]): fail('glyph work-buffer retail zero state','non-zero byte')
gb_proof={
 0x80045080:0x3C04800A,0x80045084:0x24845600,
 0x800450A8:0x24820800,0x800450C0:0x24840800,
 0x800450C4:0x24820800,0x800450E0:0x24841000,
 0x80045294:0x8C225528,0x8004529C:0x24500780,
 0x80045298:0x2408007F,0x800452A8:0x2508FFFE,
 0x800452B0:0x26100002,
}
for a,w in gb_proof.items():
 if u32(a)!=w: fail('glyph work-buffer JP code proof',f'{a:#x}')
if gb_e-gb_s!=0x800: fail('glyph work-buffer size',hex(gb_e-gb_s))
ok('glyph/text bitmap work-buffer invariants','0x800-byte first buffer; pointer stride +0x800 and explicit +0x780 tail clear')

# 64 x 8-byte level runtime link records. JP code computes index<<3,
# bases at 0x800A5E88, writes u16/u16/u32 fields, and hard-stops at 0x40.
lr_s,lr_e=0x800A5E88,0x800A6088
lr=next((x for x in rows if x['s']==lr_s and x['e']==lr_e and x['kind']=='data' and x['name']=='level_runtime_link_records'),None)
if not lr: fail('level runtime-link layout identity','missing exact 64x8 data row')
if lr_e-lr_s != 64*8: fail('level runtime-link table shape',hex(lr_e-lr_s))
if any(payload[addr_off(lr_s):addr_off(lr_e)]): fail('level runtime-link retail zero state','non-zero byte')
lr_proof={
 0x80062C00:0x001710C0, # index << 3
 0x80062C08:0x3C03800A,0x80062C0C:0x24635E88,
 0x80062C10:0x00431021,
 0x80062C14:0xAC460004,0x80062C18:0xA45E0000,0x80062C1C:0xA4520002,
 0x80062C20:0x24020040,0x80062C24:0x12E2000A,
 0x80062D3C:0x24A50008,
}
for a,w in lr_proof.items():
 if u32(a)!=w: fail('level runtime-link JP code proof',f'{a:#x}')
ok('level runtime-link record invariants','64 x 8-byte zero records; base/stride/field writes/0x40 cap proven by JP code')

# Positional-SFX definitions/local sequence + fixed reciprocal lookup.
sfx=read_csv(DOC/'sfx_and_reciprocal_tables.csv')
if len(sfx)!=3: fail('SFX/reciprocal table count',str(len(sfx)))
expected_sfx={
 'sfx_local_sequence_fragment':(0x8008EF8C,0x8008EFCC,8,8),
 'sfx_definition_records':(0x8008EFCC,0x8008F11C,42,8),
 'game_reciprocal_q15_table':(0x8008F11C,0x8008F91C,1024,2),
}
for r in sfx:
 name=r['name']; ss=parse_int(r['start']); ee=parse_int(r['end'])
 if name not in expected_sfx: fail('SFX/reciprocal table name',name)
 es,ev,en,esz=expected_sfx[name]
 if (ss,ee,int(r['entries']),int(r['entry_size']))!=(es,ev,en,esz): fail('SFX/reciprocal table shape',name)
 lr=next((x for x in rows if x['s']==ss and x['e']==ee and x['kind']=='data' and x['name']==name),None)
 if not lr: fail('SFX/reciprocal layout identity',name)
# JP code proves 8-byte SFX-definition indexing and a 0..31 clamp for the public helper.
sfx_code_proof={
 0x8006973C:0x000420C0,0x80069740:0x3C028009,0x80069744:0x2442EFCC,
 0x80069758:0x94880004,0x8006975C:0x94860006,0x80069760:0x8C840000,
 0x8006989C:0x28820020,0x800698A8:0x2404001F,0x800698AC:0x000418C0,
 0x800698B0:0x3C028009,0x800698B4:0x2442EFCC,
}
for a,w in sfx_code_proof.items():
 if u32(a)!=w: fail('SFX definition JP code proof',f'{a:#x}')
# All 42 records have stable u16 fields across JP/EU/US; pointer relocation has one
# uniform delta for the 41 main-sequence targets and a separate table-local delta for record 15.
for label,raw,base,main_delta,local_delta in [
 ('EU',eu_raw,0x800961F4,0x7510,0x7228),('US',us_raw,0x800961E4,0x7500,0x7218)]:
 for i in range(42):
  jp_ptr,j1,j2=struct.unpack_from('<IHH',payload,0x8008EFCC-LOAD+i*8)
  xp,x1,x2=struct.unpack_from('<IHH',raw,base-LOAD+i*8)
  if (j1,j2)!=(x1,x2): fail('SFX definition cross-build fields',f'{label} rec {i}')
  want=jp_ptr+(local_delta if i==15 else main_delta)
  if xp!=want: fail('SFX definition cross-build pointer relocation',f'{label} rec {i}: {xp:#x}!={want:#x}')
# Definition 15 points back to the local 64-byte sequence fragment, which is exact in EU/US.
if u32(payload,0x8008F044)!=0x8008EF8C: fail('SFX local-sequence pointer','definition 15')
local=payload[0x8008EF8C-LOAD:0x8008EFCC-LOAD]
if local!=eu_raw[0x800961B4-LOAD:0x800961F4-LOAD] or local!=us_raw[0x800961A4-LOAD:0x800961E4-LOAD]:
 fail('SFX local sequence cross-build identity','mismatch')
# Reciprocal table is mathematically exact for all 1022 non-special entries.
rec=struct.unpack_from('<1024H',payload,0x8008F11C-LOAD)
if rec[0]!=0x7FFE or rec[1]!=0x7FFE: fail('reciprocal saturation entries',repr(rec[:2]))
for i in range(2,1024):
 exp=round(32768/i)
 if rec[i]!=exp: fail('reciprocal formula',f'{i}: {rec[i]}!={exp}')
rb=payload[0x8008F11C-LOAD:0x8008F91C-LOAD]
if rb!=eu_raw[0x80096344-LOAD:0x80096B44-LOAD] or rb!=us_raw[0x80096334-LOAD:0x80096B34-LOAD]:
 fail('reciprocal cross-build identity','mismatch')
ok('SFX-definition/reciprocal invariants','42x8 SFX definitions + local sequence + 1024-entry exact reciprocal table')

# Seven AI tuning arrays: 7 stats x 12 archetypes x u16.
ai_s,ai_e=0x8008B114,0x8008B1BC
lr=next((x for x in rows if x['s']==ai_s and x['e']==ai_e and x['kind']=='data' and x['name']=='ai_tuning_arrays'),None)
if not lr: fail('AI tuning layout identity','missing exact 7x12 u16 data row')
if ai_e-ai_s != 7*12*2: fail('AI tuning table shape',hex(ai_e-ai_s))
ai_csv=read_csv(ROOT/'docs/re_pass14/ai_tuning_tables_jp_eu.csv')
if len(ai_csv)!=84: fail('AI tuning evidence row count',str(len(ai_csv)))
for r in ai_csv:
 si=int(r['stat_index']); ci=int(r['class_index']); a=parse_int(r['jp_address'])
 want=ai_s + si*24 + ci*2
 if a!=want: fail('AI tuning evidence address',f'{r["stat"]}/{r["class"]}: {a:#x}!={want:#x}')
 if u16(payload,a)!=int(r['jp_5_877']): fail('AI tuning JP value',f'{r["stat"]}/{r["class"]}')
# Debug/tuning code materializes all seven bases in exact 0x18-byte steps.
for i,a in enumerate([0x8004AD10,0x8004AD28,0x8004AD40,0x8004AD58,0x8004AD70,0x8004AD88,0x8004ADA0]):
 if u32(payload,a-4)!=0x3C038009: fail('AI tuning JP base LUI',f'{a-4:#x}')
 want=0x24630000 | ((ai_s+i*0x18)&0xffff)
 if u32(a)!=want: fail('AI tuning JP base addiu',f'{a:#x}')
ok('AI tuning-array invariants','7 stats x 12 archetypes x u16; JP debug-code bases + Pass14 JP values')

# ECD action-setup profile records + adjacent stable auxiliary u16 table.
prof_s,prof_e=0x8008B504,0x8008B604
aux_s,aux_e=0x8008B604,0x8008B6D4
for name,s,e in [
 ('ecd_action_setup_profiles',prof_s,prof_e),
 ('ecd_aux_u16_table_13x8',aux_s,aux_e),
]:
 lr=next((x for x in rows if x['s']==s and x['e']==e and x['kind']=='data' and x['name']==name),None)
 if not lr: fail('ECD action-profile table layout identity',name)
if prof_e-prof_s != 16*16: fail('ECD action-profile table shape',hex(prof_e-prof_s))
if aux_e-aux_s != 13*8*2: fail('ECD auxiliary u16 table shape',hex(aux_e-aux_s))
# The action field is an explicit 0..15 sequence. The setup helper receives a1=record,
# loads byte +0, stores it to ECD +0x60, then interprets flag byte +1 and optional
# timer/speed/script/callback fields at +2/+4/+6/+8/+0xC.
for i in range(16):
 a=prof_s+i*16
 if payload[addr_off(a)] != i: fail('ECD action-profile action IDs',f'row {i}')
profile_helper_proof={
 0x8003A17C:0x92220000, # lbu v0,0(s1)
 0x8003A188:0xA2020060, # sb  v0,0x60(s0)
 0x8003A18C:0x92220001, # flags
 0x8003A1C0:0x96220004, # profile +4
 0x8003A214:0x96220006, # profile +6
 0x8003A234:0x8E220008, # profile +8 pointer
 0x8003A284:0x8E22000C, # profile +0xC callback
 0x8003A288:0x86250002, # profile +2 callback arg
}
for a,w in profile_helper_proof.items():
 if u32(a)!=w: fail('ECD action-profile JP helper proof',f'{a:#x}')
# Later retail builds carry the same 16 records at a relocated data address. Their first
# eight bytes are identical and both pointer fields relocate to the corresponding script/
# callback addresses with uniform per-build deltas.
for label,raw,start,script_delta,callback_delta in [
 ('EU',eu_raw,0x80091DCC,0x6864,0x5EA0),
 ('US',us_raw,0x80091DBC,0x6854,0x5E8C),
]:
 for i in range(16):
  ja=prof_s+i*16; xa=start+i*16
  jr=payload[addr_off(ja):addr_off(ja)+16]
  xr=raw[addr_off(xa):addr_off(xa)+16]
  if jr[:8]!=xr[:8]: fail('ECD action-profile cross-build scalar fields',f'{label} row {i}')
  jp_script,jp_cb=struct.unpack_from('<II',jr,8)
  x_script,x_cb=struct.unpack_from('<II',xr,8)
  if x_script != jp_script+script_delta: fail('ECD action-profile script relocation',f'{label} row {i}')
  want_cb=0 if jp_cb==0 else jp_cb+callback_delta
  if x_cb != want_cb: fail('ECD action-profile callback relocation',f'{label} row {i}')
# The following 13x8 halfword table is byte-identical in both later retail builds at the
# immediately corresponding relocated position. Its semantic consumer is intentionally
# left unresolved; this check establishes only ownership, shape, and historical identity.
aux_blob=payload[addr_off(aux_s):addr_off(aux_e)]
if aux_blob != eu_raw[addr_off(0x80091ECC):addr_off(0x80091F9C)]:
 fail('ECD auxiliary table EU identity','mismatch')
if aux_blob != us_raw[addr_off(0x80091EBC):addr_off(0x80091F8C)]:
 fail('ECD auxiliary table US identity','mismatch')
ok('ECD action-profile/aux-table invariants','16x16 action-setup profiles + 13x8 u16 stable auxiliary table; JP helper + EU/US corroboration')

# Conservative cross-build stable-data batch. Each promoted range must be a
# complete former preserved interval, nonzero, >=72 bytes, and occur exactly
# once byte-for-byte in both EU and US retail payloads.
xb=read_csv(DOC/'crossbuild_stable_data.csv')
if len(xb)!=22: fail('cross-build stable-data region count',str(len(xb)))
xb_total=0
for r in xb:
 name=r['name']; s=parse_int(r['jp_start']); e=parse_int(r['jp_end']); n=int(r['bytes'])
 if e-s!=n or n<72: fail('cross-build stable-data shape',name)
 lr=next((x for x in rows if x['s']==s and x['e']==e and x['kind']=='data' and x['name']==name),None)
 if not lr: fail('cross-build stable-data layout identity',name)
 blob=payload[addr_off(s):addr_off(e)]
 if not any(blob): fail('cross-build stable-data nonzero requirement',name)
 def only(hay,needle):
  a=hay.find(needle)
  if a<0:return None
  if hay.find(needle,a+1)>=0:return None
  return a
 eo=only(eu_raw,blob); uo=only(us_raw,blob)
 if eo is None or uo is None: fail('cross-build stable-data unique identity',name)
 if LOAD+eo!=parse_int(r['eu_start']) or LOAD+uo!=parse_int(r['us_start']):
  fail('cross-build stable-data recorded relocation',name)
 xb_total+=n
if xb_total!=6702: fail('cross-build stable-data byte total',str(xb_total))
ok('cross-build stable-data invariants',f'{len(xb)} nonzero complete regions / {xb_total} bytes; unique exact identity in EU and US')

# Smaller complete cross-build-stable regions. These use the same exact-identity
# standard as the >=72-byte batch but are kept separate so the stricter large-region
# evidence threshold is not silently weakened.
xs=read_csv(DOC/'crossbuild_stable_small_data.csv')
if len(xs)!=24: fail('cross-build small stable-data region count',str(len(xs)))
xs_total=0
for r in xs:
 name=r['name'];s=parse_int(r['jp_start']);e=parse_int(r['jp_end']);n=int(r['bytes'])
 if e-s!=n or not (16<=n<72): fail('cross-build small stable-data shape',name)
 lr=next((x for x in rows if x['s']==s and x['e']==e and x['kind']=='data' and x['name']==name),None)
 if not lr: fail('cross-build small stable-data layout identity',name)
 blob=payload[addr_off(s):addr_off(e)]
 if not any(blob): fail('cross-build small stable-data nonzero requirement',name)
 def only_small(hay,needle):
  a=hay.find(needle)
  if a<0:return None
  return a if hay.find(needle,a+1)<0 else None
 eo=only_small(eu_raw,blob);uo=only_small(us_raw,blob)
 if eo is None or uo is None: fail('cross-build small stable-data unique identity',name)
 if LOAD+eo!=parse_int(r['eu_start']) or LOAD+uo!=parse_int(r['us_start']): fail('cross-build small stable-data relocation',name)
 xs_total+=n
if xs_total!=734: fail('cross-build small stable-data byte total',str(xs_total))
ok('cross-build small stable-data invariants',f'{len(xs)} complete nonzero regions / {xs_total} bytes; unique exact identity in EU and US')


# Resource/string-pointer tail plus 9x8 runtime record follow-up.
rf=read_csv(DOC/'resource_and_runtime_followup.csv')
if len(rf)!=4: fail('resource/runtime follow-up row count',str(len(rf)))
rfmap={r['name']:r for r in rf}
# Exact cross-build identity for prefix and trailing constants.
for nm in ('xbuild_resource_prefix_8008cb66','xbuild_resource_constants_8008cca4'):
 r=rfmap[nm]; ss=parse_int(r['start']); ee=parse_int(r['end']); blob=payload[addr_off(ss):addr_off(ee)]
 lr=next((x for x in rows if x['s']==ss and x['e']==ee and x['kind']=='data' and x['name']==nm),None)
 if not lr: fail('resource follow-up layout identity',nm)
 def uniq_at(hay,needle):
  a=hay.find(needle)
  if a<0 or hay.find(needle,a+1)>=0:return None
  return a
 if uniq_at(eu_raw,blob) is None or uniq_at(us_raw,blob) is None: fail('resource follow-up EU/US unique identity',nm)
# 72-entry pointer table: later builds preserve null topology and relocate every non-null pointer by one uniform delta.
pr=rfmap['resource_string_ptrs_72']; ps=parse_int(pr['start']); pe=parse_int(pr['end'])
if pe-ps!=288: fail('resource string pointer table byte size',str(pe-ps))
import struct as _struct
jpv=_struct.unpack_from('<72I',payload,addr_off(ps))
# Locate later table from the uniquely relocated prefix immediately before it.
pfx=payload[addr_off(0x8008CB66):addr_off(0x8008CB84)]
ep=eu_raw.find(pfx); up=us_raw.find(pfx)
if ep<0 or up<0: fail('resource pointer table relocated prefix lookup','missing')
ev=_struct.unpack_from('<72I',eu_raw,ep+len(pfx)); uv=_struct.unpack_from('<72I',us_raw,up+len(pfx))
if sum(v==0 for v in jpv)!=4 or [v==0 for v in jpv]!=[v==0 for v in ev] or [v==0 for v in jpv]!=[v==0 for v in uv]:
 fail('resource pointer table null topology','expected 4 matching nulls')
ed={b-a for a,b in zip(jpv,ev) if a}; ud={b-a for a,b in zip(jpv,uv) if a}
if len(ed)!=1 or len(ud)!=1: fail('resource pointer table uniform relocation',f'EU={ed} US={ud}')
lr=next((x for x in rows if x['s']==ps and x['e']==pe and x['kind']=='data' and x['name']=='resource_string_ptrs_72'),None)
if not lr: fail('resource pointer table layout identity','missing')
ok('resource pointer/mapping tail invariants','30-byte + 72-pointer + 108-byte block; EU/US exact/relocated consistency')
# Nine 8-byte runtime records at 0x800A5E40. Producer and consumer use index<<3; producer hard-limits to 9.
rr=rfmap['runtime_records_9x8_800a5e40']; rs=parse_int(rr['start']); re=parse_int(rr['end'])
if (rs,re)!=(0x800A5E40,0x800A5E88) or re-rs!=72: fail('9x8 runtime record shape',f'{rs:08x}-{re:08x}')
if any(payload[addr_off(rs):addr_off(re)]): fail('9x8 runtime record retail zero init','nonzero bytes')
def u32(a): return _struct.unpack_from('<I',payload,addr_off(a))[0]
# producer: base 0x800A5E40, s1<<3, sltiu v0,s1,9
if u32(0x80058F90)!=0x3c02800a or u32(0x80058F94)!=0x24425e40 or u32(0x80058F98)!=0x001120c0 or u32(0x80059018)!=0x2e220009:
 fail('9x8 runtime producer bound/stride','instruction mismatch')
# consumer: a0<<3 then base 0x800A5E40
if u32(0x800590B0)!=0x000410c0 or u32(0x800590B4)!=0x3c03800a or u32(0x800590B8)!=0x24635e40:
 fail('9x8 runtime consumer stride/base','instruction mismatch')
ok('9x8 runtime record invariants','base/8-byte stride/9-record hard limit proven by JP producer+consumer')

# Fixed Japanese UI/message slots: code loads 0x8008BBBC and computes index * 34.
mr=read_csv(DOC/'jp_ui_message_slots.csv')
if len(mr)!=1: fail('JP UI message slot manifest row count',str(len(mr)))
m=mr[0]; ms=parse_int(m['start']); me=parse_int(m['end'])
if (ms,me)!=(0x8008BBBC,0x8008BFDA) or me-ms!=31*34:
 fail('JP UI message slot shape',f'{ms:#x}-{me:#x} bytes={me-ms}')
lr=next((x for x in rows if x['s']==ms and x['e']==me and x['kind']=='data' and x['name']=='jp_ui_message_slots_31x34'),None)
if not lr: fail('JP UI message slot layout identity','missing')
# 0x800522E0/84 load base; E8,F0 calculate index*34 as ((i<<4)+i)<<1.
if u32(0x800522E0)!=0x3c028009 or u32(0x800522E4)!=0x2442bbbc:
 fail('JP UI message slot base materialization','instruction mismatch')
if u32(0x800522E8)!=0x00102100 or u32(0x800522EC)!=0x00902021 or u32(0x800522F0)!=0x00042040:
 fail('JP UI message slot 34-byte stride','instruction mismatch')
# Every fixed slot is exactly 34 bytes and the split leaves the known 3-byte prefix / 2-byte tail preserved.
if containing(0x8008BBB9)['kind'] not in {'bin','zero','pad'} or containing(0x8008BFDA)['kind'] not in {'bin','zero','pad'}:
 fail('JP UI message slot boundary preservation','prefix/tail not retained as non-semantic zero/padding')
ok('JP UI fixed-message-slot invariants','31 x 34-byte slots; JP base+stride instructions proven; boundary zero/padding retained separately')

# Bounded runtime/text/format structures recovered after the 98.88% checkpoint.
r2=read_csv(DOC/'runtime_structures_followup2.csv')
if len(r2)!=9: fail('runtime follow-up 2 row count',str(len(r2)))
r2m={r['name']:r for r in r2}
for r in r2:
 ss=parse_int(r['start']); ee=parse_int(r['end']); nn=int(r['bytes'])
 if ee-ss!=nn: fail('runtime follow-up 2 manifest shape',r['name'])
 lr=next((x for x in rows if x['s']==ss and x['e']==ee and x['kind']=='data' and x['name']==r['name']),None)
 if not lr: fail('runtime follow-up 2 layout identity',r['name'])
# LibGPU reset buffer: _reset materializes 0x800D7BD4, passes length 0x100, and local memset is byte-wise.
if u32(0x800723E4)!=0x3c04800d or u32(0x800723E8)!=0x24847bd4 or u32(0x80072404)!=0x24060100:
 fail('LibGPU reset clear buffer base/length','instruction mismatch')
if u32(0x80072888)!=0xa0850000 or u32(0x80072894)!=0x24840001:
 fail('LibGPU local memset byte stride','instruction mismatch')
if any(payload[addr_off(0x800D7BD4):addr_off(0x800D7CD4)]): fail('LibGPU reset clear buffer retail zero init','nonzero')
# 24 x 16 runtime slot records: base+slot<<4 and all slot-selection loops cap at 24.
if u32(0x80075358)!=0x00101900 or u32(0x8007535C)!=0x3c02800d or u32(0x80075360)!=0x24427eb4:
 fail('24x16 runtime slot base/stride','instruction mismatch')
for a in (0x800758BC,0x80075B6C,0x80075C74):
 if (u32(a)&0xffff)!=0x18: fail('24x16 runtime slot hard bound',f'{a:#x}={u32(a):08x}')
if any(payload[addr_off(0x800D7EB4):addr_off(0x800D8034)]): fail('24x16 runtime slot retail zero init','nonzero')
# Script command 18 spawn-offset records: table index is i*8 and requested count is clamped to <=15.
if u32(0x80018770)!=0x001418c0 or u32(0x80018774)!=0x3c028008 or u32(0x80018778)!=0x24425890:
 fail('script spawn 15x8 base/stride','instruction mismatch')
if u32(0x8001874C)!=0x2bc20010 or u32(0x80018758)!=0x241e000f:
 fail('script spawn count clamp','instruction mismatch')
# Text/glyph arrays: common initializer receives literal 0x12 from multiple callers and writes pointer entries at +4.
if u32(0x8005267C)!=0x24050012 or u32(0x8005347C)!=0x24050012 or u32(0x8005368C)!=0x24050012:
 fail('text/glyph 18-entry initializer count','caller literal mismatch')
if u32(0x80045098)!=0x3c03800a or u32(0x8004509C)!=0x24635528 or u32(0x800450B0)!=0x24630004:
 fail('text/glyph pointer array base/stride','instruction mismatch')
if u32(0x8004542C)!=0x3c02800a or u32(0x80045430)!=0x24425570:
 fail('text/glyph count array base','instruction mismatch')
if u32(0x800450F4)!=0x3c03800a or u32(0x800450F8)!=0x246355b8:
 fail('text/glyph position array base','instruction mismatch')
if any(payload[addr_off(0x800A5528):addr_off(0x800A5600)]): fail('text/glyph arrays retail zero init','nonzero')
# Formatting buffers: recovered loops prove exact character maxima and NUL positions.
if u32(0x80027DD0)!=0x3c02800a or u32(0x80027DD4)!=0x2442fbf0 or u32(0x80027DDC)!=0x24050009 or u32(0x80027E90)!=0xa0400000:
 fail('decimal format scratch bound/base','instruction mismatch')
if u32(0x80027EAC)!=0x24e7fc03 or u32(0x80027ED4)!=0x28c20008 or u32(0x80027EE4)!=0x2442fbfc or u32(0x80027EEC)!=0xa0400008:
 fail('hex8 format scratch bound/base','instruction mismatch')
if u32(0x80027F04)!=0x24e7fc12 or u32(0x80027F34)!=0x28a2000b or u32(0x80027F44)!=0x2442fc08 or u32(0x80027F4C)!=0xa040000b:
 fail('u32 decimal format scratch bound/base','instruction mismatch')
for aa,bb in ((0x8009FBF0,0x8009FBFB),(0x8009FBFC,0x8009FC05),(0x8009FC08,0x8009FC14)):
 if any(payload[addr_off(aa):addr_off(bb)]): fail('format scratch retail zero init',f'{aa:#x}-{bb:#x}')
ok('bounded runtime/text/format invariants','9 objects / 1008 bytes total coverage, 1000 newly reconstructed; JP base/stride/count proofs all exact')

# Two previously unreferenced but structurally complete VM scripts retained at distinct addresses.
up=read_csv(DOC/'entity_scripts_unreferenced_pair.csv')
if len(up)!=2: fail('unreferenced entity-script pair count',str(len(up)))
prev=None
for r in up:
 ss=parse_int(r['start']); ee=parse_int(r['end'])
 if ee-ss!=int(r['bytes']) or int(r['entries'])*4!=ee-ss or int(r['terminator'])!=-3:
  fail('unreferenced entity-script pair manifest shape',str(r))
 lr=next((x for x in rows if x['s']==ss and x['e']==ee and x['kind']=='data' and x['name']==f'entity_script_unreferenced_{ss:08x}'),None)
 if not lr: fail('unreferenced entity-script layout identity',f'{ss:#x}')
 parsed=parse_script(payload,ss)
 if not parsed or parsed[0]!=ee or parsed[1]!=int(r['entries']) or parsed[2]!=-3:
  fail('unreferenced entity-script VM grammar',f'{ss:#x}: {parsed}')
 if prev is not None and prev!=ss: fail('unreferenced entity-script contiguity',f'{prev:#x}!={ss:#x}')
 prev=ee
if parse_int(up[0]['start'])!=0x80085A4C or prev!=0x80085B34:
 fail('unreferenced entity-script region bounds',f'{parse_int(up[0]["start"]):#x}..{prev:#x}')
ok('unreferenced entity-script pair invariants','2 distinct 116-byte scripts / 58 VM entries total; both terminate at -3 and retain separate addresses')

# JP font/character mapping sub-tables recovered from bounded indexing logic.
fm=read_csv(DOC/'font_mapping_tables.csv')
if len(fm)!=3: fail('font mapping table row count',str(len(fm)))
for r in fm:
 ss=parse_int(r['start']); ee=parse_int(r['end'])
 if ee-ss!=int(r['bytes']): fail('font mapping manifest shape',r['name'])
 lr=next((x for x in rows if x['s']==ss and x['e']==ee and x['kind']=='data' and x['name']==r['name']),None)
 if not lr: fail('font mapping layout identity',r['name'])
# Encoding-base table: only group 0/1/2 reaches the group-indexed path, index<<2, two u16 loads.
if u32(0x800446E4)!=0x00003021 or u32(0x80044714)!=0x24060001 or u32(0x80044744)!=0x24060002:
 fail('font encoding group selector set','instruction mismatch')
if u32(0x800447A0)!=0x00031880 or u32(0x800447A4)!=0x3c028009 or u32(0x800447A8)!=0x2442ac4c or u32(0x800447B4)!=0x94620000 or u32(0x800447B8)!=0x94630002:
 fail('font encoding base table indexing','instruction mismatch')
# Special-character table uses a halfword index; normalized character classes cover indices 0..32.
if u32(0x80044784)!=0x00021040 or u32(0x80044788)!=0x3c018009 or u32(0x80044790)!=0x9422ac58:
 fail('font special-character map indexing','instruction mismatch')
# Metric lookup checks unsigned index < 94 and then byte-loads base + index.
if u32(0x80046070)!=0x3c0a8009 or u32(0x80046074)!=0x254aacdb or u32(0x80046094)!=0x2c42005e or u32(0x800460A0)!=0x90420000:
 fail('font 94-byte metric lookup bound/base','instruction mismatch')
# Cross-build corroboration: each exact block occurs in both later retail executables (may have duplicate copies).
for r in fm:
 ss=parse_int(r['start']);ee=parse_int(r['end']);blob=payload[addr_off(ss):addr_off(ee)]
 if eu_raw.find(blob)<0 or us_raw.find(blob)<0: fail('font mapping EU/US corroboration',r['name'])
ok('font mapping table invariants','3 bounded tables / 172 bytes; JP index proofs plus EU/US byte corroboration')

# Level-resource table: 11 x 24-byte records (5 path pointers + constant 2).
# Automation had split this logical table across two pointer-only sections and one preserved middle span.
lrt=read_csv(DOC/'level_resource_table.csv')
if len(lrt)!=1: fail('level resource table manifest row count',str(len(lrt)))
lr=lrt[0]; ls=parse_int(lr['start']); le=parse_int(lr['end'])
if (ls,le)!=(0x8008A2BC,0x8008A3C4) or le-ls!=11*24 or int(lr['records'])!=11 or int(lr['stride'])!=24:
 fail('level resource table shape',f'{ls:#x}-{le:#x}')
mid=next((x for x in rows if x['s']==0x8008A2D0 and x['e']==0x8008A3AC and x['kind']=='data' and x['name']=='level_resource_table_middle_8008a2d0'),None)
if not mid: fail('level resource middle layout identity','missing')
# JP loader computes index*24 from base 0x8008A2BC.
if u32(0x80028E30)!=0x3c038009 or u32(0x80028E34)!=0x2463a2bc or u32(0x80028E38)!=0x00101040 or u32(0x80028E3C)!=0x00501021 or u32(0x80028E40)!=0x000210c0:
 fail('level resource table JP base/stride','instruction mismatch')
# Main selection path keeps normal level index below 9; the table also retains two distinct level-09 resource variants.
if u32(0x80043930)!=0x8442e824 or u32(0x80043938)!=0x28420009:
 fail('level resource normal level bound','instruction mismatch')

def _build_level_resource_blob(raw):
    out=bytearray()
    for i in range(11):
        lev=i if i<=9 else 9
        bgm=i
        names=[f'\\lev{lev:02d}\\P69_{lev:02d}.MUF',f'\\lev{lev:02d}\\P69_{lev:02d}.LEV',f'\\lev{lev:02d}\\P69_{lev:02d}.EVT',f'\\lev{lev:02d}\\BGM_{bgm:02d}',f'\\lev{lev:02d}\\MODELS{lev:02d}.POB']
        ptrs=[]
        for name in names:
            needle=name.encode('ascii')+b'\0'
            pos=raw.find(needle)
            if pos<0 or raw.find(needle,pos+1)>=0: fail('level resource path uniqueness',name)
            ptrs.append(LOAD+pos)
        out += struct.pack('<6I',*ptrs,2)
    return bytes(out)
local=payload[addr_off(ls):addr_off(le)]
if local != _build_level_resource_blob(payload): fail('level resource JP record contents','record/path mismatch')
for tag,raw in [('EU',eu_raw),('US',us_raw)]:
    blob=_build_level_resource_blob(raw)
    pos=raw.find(blob)
    if pos<0 or raw.find(blob,pos+1)>=0: fail('level resource cross-build unique table',tag)
ok('level resource table invariants','11 x 24-byte records; JP index*24 loader; lev00..08 + two lev09/BGM variants; EU/US reconstructed table unique')

# Residual micro cross-build stable data: complete nonzero data-region intervals, >=8 bytes,
# each occurring exactly once and byte-identically in both EU and US retail payloads.
ms=read_csv(DOC/'crossbuild_micro_stable_data.csv')
if len(ms)!=11 or sum(int(r['bytes']) for r in ms)!=237:
 fail('micro stable-data manifest shape',f'rows={len(ms)} bytes={sum(int(r["bytes"]) for r in ms)}')
for r in ms:
 ss=parse_int(r['start']);ee=parse_int(r['end']);blob=payload[addr_off(ss):addr_off(ee)]
 if ss<0x80085858 or ee-ss!=int(r['bytes']) or not any(blob): fail('micro stable-data region eligibility',r['name'])
 lr=next((x for x in rows if x['s']==ss and x['e']==ee and x['kind']=='data' and x['name']==r['name']),None)
 if not lr: fail('micro stable-data layout identity',r['name'])
 if eu_raw.count(blob)!=1 or us_raw.count(blob)!=1: fail('micro stable-data EU/US unique identity',r['name'])
 if eu_raw.find(blob)+LOAD!=parse_int(r['eu_address']) or us_raw.find(blob)+LOAD!=parse_int(r['us_address']):
  fail('micro stable-data cross-build address',r['name'])
ok('micro cross-build stable-data invariants','11 complete nonzero data-region intervals / 237 bytes; unique exact identity in EU and US')

# Residual small cross-build-stable data: complete preserved intervals uniquely identical in both later retail builds.
rx=read_csv(DOC/'residual_xbuild_stable_data.csv')
if not EU_EXE or not US_EXE: fail('residual cross-build refs supplied','missing EU/US refs')
eu_payload=EU_EXE.read_bytes()[0x800:]
us_payload=US_EXE.read_bytes()[0x800:]
rx_bytes=0
for r in rx:
 s0=parse_int(r['start']); e0=parse_int(r['end']); blob=payload[addr_off(s0):addr_off(e0)]; rx_bytes+=len(blob)
 lr=next((x for x in rows if x['s']==s0 and x['e']==e0 and x['kind']=='data' and x['name']==r['name']),None)
 if not lr: fail('residual xbuild stable layout identity',r['name'])
 if eu_payload.count(blob)!=1 or us_payload.count(blob)!=1: fail('residual xbuild stable EU/US unique identity',r['name'])
if rx_bytes!=56: fail('residual xbuild stable byte count',str(rx_bytes))
ok('residual cross-build stable-data invariants',f'{len(rx)} complete intervals / {rx_bytes} bytes; unique exact identity in EU and US')

# Residual runtime objects and JP-specific strings.
rrs=read_csv(DOC/'residual_runtime_and_strings.csv')
if len(rrs)!=9: fail('residual runtime/string manifest count',str(len(rrs)))
for r in rrs:
 s0=parse_int(r['start']); e0=parse_int(r['end'])
 lr=next((x for x in rows if x['s']==s0 and x['e']==e0 and x['kind']=='data' and x['name']==r['name']),None)
 if not lr: fail('residual runtime/string layout identity',r['name'])
# 256-byte general formatting buffer: three independent uses of exact base 0x8009FAF0; next fixed scratch starts at 0x8009FBF0.
for a,w in {0x80027CBC:0x3c04800a,0x80027CC0:0x2484faf0,0x80027CE0:0x3c10800a,0x80027CE4:0x2610faf0,0x80027D84:0x3c04800a,0x80027D88:0x2484faf0}.items():
 if u32(a)!=w: fail('format general buffer code proof',f'{a:#x}')
if not next((x for x in rows if x['s']==0x8009FAF0 and x['e']==0x8009FBF0 and x['name']=='format_general_buffer_256'),None): fail('format general buffer extent','missing')
# Psy-Q GetDrawEnv copies literal 0x5C bytes from 0x8009C180 through memcpy.
for a,w in {0x80070570:0x3c05800a,0x80070574:0x24a5c180,0x8007057C:0x0c021356,0x80070580:0x2406005c}.items():
 if u32(a)!=w: fail('DRAWENV shadow code proof',f'{a:#x}')
# Sound runtime record: caller passes base CDE4C and counts 1,1; initializer advances record base by 0xB0 and writes through +0xAC.
for a,w in {0x80067670:0x3c04800d,0x80067674:0x2484de4c,0x80067678:0x24050001,0x8006767C:0x0c01ec81,0x80067680:0x24060001,0x8007B3A8:0x248400b0,0x8007B334:0xac4000ac}.items():
 if u32(a)!=w: fail('SFX runtime record code proof',f'{a:#x}')
# Low-level descriptor: exact base 0x800D8040 passed to initializer, which writes u32 at +0 and +4.
for a,w in {0x8007DD90:0x3c05800e,0x8007DD94:0x24a58040,0x8007DDA0:0x0c01f821,0x8007DDA4:0x24040020,0x8007E0A4:0xaca30000,0x8007E0CC:0xaca30004}.items():
 if u32(a)!=w: fail('sound init descriptor code proof',f'{a:#x}')
# Memory-card identifiers are two separate 24-byte objects, both independently pointed to by the recovered card globals.
if u32(0x80087418)!=0x800107AC or u32(0x8008741C)!=0x800107C4: fail('memory-card save ID pointer table','pointer mismatch')
if payload[addr_off(0x800107AC):addr_off(0x800107C4)]!=b'BISLPS-01102-HYBRID0\0\0\0\0': fail('memory-card HYBRID0 bytes','mismatch')
if payload[addr_off(0x800107C4):addr_off(0x800107DC)]!=b'BISLPS-01102-HYBRID1\0\0\0\0': fail('memory-card HYBRID1 bytes','mismatch')
# Duplicate credit strings remain physically separate, not folded.
credit=b'Hybrid developed by Motivetime Limited\n\0'
if payload[addr_off(0x8008BB30):addr_off(0x8008BB58)]!=credit or payload[addr_off(0x8008BB58):addr_off(0x8008BB80)]!=credit: fail('duplicate Motivetime credit strings','bytes/addresses mismatch')
# Japanese prompt pointer and exact NUL-terminated bytes.
if u32(0x8009D2C8)!=0x800145E0: fail('JP prompt pointer','mismatch')
if payload[addr_off(0x800145E0):addr_off(0x800145FB)]!=b'Press$Obutton to continue.\0': fail('JP prompt bytes','mismatch')
ok('residual runtime/string invariants','9 objects / 687 bytes; code-proven extents and distinct duplicate strings retained')

# Residual structured static-data batch: fixed records, relocated pointer tables, JP menu/font resources.
rss=read_csv(DOC/'residual_structured_static.csv')
if len(rss)!=12: fail('residual structured-static manifest count',str(len(rss)))
for r in rss:
 s0=parse_int(r['start']);e0=parse_int(r['end'])
 if not next((x for x in rows if x['s']==s0 and x['e']==e0 and x['kind']=='data' and x['name']==r['name']),None): fail('residual structured-static layout identity',r['name'])
# Cross-build pre-script block: 17x8 records are exact; 12-pointer table retains null pattern and uniform relocation.
eu_p=EU_EXE.read_bytes()[0x800:]; us_p=US_EXE.read_bytes()[0x800:]
def sl(p,a,n): return p[a-LOAD:a-LOAD+n]
if sl(payload,0x80085908,136)!=sl(eu_p,0x8008C190,136) or sl(payload,0x80085908,136)!=sl(us_p,0x8008C180,136): fail('pre-script 17x8 cross-build identity','record bytes')
for bp,ba,delta in ((eu_p,0x8008C218,0x7510),(us_p,0x8008C208,0x7500)):
 jvals=[struct.unpack_from('<I',payload,addr_off(0x80085990)+i*4)[0] for i in range(12)]
 bvals=[struct.unpack_from('<I',bp,ba-LOAD+i*4)[0] for i in range(12)]
 for j,b in zip(jvals,bvals):
  if j==0:
   if b!=0: fail('pre-script pointer null pattern',hex(b))
  elif b-j!=delta: fail('pre-script pointer relocation',f'{j:#x}->{b:#x}')
# Weapon tuning block aligns immediately before exact sequence table. Later 72 bytes exact; first 48 are 24 positive s16 values in 300-unit tuning increments in all builds.
for bp,ba in ((eu_p,0x80090484),(us_p,0x80090474)):
 if sl(payload,0x80089C4C,72)!=sl(bp,ba+48,72): fail('weapon pre-sequence tail identity',f'{ba:#x}')
 vals=struct.unpack('<24h',sl(bp,ba,48)); jvals=struct.unpack('<24h',sl(payload,0x80089C1C,48))
 if any(v<=0 or v%300 for v in vals+jvals): fail('weapon tuning 24x s16 shape','non-positive/non-300 multiple')
# JP menu resources: four sequential glyph IDs e1..e4 and two 64-byte padded MUF path fields.
if struct.unpack_from('<4H',payload,addr_off(0x8008ABB4))!=(0xE1,0xE2,0xE3,0xE4): fail('JP menu glyph ID sequence','mismatch')
for a,text in ((0x8008ABBC,b'\\front\\JAPMENU.MUF\0'),(0x8008ABFC,b'\\front\\MADMENU.MUF\0')):
 block=sl(payload,a,64)
 if not block.startswith(text) or any(block[len(text):]): fail('JP menu fixed path buffer',f'{a:#x}')
# Font tail: 33-byte metric extension exact in EU/US; JP encoding tail is nine two-byte pairs with bounded sentinel endpoints.
if sl(payload,0x8008AD39,33)!=sl(eu_p,0x800915D1,33) or sl(payload,0x8008AD39,33)!=sl(us_p,0x800915C1,33): fail('font metric tail cross-build identity','mismatch')
if list(zip(sl(payload,0x8008AD5A,18)[0::2],sl(payload,0x8008AD5A,18)[1::2])) != [(0,0),(6,1),(7,1),(8,1),(9,1),(10,1),(11,1),(12,1),(0,0)]: fail('JP font encoding pairs','mismatch')
# 0x8008B028 neighborhood matches EU/US exactly after replacing relocated RAM pointers with a token.
def norm_ptr_words(blob):
 out=bytearray()
 for i in range(0,len(blob),4):
  c=blob[i:i+4]
  if len(c)==4:
   v=struct.unpack('<I',c)[0]
   out += b'PTR!' if 0x80010000<=v<0x80200000 else c
  else: out+=c
 return bytes(out)
if norm_ptr_words(sl(payload,0x8008B028,232))!=norm_ptr_words(sl(eu_p,0x800918F0,232)) or norm_ptr_words(sl(payload,0x8008B028,232))!=norm_ptr_words(sl(us_p,0x800918E0,232)): fail('0x8008B028 cross-build structural block','normalized mismatch')
# 0x8008B6DC: common IDs, eight uniformly relocated pointers; final mapping is allowed JP-vs-later ordering difference.
j=sl(payload,0x8008B6DC,64); eb=sl(eu_p,0x80091FA4,64); ub=sl(us_p,0x80091F94,64)
if j[:10]!=eb[:10] or j[:10]!=ub[:10] or j[44:52]!=eb[44:52] or j[44:52]!=ub[44:52]: fail('menu mapping common IDs','mismatch')
for bp,delta in ((eb,0xBC),(ub,0xB8)):
 for off in range(12,44,4):
  if struct.unpack_from('<I',bp,off)[0]-struct.unpack_from('<I',j,off)[0]!=delta: fail('menu mapping pointer relocation',f'off={off}')
# 72-byte constant+pointer table normalizes identically in all three builds.
if norm_ptr_words(sl(payload,0x8009C120,72))!=norm_ptr_words(sl(eu_p,0x800A3348,72)) or norm_ptr_words(sl(payload,0x8009C120,72))!=norm_ptr_words(sl(us_p,0x800A3338,72)): fail('0x8009C120 pointer table cross-build structure','normalized mismatch')
ok('residual structured-static invariants','12 objects / 722 bytes; fixed JP resources plus cross-build record/pointer structure')
# The eighth pointer in the menu mapping block intentionally names an empty string, not alignment padding.
# Its pointer relocates uniformly with the other seven mapping strings in both later retail builds.
if u32(0x8008B704)!=0x80013880 or payload[addr_off(0x80013880)]!=0:
    fail('intentional empty menu string JP identity','pointer/byte mismatch')
if struct.unpack_from('<I',eu_p,0x80091FCC-0x80010000)[0]!=0x8001393C or eu_p[0x8001393C-0x80010000]!=0:
    fail('intentional empty menu string EU relocation','pointer/byte mismatch')
if struct.unpack_from('<I',us_p,0x80091FBC-0x80010000)[0]!=0x80013938 or us_p[0x80013938-0x80010000]!=0:
    fail('intentional empty menu string US relocation','pointer/byte mismatch')
if not next((x for x in rows if x['s']==0x80013880 and x['e']==0x80013881 and x['kind']=='data' and x['name']=='empty_menu_string_80013880'),None):
    fail('intentional empty menu string layout identity','missing')
ok('intentional empty menu string invariant','JP pointer 0x8008B704 -> 0x80013880; uniformly relocated empty string in EU/US')


# Exhaustive residual nonzero-data classification. Every preserved byte left after this batch must be zero.
rnz=read_csv(DOC/'residual_nonzero_data.csv')
if len(rnz)!=30 or sum(int(r['bytes']) for r in rnz)!=211: fail('residual nonzero manifest shape',f'{len(rnz)} rows')
for r in rnz:
 s0=parse_int(r['start']);e0=parse_int(r['end']);blob=payload[addr_off(s0):addr_off(e0)]
 if not any(blob): fail('residual nonzero object content',r['name'])
 if not next((x for x in rows if x['s']==s0 and x['e']==e0 and x['kind']=='data' and x['name']==r['name']),None): fail('residual nonzero layout identity',r['name'])
# The only formerly preserved nonzero holes inside the executable-code span are embedded literals, each unique in EU/US.
for a,eua,usa in ((0x8006C900,0x800727E4,0x800727D4),(0x8006E2AC,0x800741A0,0x80074190),(0x80084CC8,0x8008B540,0x8008B530)):
 blob=payload[addr_off(a):addr_off(a)+8]
 if eu_p.count(blob)!=1 or us_p.count(blob)!=1: fail('embedded literal EU/US uniqueness',f'{a:#x}')
 if sl(eu_p,eua,8)!=blob or sl(us_p,usa,8)!=blob: fail('embedded literal relocated identity',f'{a:#x}')
# No remaining preserved/bin interval may contain a nonzero byte.
for x in rows:
 if x['kind']=='bin' and any(payload[addr_off(x['s']):addr_off(x['e'])]): fail('remaining preserved bytes all zero',x['name'])
ok('residual nonzero-data exhaustion','30 objects / 211 bytes classified; every remaining opaque/preserved byte was zero before zero-class conversion; embedded literals retained as data')

# Historical neutral-zero manifest exhaustion. The original 5,206-byte manifest is
# retained as provenance, but its ranges have since been split: semantically proven
# fragments became data and the rest became explicit pad/reserve. None may remain
# zero/bss/bin or contain nonzero retail bytes.
rz=read_csv(DOC/'residual_zero_classes.csv')
if len(rz)!=985 or sum(int(r['bytes']) for r in rz)!=5206:
    fail('historical residual zero-class manifest shape',f'{len(rz)} rows / {sum(int(r["bytes"]) for r in rz)} bytes')
for r in rz:
    s0=parse_int(r['start']); e0=parse_int(r['end'])
    if any(payload[addr_off(s0):addr_off(e0)]): fail('historical residual zero bytes',r['name'])
    pos=s0
    for x in rows:
        if x['e']<=s0 or x['s']>=e0: continue
        a=max(s0,x['s']); b=min(e0,x['e'])
        if a!=pos: fail('historical residual zero coverage',f'{r["name"]} gap at {pos:#x}')
        if x['kind'] not in {'data','pad'}:
            fail('historical residual zero class exhausted',f'{r["name"]}: {x["name"]} kind={x["kind"]}')
        pos=b
    if pos!=e0: fail('historical residual zero coverage',f'{r["name"]} end {pos:#x}!={e0:#x}')
ok('historical neutral-zero manifest exhausted',f'{len(rz)} original ranges / 5206 bytes now exclusively semantic data or explicit pad/reserve; zero=bss=bin=0')

# Residual zero ranges promoted to semantically identified runtime data.
rzs=read_csv(DOC/'residual_zero_semantics.csv')
if len(rzs)!=3 or sum(int(r['bytes']) for r in rzs)!=80:
    fail('residual zero-semantics manifest shape',f'{len(rzs)} rows / {sum(int(r["bytes"]) for r in rzs)} bytes')
expected_zs={
    'highaddr_geometry_state_8009e85c':(0x8009E85C,0x8009E860),
    'libcd_response_buffers_3x8':(0x800D8148,0x800D8160),
    'menu_runtime_config_52':(0x800DA578,0x800DA5AC),
}
for r in rzs:
    s0=parse_int(r['start']); e0=parse_int(r['end'])
    if r['name'] not in expected_zs or (s0,e0)!=expected_zs[r['name']]:
        fail('residual zero-semantics bounds',r['name'])
    if any(payload[addr_off(s0):addr_off(e0)]):
        fail('residual zero-semantics retail zero init',r['name'])
    if not next((x for x in rows if x['s']==s0 and x['e']==e0 and x['kind']=='data' and x['name']==r['name']),None):
        fail('residual zero-semantics layout identity',r['name'])
# High-address geometry state is independently dereferenced by three recovered code paths.
for a,w in {
    0x8009DAD0:0x3c0a800a, 0x8009DAD4:0x8d4ae85c,
    0x8009DD54:0x3c18800a, 0x8009DD58:0x8f18e85c,
    0x8009E2E0:0x3c14800a, 0x8009E2E4:0x8e94e85c,
}.items():
    if u32(a)!=w: fail('highaddr geometry-state direct xrefs',f'{a:#x}: {u32(a):08x}!={w:08x}')
# LIBCD uses three distinct bases (+0,+8,+16) and copies exactly seven result bytes.
for a,w in {
    0x800829F0:0x3c05800e, 0x800829F4:0x24a58150,
    0x80082A24:0x3c05800e, 0x80082A28:0x24a58148,
    0x80082C78:0x3c05800e, 0x80082C7C:0x24a58150,
    0x80082CAC:0x3c05800e, 0x80082CB0:0x24a58148,
    0x80082CEC:0x3c04800e, 0x80082CF0:0x24848158,
    0x80082A84:0x24030007, 0x80082A98:0xa0a20000,
}.items():
    if u32(a)!=w: fail('LIBCD response-buffer xrefs/copy bound',f'{a:#x}: {u32(a):08x}!={w:08x}')
# Menu/game config base is materialized and passed to auto_func_8006ae08; that initializer
# writes a 32-bit field at +0x20 and loops eight halfwords from +0x24 through +0x32.
for a,w in {
    0x8004380C:0x3c10800e, 0x80043810:0x2610a578,
    0x80043814:0x0c01ab82, 0x80043818:0x02002021,
    0x8006AFD8:0x02001821, 0x8006B000:0xa4620024,
    0x8006B004:0x28c20008, 0x8006B00C:0x24630002,
    0x8006B070:0xae000020,
}.items():
    if u32(a)!=w: fail('menu runtime-config extent/init',f'{a:#x}: {u32(a):08x}!={w:08x}')
ok('residual zero-semantics invariants','3 runtime objects / 80 bytes; direct JP xrefs, fixed copy/loop bounds, and exact next-object extent')

# Cross-build boundary proof: in all three retail builds the homologous high-address
# continuation ends exactly one byte after the last nonzero payload byte. Everything
# following that recovered code is therefore zero-initialized image storage.
def last_nonzero_addr(raw):
 pl=raw[0x800:]
 return LOAD + max(i for i,b in enumerate(pl) if b)
if last_nonzero_addr(ref)!=0x8009E3EB: fail('JP zero-init boundary','last nonzero mismatch')
if last_nonzero_addr(EU_EXE.read_bytes())!=0x800A58FB: fail('EU zero-init boundary','last nonzero mismatch')
if last_nonzero_addr(US_EXE.read_bytes())!=0x800A58EB: fail('US zero-init boundary','last nonzero mismatch')
hxrows=read_csv(DOC/'highaddr_crossbuild_code.csv')
hx=next((r for r in hxrows if r['name']=='highaddr_shared_continuation'),None)
if not hx or parse_int(hx['jp_end'])!=0x8009E3EC or parse_int(hx['eu_start'])+0x804!=0x800A58FC or parse_int(hx['us_start'])+0x804!=0x800A58EC:
 fail('cross-build zero-init code boundary','high-address continuation boundary mismatch')
ok('cross-build zero-init boundary','JP 0x8009E3EC; EU 0x800A58FC; US 0x800A58EC; each begins immediately after the last nonzero byte')

# ECD free-index stack: 234 x u16 at 0x800A09C0. The first u16 was already an xref-global;
# the remaining 233 entries are now represented explicitly while retaining the old label as an alias.
efs=read_csv(DOC/'ecd_free_index_stack.csv')
if len(efs)!=1: fail('ECD free-index stack manifest row count',str(len(efs)))
er=efs[0]; es=parse_int(er['start']); ee=parse_int(er['end'])
if (es,ee)!=(0x800A09C0,0x800A0B94) or ee-es!=234*2 or int(er['entries'])!=234 or int(er['stride'])!=2:
 fail('ECD free-index stack shape',f'{es:#x}-{ee:#x}')
tail=next((x for x in rows if x['s']==0x800A09C2 and x['e']==0x800A0B94 and x['kind']=='data' and x['name']=='ecd_free_index_stack_tail_233'),None)
if not tail: fail('ECD free-index stack tail layout identity','missing')
if any(payload[addr_off(es):addr_off(ee)]): fail('ECD free-index stack retail zero init','nonzero bytes')
# entity_pools_reset: v1=0; a2=233; base 0x800A09C0; store halfword; v1++; test v1<234; base+=2.
checks_words={
 0x80033A28:0x00001821, 0x80033A2C:0x240600e9,
 0x80033A38:0x3c04800a, 0x80033A3C:0x248409c0,
 0x80033A40:0x00c31023, 0x80033A44:0xa4820000,
 0x80033A50:0x24630001, 0x80033A54:0x2c6200ea,
 0x80033A5C:0x24840002,
}
for a,w in checks_words.items():
 if u32(a)!=w: fail('ECD free-index stack init loop',f'{a:#x}: {u32(a):08x}!={w:08x}')
# ecd_rebuild_free_list independently uses the same base with a 234-entry bound.
if u32(0x80033D6C)!=0x3c06800a or u32(0x80033D70)!=0x24c609c0 or u32(0x80033DBC)!=0x28a200ea:
 fail('ECD free-index stack rebuild corroboration','instruction mismatch')
ok('ECD free-index stack invariants','234 x u16 / 468 bytes; JP reset loop proves base,+2 stride,0xEA count; rebuild path corroborates')

# Matching-C batch 1: compiler-invariant tiny leaves.  Keep each physical function distinct,
# including identical empty bodies at different historical addresses.
matching_c_batch1=[
 ('crossbuild_static_8002797c',0x8002797C,0x80027984,b'\x08\x00\xe0\x03\x00\x00\x00\x00'),
 ('auto_leaf_8004cdb8',0x8004CDB8,0x8004CDC0,b'\x08\x00\xe0\x03\x01\x00\x02\x24'),
 ('auto_leaf_8004cdd0',0x8004CDD0,0x8004CDD8,b'\x08\x00\xe0\x03\x00\x00\x00\x00'),
 ('crossbuild_static_80055ce4',0x80055CE4,0x80055CEC,b'\x08\x00\xe0\x03\x00\x00\x00\x00'),
 ('crossbuild_static_80055cec',0x80055CEC,0x80055CF4,b'\x08\x00\xe0\x03\x00\x00\x00\x00'),
 ('auto_leaf_80067f2c',0x80067F2C,0x80067F34,b'\x08\x00\xe0\x03\x00\x00\x00\x00'),
 ('auto_leaf_8006c8b8',0x8006C8B8,0x8006C8C0,b'\x08\x00\xe0\x03\x00\x00\x00\x00'),
 ('crossbuild_static_8007e8d0',0x8007E8D0,0x8007E8D8,b'\x08\x00\xe0\x03\x00\x00\x00\x00'),
]
func_rows_now=read_csv(ROOT/'config/jp_functions.csv')
func_by_addr={parse_int(r['address']):r for r in func_rows_now}
for name,s0,e0,expect_blob in matching_c_batch1:
    lr=next((x for x in rows if x['s']==s0 and x['e']==e0 and x['kind']=='c' and x['name']==name),None)
    if not lr: fail('matching-C batch1 layout identity',name)
    fr=func_by_addr.get(s0)
    if not fr or fr.get('status')!='exact_c' or fr.get('name')!=name:
        fail('matching-C batch1 catalog identity',name)
    blob=payload[addr_off(s0):addr_off(e0)]
    if blob!=expect_blob: fail('matching-C batch1 retail bytes',f'{name}: {blob.hex()}')
    src=ROOT/'src/matching/auto_leaf_c'/f'{name}.c'
    if not src.exists(): fail('matching-C batch1 source exists',str(src))
# Whole-EXE identity below guarantees the compiled C contributes these exact bytes in the linked image.
ok('matching-C compiler-invariant leaf batch','8 distinct functions / 64 bytes promoted from ASM to natural C; physical duplicates retained separately')


# Pass 24: four more current-Clang exact-C leaves recovered by reproducing retail
# small-data placement and return-delay scheduling without inline assembly.
matching_c_pass24=[
 ('auto_leaf_80059070',0x80059070,0x80059084,bytes.fromhex('2c1780af0a80013c04e820ac0800e00300000000')),
 ('auto_leaf_80069ff8',0x80069FF8,0x8006A008,bytes.fromhex('0980013c7ccf20ac0800e00300000000')),
 ('auto_leaf_8007d770',0x8007D770,0x8007D780,bytes.fromhex('0f80013c20d220a40800e00300000000')),
 ('SsSetStereo',0x800809FC,0x80080A0C,bytes.fromhex('0f80013c285420a40800e00300000000')),
]
for name,s0,e0,expect_blob in matching_c_pass24:
    lr=next((x for x in rows if x['s']==s0 and x['e']==e0 and x['kind']=='c' and x['name']==name),None)
    if not lr: fail('Pass24 matching-C layout identity',name)
    blob=payload[addr_off(s0):addr_off(e0)]
    if blob!=expect_blob: fail('Pass24 matching-C retail bytes',f'{name}: {blob.hex()}')
    src_candidates=list((ROOT/'src/matching').rglob(f'{name}.c'))
    if len(src_candidates)!=1: fail('Pass24 matching-C source identity',f'{name}: {len(src_candidates)} candidates')
ok('Pass24 matching-C additions','4 functions / 68 bytes promoted from exact ASM to exact C')

# Preserve physically distinct duplicate functions: identical machine code at different addresses must remain separate catalog entries.
dm=read_csv(DOC/'duplicate_function_manifest.csv')
if len(dm)!=42: fail('duplicate-function manifest address count',str(len(dm)))
bygrp={}
for r in dm: bygrp.setdefault(int(r['group']),[]).append(r)
if len(bygrp)!=16: fail('duplicate-function manifest group count',str(len(bygrp)))
func_rows=read_csv(ROOT/'config/jp_functions.csv')
func_addrs={r['address'].lower() for r in func_rows}
import hashlib as _hashlib
for gid,grp in bygrp.items():
 addrs=[]; hashes=set(); sizes=set()
 for r in grp:
  a=parse_int(r['address']); n=int(r['size']); blob=payload[addr_off(a):addr_off(a)+n]
  h=_hashlib.sha256(blob).hexdigest(); hashes.add(h); sizes.add(n); addrs.append(a)
  if r['address'].lower() not in func_addrs: fail('duplicate-function distinct catalog address',r['address'])
  if h!=r['sha256']: fail('duplicate-function byte identity',r['address'])
 if len(set(addrs))!=len(addrs) or len(hashes)!=1 or len(sizes)!=1: fail('duplicate-function group integrity',str(gid))
ok('duplicate-function preservation invariant',f'{len(bygrp)} identical-code groups retained at {len(dm)} distinct addresses; no dedup/folding')

# Final neutral-zero completion: semantically proven zero-runtime fragments.
final_frag=read_csv(DOC/'final_zero_runtime_fragments.csv')
frag_total=0
for r in final_frag:
    s0=parse_int(r['start']); e0=parse_int(r['end']); n=int(r['size']); name=r['fragment_name']
    if e0-s0!=n: fail('final zero runtime fragment length',name)
    lr=next((x for x in rows if x['s']==s0 and x['e']==e0 and x['kind']=='data' and x['name']==name),None)
    if not lr: fail('final zero runtime fragment layout identity',name)
    if any(payload[addr_off(s0):addr_off(e0)]): fail('final zero runtime fragment retail zero bytes',name)
    frag_total+=n
if frag_total!=1255: fail('final zero runtime fragment total',str(frag_total))
ok('final zero runtime fragments',f'{len(final_frag)} fragments / {frag_total} bytes promoted only inside code/format-bounded logical objects')

# All ten completed logical objects must now be fully semantic data, while preserving
# pre-existing subobject symbols as distinct source sections rather than folding them.
logical_zero_objects=[
    ('memcard_wide_text_buffer_32x16',0x8009EEB8,0x8009EEF8),
    ('memcard_name_work_28',0x8009EEFC,0x8009EF18),
    ('memcard_slot_status_5x4',0x8009EF1C,0x8009EF30),
    ('format_s32_decimal_scratch_13',0x8009FC14,0x8009FC21),
    ('format_reverse_decimal_prefix_24',0x8009FC28,0x8009FC40),
    ('ecd_render_scratch_record',0x800A0540,0x800A05BC),
    ('muf_fragment_parse_scratch',0x800A5E20,0x800A5E40),
    ('level_animation_records_16x24',0x800C2088,0x800C22C8),
    ('boot_text_buffer_64',0x800D7B38,0x800D7B78),
    ('runtime_records_24x16_800d7d24',0x800D7D24,0x800D7EA4),
]
for name,s0,e0 in logical_zero_objects:
    pos=s0
    cover=[]
    for x in rows:
        if x['e']<=s0 or x['s']>=e0: continue
        a=max(x['s'],s0); b=min(x['e'],e0)
        if a!=pos: fail('final logical zero object continuity',f'{name} gap at {pos:#x}')
        if x['kind']!='data': fail('final logical zero object semantic coverage',f'{name}: {x["name"]} kind={x["kind"]}')
        cover.append((a,b,x['name'])); pos=b
    if pos!=e0: fail('final logical zero object continuity',f'{name} ends {pos:#x}!={e0:#x}')
    if any(payload[addr_off(s0):addr_off(e0)]): fail('final logical zero object bytes',name)
ok('final bounded runtime-object coverage',f'{len(logical_zero_objects)} logical zero-initialized objects fully semantic without folding existing subobjects')

# Representative JP-native instruction proofs for the new logical objects.
# These assert the exact retail instructions that materialize bases and hard bounds/strides.
proof_words={
    0x8001B2E8:0x3c04800a, 0x8001B2EC:0x2484ef1c, 0x8001B300:0x28620005, # 5 x s32 card status
    0x80027F64:0x3c01800a, 0x80027F68:0xa022fc14, 0x80027FB4:0x28c2000b, # signed decimal scratch
    0x80028FE8:0x3c05800a, 0x80028FEC:0x24a5fc47, 0x80029000:0x24a7ffe1, # reverse buffer fc47 down to fc28
    0x8002EFB4:0x3c10800a, 0x8002EFB8:0x26100540,                       # ECD render scratch base
    0x80055D50:0x3c10800a, 0x80055D54:0x26105e20,                       # MUF parser scratch base
    0x80065284:0x3c04800c, 0x80065288:0x24842088, 0x800652DC:0x24840024, # animation base/+0x24 stride
    0x8006BC38:0x3c04800d, 0x8006BC3C:0x24847b38,                       # boot text buffer base
    0x80075E10:0x3c03800d, 0x80075E14:0x24637d24, 0x80075ED4:0x28820018, # 24 records
}
for a,w in proof_words.items():
    if u32(a)!=w: fail('final runtime JP instruction proof',f'{a:#x}: {u32(a):#010x}!={w:#010x}')
ok('final runtime JP instruction proofs',f'{len(proof_words)} exact base/bound/stride instructions')

# Pass 22: four previously neutral reserve fragments are directly proven runtime/static objects.
pass22_objects={
    'runtime_callback_slots_8_80097dd8':(0x80097DD8,0x80097DF8),
    'evt_six_byte_state_table_8009e920':(0x8009E920,0x8009E926),
    'menu_selection_value_table_5_8009d2f8':(0x8009D2F8,0x8009D2FD),
    'cd_path_work_prefix_8_8009fa44':(0x8009FA44,0x8009FA4C),
}
for name,(s0,e0) in pass22_objects.items():
    lr=next((x for x in rows if x['s']==s0 and x['e']==e0 and x['kind']=='data' and x['name']==name),None)
    if not lr: fail('pass22 recovered reserve layout identity',name)
    if any(payload[addr_off(s0):addr_off(e0)]): fail('pass22 recovered reserve bytes are zero',name)
ok('pass22 recovered reserve objects',f'{len(pass22_objects)} objects / 51 bytes promoted from reserve to semantic data')

pass22_proof_words={
    # 8 x u32 callback/state slots: exact base, count=8, loop store and +4 stride.
    0x8006DF7C:0x3c048009, 0x8006DF80:0x24847dd8, 0x8006DF8C:0x24050008,
    0x8006E204:0xac800000, 0x8006E210:0x24840004,
    # load_evt six-byte table: exact base, six-entry bound, byte load.
    0x80036720:0x3c07800a, 0x80036724:0x24e7e920, 0x800368A4:0x28420006,
    0x800368D8:0x90440000,
    # menu selection values: base+index, index<5, byte load.
    0x8005C3FC:0x3c01800a, 0x8005C400:0x00310821, 0x8005C404:0x9022d2f8,
    0x8005C47C:0x2a220005,
    # CD path work prefix: exact destination and explicit stores through +7.
    0x8001C970:0x3c04800a, 0x8001C974:0x2484fa44, 0x8001C988:0xa8820003,
    0x8001C990:0xa8830007,
}
for a,w in pass22_proof_words.items():
    if u32(a)!=w: fail('pass22 JP instruction proof',f'{a:#x}: {u32(a):#010x}!={w:#010x}')
ok('pass22 JP instruction proofs',f'{len(pass22_proof_words)} exact instructions prove four recovered zero objects')


# Pass 23: three one-byte tails previously classified as runtime alignment are
# directly covered by recovered JP memory operations.
pass23_objects={
    'gp_global_8009e60c':(0x8009E60C,0x8009E610),
    'code_xref_global_8009e84c':(0x8009E84C,0x8009E850),
    'cd_compare_signature_byte_8009fa40':(0x8009FA40,0x8009FA41),
}
for name,(s0,e0) in pass23_objects.items():
    lr=next((x for x in rows if x['s']==s0 and x['e']==e0 and x['kind']=='data' and x['name']==name),None)
    if not lr: fail('pass23 recovered reserve-tail layout identity',name)
    if any(payload[addr_off(s0):addr_off(e0)]): fail('pass23 recovered reserve-tail bytes are zero',name)
ok('pass23 recovered reserve tails','3 bytes promoted from reserve to semantic data')

pass23_proof_words={
    # Full 4-byte unaligned store to 0x8009E60C..0x8009E60F.
    0x80045040:0x3c05800a, 0x80045044:0x24a5e60c,
    0x80045054:0xa8a20003, 0x80045058:0xb8a20000,
    # Full 4-byte unaligned load/store pairs on geometry state 0x8009E84C..0x8009E84F.
    0x8002CEB4:0x3c05800a, 0x8002CEB8:0x24a5e84c,
    0x8002CEBC:0x88a20003, 0x8002CEC0:0x98a20000,
    0x8002CF68:0x3c05800a, 0x8002CF6C:0x24a5e84c,
    0x8002CF7C:0xa8a20003, 0x8002CF80:0xb8a20000,
    # Direct byte read of 0x8009FA40 via pointer 0x8009FA42 and offset -2.
    0x8001C480:0x3c04800a, 0x8001C484:0x2484fa42,
    0x8001C4B8:0x9083fffe,
    # Independent base formation at 0x8009FA40 before a helper call.
    0x8001C674:0x3c05800a, 0x8001C678:0x24a5fa40,
}
for a,w in pass23_proof_words.items():
    if u32(a)!=w: fail('pass23 JP instruction proof',f'{a:#x}: {u32(a):#010x}!={w:#010x}')
ok('pass23 JP instruction proofs',f'{len(pass23_proof_words)} exact instructions prove three recovered reserve-tail bytes')

# Final classification of all remaining source-represented zero bytes.
final_class=read_csv(DOC/'final_zero_classification.csv')
class_total=0
for r in final_class:
    s0=parse_int(r['start']); e0=parse_int(r['end']); n=int(r['size']); name=r['final_layout_name']
    if e0-s0!=n: fail('final pad/reserve classification length',name)
    lr=next((x for x in rows if x['s']==s0 and x['e']==e0 and x['kind']=='pad' and x['name']==name),None)
    if not lr: fail('final pad/reserve layout identity',name)
    if any(payload[addr_off(s0):addr_off(e0)]): fail('final pad/reserve bytes are zero',name)
    class_total+=n
if class_total!=3789: fail('final pad/reserve total',str(class_total))
if kind_bytes['zero']!=0 or kind_bytes['bss']!=0 or kind_bytes['bin']!=0:
    fail('neutral/opaque classes exhausted',f'zero={kind_bytes["zero"]} bss={kind_bytes["bss"]} bin={kind_bytes["bin"]}')
if kind_bytes['pad']!=class_total: fail('pad/reserve accounting',f'{kind_bytes["pad"]}!={class_total}')
ok('neutral zero-space classification complete',f'{len(final_class)} ranges / {class_total} bytes explicitly classified as alignment/runtime/linker reserve; zero=0 bss=0 opaque=0')

# build outputs if present
if BUILD_EXE.exists():
    cur=BUILD_EXE.read_bytes()
    if cur!=ref:
        first=next(i for i,(a,b) in enumerate(zip(cur,ref)) if a!=b) if len(cur)==len(ref) else -1
        fail('whole rebuilt EXE byte identity', f'len={len(cur)}/{len(ref)} firstdiff={first}')
    if hashlib.sha256(cur).hexdigest()!=CANON_SHA: fail('whole rebuilt EXE SHA-256',hashlib.sha256(cur).hexdigest())
    ok('whole rebuilt EXE byte identity/SHA', f'0 differing bytes; {CANON_SHA}')
else:
    fail('build output exists', str(BUILD_EXE))

# if image.bin exists, verify payload too; otherwise verify alternative payload.bin if present
for bp in (BUILD_PAYLOAD,ROOT/'build/jp/payload.bin'):
    if bp.exists():
        bb=bp.read_bytes()
        if bb!=payload: fail('linked payload byte identity',f'{bp}: len={len(bb)} expected={len(payload)}')
        ok('linked payload byte identity',f'{bp.name}: 0 differing bytes')
        break

# Report semantic reconstruction separately from explicit zero-source representation.
semantic=kind_bytes['asm']+kind_bytes['data']+kind_bytes['c']
source=semantic+kind_bytes['zero']+kind_bytes['bss']+kind_bytes['pad']
if semantic!=825651: fail('semantic reconstructed count',str(semantic))
if source!=PAYLOAD_SIZE or kind_bytes['bin']!=0: fail('source-represented aggregate',f'source={source} bin={kind_bytes["bin"]}')
ok('reconstructed/source aggregate',f'semantic={semantic} ({semantic/PAYLOAD_SIZE*100:.4f}%); source={source} (100.0000%); opaque=0')

lines=['Hybrid PSX JP 5.877 hard audit','='*48,'']
for name,passed,detail in checks:
    lines.append(f'[PASS] {name}: {detail}')
lines += ['',f'PASS: {len(checks)} checks',f'Semantic reconstructed: {semantic}/{PAYLOAD_SIZE} ({semantic/PAYLOAD_SIZE*100:.4f}%)',f'Source represented: {source}/{PAYLOAD_SIZE} ({source/PAYLOAD_SIZE*100:.4f}%)',f'Code ASM: {kind_bytes["asm"]}/{PAYLOAD_SIZE} ({kind_bytes["asm"]/PAYLOAD_SIZE*100:.4f}%)',f'Recovered data: {kind_bytes["data"]}/{PAYLOAD_SIZE} ({kind_bytes["data"]/PAYLOAD_SIZE*100:.4f}%)',f'Exact C: {kind_bytes["c"]} bytes',f'Zero-init/BSS: {kind_bytes["bss"]} bytes',f'Explicit unresolved zero: {kind_bytes["zero"]} bytes',f'Resolved padding/reserve: {kind_bytes["pad"]} bytes',f'Opaque preserved: {kind_bytes["bin"]} bytes',f'Canonical SHA-256: {CANON_SHA}','']
OUT.write_text('\n'.join(lines))
print('\n'.join(lines))

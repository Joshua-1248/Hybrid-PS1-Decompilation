#!/usr/bin/env python3
"""Test R103 horizontal room stage against freshly generated JP instruction blocks using R93 runtime services.
Linux x86-64/glibc only. Private temporary ELF copy has DF_1_PIE cleared
for dlopen; bundled production files are never modified. Private JP P69.EXE required.
"""
import argparse, hashlib, pathlib, struct, subprocess, tempfile
ROOT=pathlib.Path(__file__).resolve().parents[1]
HASHES={'gcc':'c95e89bbc4986a7868465475b4184ccec26dc458400c16f54eacd71a1983e671','clang':'c9fd60b385224eed92d76b77318e0c97d8efba3fc5c05b49809be22833cfa647'}
SYMS={'readmem','writemem','gte_write','gte_read','gte_cmd','pc_store_sxy','stop','aot_dispatch','pc_options','tick','md','merge_load','merge_store'}
def main():
    ap=argparse.ArgumentParser(description=__doc__); ap.add_argument('--compiler',choices=HASHES,required=True); ap.add_argument('--baserom',type=pathlib.Path,required=True); args=ap.parse_args()
    subprocess.run(['python3',str(ROOT/'tools/generate.py'),str(args.baserom.resolve())],cwd=ROOT,check=True)
    cc=args.compiler; path=ROOT/'bin'/'oracle_r93'/f'hybrid_pc_{cc}'; data=bytearray(path.read_bytes())
    if hashlib.sha256(data).hexdigest()!=HASHES[cc]: raise SystemExit('Unexpected retained executable hash')
    if data[:6]!=b'\x7fELF\x02\x01' or struct.unpack_from('<HH',data,16)!=(3,62): raise SystemExit('Expected x86-64 PIE')
    phoff=struct.unpack_from('<Q',data,32)[0]; ents,n=struct.unpack_from('<HH',data,54); patched=0
    for i in range(n):
        off=phoff+i*ents
        if struct.unpack_from('<I',data,off)[0]!=2: continue
        o=struct.unpack_from('<Q',data,off+8)[0]; size=struct.unpack_from('<Q',data,off+32)[0]
        for j in range(o,o+size,16):
            tag,val=struct.unpack_from('<QQ',data,j)
            if tag==0x6ffffffb and val&0x08000000:
                struct.pack_into('<Q',data,j+8,val&~0x08000000); patched+=1
    if patched!=1: raise SystemExit('Unexpected PIE dynamic flags')
    syms={}
    for line in subprocess.check_output(['nm',str(path)],text=True).splitlines():
        fields=line.split()
        if len(fields)==3 and fields[2] in SYMS: syms[fields[2]]=int(fields[0],16)
    if set(syms)!=SYMS: raise SystemExit('Missing retained ELF symbols')
    with tempfile.TemporaryDirectory(prefix='hybrid-r103-') as tmp:
        d=pathlib.Path(tmp); (d/'oracle.so').write_bytes(data)
        (d/'oracle_offsets.h').write_text(''.join(f'#define OFF_{k} 0x{v:x}ull\n' for k,v in sorted(syms.items())))
        rom=args.baserom.read_bytes()
        table=struct.unpack_from('<5I',rom,2048+0x8008a3f0-0x80010000)
        (d/'retail_table.h').write_text('static const uint32_t room_edges[5]={'+','.join(hex(x) for x in table)+'};\n')
        # Extract only test target blocks from generated translation units. No game bytes shipped.
        import re
        for group,lo,hi in [(15,0x8002f748,0x80030004),(16,0x80030004,0x80032018),(17,0x80032018,0x80032dd4),(47,0x8006e8ac,0x8006eb38),(48,0x80070bdc,0x80071400)]:
            src=(ROOT/'build/generated'/f'block_{group:03}.c').read_text()
            head=src[:src.index('case ')]
            cases=re.split(r'(?=case 0x[0-9a-f]+u:)',src[src.index('case '):src.index('default:stop')])
            selected=[c for c in cases if c.startswith('case ') and lo<=int(re.match(r'case (0x[0-9a-f]+)u:',c).group(1),16)<hi]
            (d/f'group_{group}.c').write_text(head+''.join(selected)+'default:stop(h,"unexpected oracle block",h->pc);return;}}\n')
        subprocess.run([cc,'-D_GNU_SOURCE','-DFRESH_R100_ORACLE','-std=c11','-fwrapv','-fno-strict-aliasing','-O2','-Isrc','-Inew','-Itests',f'-I{d}', 'tests/test_r103_room_horizontal.c','tests/retained_oracle.c','tests/r103_room_oracle.c',*[str(d/f'group_{g}.c') for g in (15,16,17,47,48)],'decomp_drafts/room_renderer_horizontal_80030f4c.c','decomp_drafts/room_renderer_80030224.c','decomp_drafts/room_renderer_entry_80030224.c','decomp_drafts/room_renderer_geometry_setup_800305c4.c','-ldl','-lm','-o',str(d/'test')],cwd=ROOT,check=True)
        print(f'{cc}: fresh authenticated JP instruction blocks, hash-pinned R93 runtime services; synthetic fixtures',flush=True)
        subprocess.run([str(d/'test'),str(d/'oracle.so')],cwd=ROOT,check=True)
if __name__=='__main__': main()

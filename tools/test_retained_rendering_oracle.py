#!/usr/bin/env python3
"""Test R97 rendering drafts against the hash-pinned R93 native AOT binaries.
Linux x86-64/glibc only. Private temporary ELF copy has DF_1_PIE cleared
for dlopen; bundled production files are never modified. No retail ROM read.
"""
import argparse, hashlib, pathlib, struct, subprocess, tempfile
ROOT=pathlib.Path(__file__).resolve().parents[1]
HASHES={'gcc':'c95e89bbc4986a7868465475b4184ccec26dc458400c16f54eacd71a1983e671','clang':'c9fd60b385224eed92d76b77318e0c97d8efba3fc5c05b49809be22833cfa647'}
SYMS={'readmem','writemem','gte_write','gte_read','gte_cmd','pc_store_sxy','stop','aot_dispatch','pc_options'}
def main():
    ap=argparse.ArgumentParser(description=__doc__); ap.add_argument('--compiler',choices=HASHES,required=True); args=ap.parse_args()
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
    with tempfile.TemporaryDirectory(prefix='hybrid-r97-') as tmp:
        d=pathlib.Path(tmp); (d/'oracle.so').write_bytes(data)
        (d/'oracle_offsets.h').write_text(''.join(f'#define OFF_{k} 0x{v:x}ull\n' for k,v in sorted(syms.items())))
        subprocess.run([cc,'-D_GNU_SOURCE','-DRETAINED_ORACLE','-DRETAINED_MODEL_SEAMS','-std=c11','-fwrapv','-fno-strict-aliasing','-O2','-Isrc','-Inew','-Itests',f'-I{d}', 'tests/test_r97_model.c','tests/retained_oracle.c','decomp_drafts/ecd_render_model_8002e0ac.c','decomp_drafts/model_render_setup_8002dc44.c','-ldl','-lm','-o',str(d/'test')],cwd=ROOT,check=True)
        print(f'{cc}: hash-pinned R93 oracle, synthetic RAM fixtures',flush=True)
        for mode in ['ecd','setup']:
            subprocess.run([str(d/'test'),str(d/'oracle.so'),mode],cwd=ROOT,check=True)
        subprocess.run([cc,'-D_GNU_SOURCE','-DRETAINED_ORACLE','-std=c11','-fwrapv','-fno-strict-aliasing','-O2','-Isrc','-Inew','-Itests',f'-I{d}', 'tests/test_r97_subdivided.c','tests/retained_oracle.c','decomp_drafts/ecd_subdivided_geometry_8002cd68.c','-ldl','-lm','-o',str(d/'subdivided')],cwd=ROOT,check=True)
        subprocess.run([str(d/'subdivided'),str(d/'oracle.so')],cwd=ROOT,check=True)
if __name__=='__main__': main()

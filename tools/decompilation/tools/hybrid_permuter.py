#!/usr/bin/env python3
"""Local decomp-permuter bridge for Hybrid; heuristic results never promote C.
Prepare private target ELF from authenticated retail, compile variants with cc1,
and provide a narrow GNU-style disassembly interface for the upstream scorer.
"""
import argparse, json, os, shlex, shutil, subprocess, sys, tempfile
from pathlib import Path
import hybrid_match as m
import historical_psx_adapter as h
ROOT=Path(__file__).resolve().parents[1]
SELF=Path(__file__).resolve()
def run(args,**kwargs):
    return subprocess.run([str(x) for x in args],check=True,timeout=45,**kwargs)
def compile_variant(config,source,out):
    c=json.loads(Path(config).read_text());cc1=h.authenticate(os.environ['HYBRID_CC1']);runner=h.runner_candidates()[0]
    with tempfile.TemporaryDirectory() as tmp:
        d=Path(tmp); raw=d/'candidate.s'; elf=d/'candidate.elf'
        h.command([*runner,cc1,'-quiet',*c['flags'],Path(source).resolve(),'-o',raw]);h.assemble_and_link(raw,elf,c['symbol'],int(c['address'],16),g=c['g'],alias={k:int(v,0) if isinstance(v,str) else v for k,v in c['aliases'].items()});shutil.copyfile(elf,out)
def prepare(a):
    rt=m.Retail(a.baserom,a.layout);r=rt.section(a.symbol);d=a.out.resolve();d.mkdir(parents=True,exist_ok=False)
    cfg={'symbol':a.symbol,'address':hex(r['start']),'flags':['-O2','-G0'],'g':a.g,'aliases':h.aliases(a.source)}; (d/'config.json').write_text(json.dumps(cfg,indent=2)+'\n')
    h.preprocess(a.source.resolve(),d/'base.c')
    with tempfile.TemporaryDirectory() as tmp:
        t=Path(tmp); s=t/'target.s'; o=t/'target.o'; ld=t/'target.ld'
        s.write_text('.text\n.set noreorder\n.globl '+a.symbol+'\n.type '+a.symbol+',@function\n'+a.symbol+':\n'+''.join(f'.word 0x{w:08x}\n' for w in m.words(rt.bytes(r)))+'.size '+a.symbol+', .-'+a.symbol+'\n')
        ld.write_text(f'SECTIONS {{ .text 0x{r["start"]:08x} : SUBALIGN(4) {{ *(.text) }} }}\n')
        run([os.environ.get('CLANG','clang'),'--target=mipsel-none-elf','-march=mips1','-mabi=32','-c',s,'-o',o]);run([os.environ.get('LD_LLD','ld.lld'),'-m','elf32ltsmip','--entry='+a.symbol,'-T',ld,o,'-o',d/'target.o'])
    if m.elf_function(d/'target.o',a.symbol)!=(r['start'],rt.bytes(r)):raise RuntimeError('target ELF failed retail parity')
    q=shlex.quote; invocation=' '.join(map(q,[sys.executable,str(SELF),'compile',str(d/'config.json')]))
    (d/'compile.sh').write_text('#!/bin/bash\nset -euo pipefail\n[ "$2" = -o ]\nexec '+invocation+' "$1" "$3"\n');(d/'compile.sh').chmod(0o755)
    dump=' '.join(map(q,[sys.executable,str(SELF),'dump',a.symbol]));(d/'settings.toml').write_text('compiler_type = "gcc"\nfunc_name = '+json.dumps(a.symbol)+'\nobjdump_command = '+json.dumps(dump)+'\n')
    print('Prepared private permuter work directory:',d)
def dump(symbol,path):
    addr,body=m.elf_function(path,symbol);print('linked MIPS function: '+symbol)
    for i,w in enumerate(m.words(body)):
        pc=addr+4*i; text=m.disasm(pc,w).replace('$','').replace(', ',',');op,_,_,_,_,_,_=m.fields(w)
        # Keep unsupported hardware words distinguishable; scorer is heuristic only.
        if text.startswith(('cop','special_','op_','regimm_')):text=f'.word 0x{w:08x}'
        print(f'{pc:08x}:\t{w:08x}\t'+text)
def main():
    p=argparse.ArgumentParser(description=__doc__);sub=p.add_subparsers(dest='cmd',required=True);a=sub.add_parser('prepare');a.add_argument('--baserom',required=True);a.add_argument('--layout',required=True);a.add_argument('--source',type=Path,required=True);a.add_argument('--symbol',required=True);a.add_argument('--out',type=Path,required=True);a.add_argument('--g',type=int,default=0)
    a=sub.add_parser('compile');a.add_argument('config');a.add_argument('source');a.add_argument('output');a=sub.add_parser('dump');a.add_argument('symbol');a.add_argument('elf');a=p.parse_args()
    if a.cmd=='prepare':prepare(a)
    elif a.cmd=='compile':compile_variant(a.config,a.source,a.output)
    else:dump(a.symbol,a.elf)
if __name__=='__main__':main()

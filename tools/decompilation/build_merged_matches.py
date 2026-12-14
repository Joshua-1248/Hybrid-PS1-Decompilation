#!/usr/bin/env python3
"""Reproduce cumulative source-backed exact C/GTE matches with the R180 toolchain."""
import argparse,json,os,sys,tempfile
from pathlib import Path
T=Path(__file__).resolve().parent; P=T.parents[1]
sys.path.insert(0,str(T/'tools'))
import historical_psx_adapter as h
import hybrid_match as m

def main():
 p=argparse.ArgumentParser(description=__doc__)
 p.add_argument('--cc1',type=Path,required=True);p.add_argument('--baserom',type=Path,required=True);p.add_argument('--out',type=Path,required=True);a=p.parse_args()
 manifest=json.loads((P/'reference/matching_c/manifest.json').read_text())
 cc=h.authenticate(a.cc1); rt=m.Retail(a.baserom,P/manifest['runtime_layout']); out=a.out.resolve();out.mkdir(parents=True,exist_ok=True)
 if any(out.iterdir()):p.error('output directory must be empty')
 with tempfile.TemporaryDirectory() as d: pre=h.probe(cc,d)
 m.write_json(out/'preflight.json',pre)
 if not pre['passed']:return 2
 results=[]
 for v in manifest['new_matching_functions']:
  n=v['name']; src=P/v['source']; ld=P/v['linked_script']; r=rt.section(n); d=out/n;d.mkdir();i=d/'candidate.i';raw=d/'candidate.raw.s';proc=d/'candidate.s';obj=d/'candidate.o';elf=d/'candidate.elf'
  if h.sha(src)!=v['source_sha256']:raise ValueError('source hash changed: '+n)
  h.preprocess(src,i);h.command([*pre['runner'],cc,'-quiet',*v['compiler_flags'],i,'-o',raw]);h.command([sys.executable,T/'third_party/maspsx/maspsx.py','--force-stdin','--aspsx-version=2.86','-G'+str(v.get('maspsx_small_data',0))],data=raw.read_bytes(),out=proc)
  h.command([os.environ.get('CLANG','clang'),'--target=mipsel-none-elf','-march=mips1','-mabi=32','-mno-abicalls','-fno-pic','-c',proc,'-o',obj]);h.command([os.environ.get('LD_LLD','ld.lld'),'-m','elf32ltsmip','--entry='+n,'--no-undefined','-T',ld,obj,'-o',elf]);result=m.compare(rt,r,elf,n);m.write_json(d/'result.json',result);results.append(result);print(n,result['exact_bytes_at_address'])
 m.write_json(out/'summary.json',results);return 0 if all(v['exact_bytes_at_address'] for v in results) else 1
if __name__=='__main__':raise SystemExit(main())

#!/usr/bin/env python3
"""One authenticated preflight, then independent historical compile/assembly jobs."""
import argparse, concurrent.futures, json, os, sys, tempfile, subprocess
from pathlib import Path
import historical_psx_adapter as h
import hybrid_match as m
ROOT=Path(__file__).resolve().parents[1]
def main():
    p=argparse.ArgumentParser(description=__doc__); p.add_argument('--cc1',required=True,type=Path); p.add_argument('--baserom',required=True,type=Path); p.add_argument('--layout',required=True,type=Path); p.add_argument('--out',required=True,type=Path); p.add_argument('--jobs',type=int,default=4); p.add_argument('--single-profile',action='store_true'); a=p.parse_args()
    rt=m.Retail(a.baserom,a.layout); cc=h.authenticate(a.cc1); out=a.out.resolve(); out.mkdir(parents=True,exist_ok=True)
    if any(out.iterdir()): p.error('output directory must be empty')
    with tempfile.TemporaryDirectory() as t: pre=h.probe(cc,t)
    m.write_json(out/'preflight.json',pre)
    if not pre['passed']: return 1
    profiles={'O2':['-O2'],'O2_no_strength':['-O2','-fno-strength-reduce'],'O2_G0':['-O2','-G0']}
    if a.single_profile: profiles={'O2':['-O2']}
    def run(task):
        src,profile,flags,repeat=task; name=src.stem; r=rt.section(name); d=out/name/(profile+('_repeat' if repeat else '')); d.mkdir(parents=True,exist_ok=False); result={'function':name,'profile':profile,'flags':flags,'repeat':repeat,'source_sha256':h.sha(src),'cc1_sha256':h.sha(cc),'stage':'preprocess'}
        try:
            i=d/'candidate.i'; raw=d/'candidate.raw.s'; elf=d/'candidate.elf'; h.preprocess(src,i); result['preprocessed_sha256']=h.sha(i); result['stage']='historical cc1'; proc=subprocess.run([*pre['runner'],str(cc),'-quiet',*flags,str(i),'-o',str(raw)],capture_output=True,timeout=30); (d/'cc1.log').write_bytes(proc.stdout+proc.stderr); result['cc1_returncode']=proc.returncode
            if proc.returncode or not raw.exists(): raise RuntimeError('cc1 compilation failed')
            result['assembly_sha256']=h.sha(raw); result['stage']='assemble/link'; result.update(h.assemble_and_link(raw,elf,name,r['start'],g=0 if '-G0' in flags else 8,alias=h.aliases(src))); result['stage']='compare'; cmp=m.compare(rt,r,elf,name); m.write_json(d/'diff.json',cmp); result.update({k:v for k,v in cmp.items() if k not in ('mismatches','alignment')}); result['status']='exact' if cmp['exact_bytes_at_address'] else 'different'
        except Exception as e: result.update(status='failed',error=str(e))
        m.write_json(d/'result.json',result); return result
    base=ROOT/'candidates'; known=base/'auto_leaf_8006c8b8.c'; control=[run((known,'O2',profiles['O2'],False)),run((known,'O2',profiles['O2'],True))]; m.write_json(out/'controls.json',control)
    if not all(x['status']=='exact' for x in control) or control[0]['candidate_sha256']!=control[1]['candidate_sha256']: return 2
    sources=[base/(n+'.c') for n in ('auto_leaf_80027db4','stream_read_u8')]+sorted((ROOT/'c89_render_candidates').glob('*.c'))+sorted((ROOT/'target_candidates').glob('*.c'))
    tasks=[(s,n,f,False) for s in sources for n,f in profiles.items()]
    with concurrent.futures.ThreadPoolExecutor(max_workers=a.jobs) as pool: results=list(pool.map(run,tasks))
    repeats=[run((next(s for s in sources if s.stem==r['function']),r['profile'],r['flags'],True)) for r in results if r['status']=='exact']
    m.write_json(out/'summary.json',{'scope':'historical candidate testing, no automatic promotions','controls':control,'results':results,'exact_repeats':repeats}); return 0
if __name__=='__main__': raise SystemExit(main())

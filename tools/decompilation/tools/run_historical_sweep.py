#!/usr/bin/env python3
"""Preflight, exact positive control, then historical compiler candidate sweeps."""
import argparse,json,os,sys,tempfile
from pathlib import Path
import hybrid_match as m
import historical_psx_adapter as h
ROOT=Path(__file__).resolve().parents[1]

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--cc1',required=True,type=Path); p.add_argument('--baserom',required=True,type=Path); p.add_argument('--layout',required=True,type=Path); p.add_argument('--out',required=True,type=Path); p.add_argument('--jobs',type=int,default=2); p.add_argument('--timeout',type=int,default=90); p.add_argument('--controls-only',action='store_true'); a=p.parse_args()
    rt=m.Retail(a.baserom,a.layout); cc=h.authenticate(a.cc1); os.environ['HYBRID_CC1']=str(cc)
    out=a.out.resolve(); out.mkdir(parents=True,exist_ok=True)
    if any(out.iterdir()): p.error('output directory must be empty')
    with tempfile.TemporaryDirectory() as t: pre=h.probe(cc,t)
    m.write_json(out/'preflight.json',pre)
    if not pre['passed']:
        print('Historical cc1 execution failed. No candidate compilation attempted.',file=sys.stderr); return 1
    matrix=ROOT/'tools/historical_matrix.json'
    records=[]
    def sweep(name,src):
        result=m.run_matrix(rt,rt.section(name),src,name,matrix,out/name,a.jobs,a.timeout)
        record={k:result[k] for k in ('target','profiles','status_counts','distinct_compiled_byte_sequences','exact_repeats')}
        records.append(record); m.write_json(out/'sweep_summary.json',{'results':records,'scope':'Candidate evidence only, no automatic promotions.'}); print(json.dumps(record,indent=2),flush=True)
        return result
    known='auto_leaf_8006c8b8'; result=sweep(known,ROOT/'candidates'/f'{known}.c')
    if not any(x['passed'] for x in result['exact_repeats']):
        print('No reproducible exact control. Stopping before unmatched functions.',file=sys.stderr); return 2
    for name in ('auto_leaf_80027db4','stream_read_u8'):
        sweep(name,ROOT/'candidates'/f'{name}.c')
    if not a.controls_only:
        for name in ('auto_func_800448cc','auto_leaf_80057144','auto_leaf_80059084'):
            sweep(name,ROOT/'candidates'/f'{name}.c')
        for src in sorted((ROOT/'target_candidates').glob('*.c')): sweep(src.stem,src)
    return 0
if __name__=='__main__': raise SystemExit(main())

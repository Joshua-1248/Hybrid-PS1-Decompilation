#!/usr/bin/env python3
"""Audit address-site availability only; not instruction bytes or a compiler match."""
import argparse, csv, json, re
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--inventory',type=Path,required=True);p.add_argument('--out',type=Path,required=True);a=p.parse_args()
    sites=set()
    for f in sorted((ROOT/'new/generated').glob('micro_[0-3].c')):
        sites.update(int(x,16) for x in re.findall(r'\bAT\((0x[0-9a-f]+)u\)',f.read_text()))
    out=[]
    for r in csv.DictReader(a.inventory.open()):
        start,end=int(r['start'],16),int(r['end'],16);missing=[i for i in range(start,end,4) if i not in sites];ranges=[]
        for i in missing:
            if ranges and ranges[-1][1]==i:ranges[-1][1]=i+4
            else:ranges.append([i,i+4])
        out.append(dict(start=r['start'],end=r['end'],name=r['name'],staged=bool(r['staged_draft']),instruction_sites=(end-start)//4,retained_sites=(end-start)//4-len(missing),missing_sites=len(missing),missing_ranges=[[f'0x{x:08X}',f'0x{y:08X}'] for x,y in ranges]))
    a.out.write_text(json.dumps({'scope':'AT markers in retained optional micro source only, not original EXE bytes or full AOT availability','ranges':out},indent=2)+'\n')
    for r in out:
        if not r['staged']:print(f"{r['start']} {r['retained_sites']}/{r['instruction_sites']} sites, {r['missing_sites']} missing: {r['name']}")
if __name__=='__main__':main()

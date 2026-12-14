#!/usr/bin/env python3
"""Inventory control-transfer and GTE sites in the two remaining graphics ranges.
Requires privately supplied hash-pinned JP executable. No original bytes emitted.
This is a static planning aid, not a C reconstruction or control-flow proof.
"""
import argparse,csv,hashlib,json,struct
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
SHA='968f3ed561728c4212b44a3593fcf4d5331f9858a6a482e78ba8581bb5b32401'
BASE=0x80010000
RANGES=[(0x8002a304,0x8002b32c),(0x80030224,0x8003207c)]
def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('--baserom',type=Path,required=True);p.add_argument('--out',type=Path,required=True);a=p.parse_args();data=a.baserom.read_bytes()
 if hashlib.sha256(data).hexdigest()!=SHA:raise SystemExit('Unexpected JP executable hash')
 labels={int(r['start'],16):r['name'] for r in csv.DictReader((ROOT/'reference/jp_layout.csv').open())}
 results=[]
 for lo,hi in RANGES:
  calls=[];branches=[];jumps=[];indirect=[];gte={};targets=set()
  for addr in range(lo,hi,4):
   w=struct.unpack_from('<I',data,2048+addr-BASE)[0];op=w>>26;s=(w>>21)&31;f=w&63;imm=w&65535
   if op in (2,3):
    dst=((addr+4)&0xf0000000)|((w&0x3ffffff)<<2);row={'site':hex(addr),'target':hex(dst),'target_name':labels.get(dst),'internal':lo<=dst<hi};(calls if op==3 else jumps).append(row);targets.add(dst)
   elif op in (1,4,5,6,7):
    dst=addr+4+4*(imm if imm<32768 else imm-65536);branches.append({'site':hex(addr),'target':hex(dst),'internal':lo<=dst<hi});targets.add(dst)
   elif op==0 and f in (8,9):indirect.append({'site':hex(addr),'source_register':s,'link':f==9,'return':s==31 and f==8})
   elif op==18 and s>=16:gte.setdefault(hex(w&0x1ffffff),[]).append(hex(addr))
  results.append({'start':hex(lo),'end':hex(hi),'name':labels[lo],'instructions':(hi-lo)//4,'direct_calls':calls,'conditional_branches':branches,'direct_jumps':jumps,'indirect_transfers':indirect,'gte_commands':gte,'distinct_internal_direct_targets':len({t for t in targets if lo<=t<hi})})
 a.out.parent.mkdir(parents=True,exist_ok=True);a.out.write_text(json.dumps({'retail_sha256':SHA,'ranges':results,'scope':'Static transfer sites only. No jump-table resolution or reconstructed C.'},indent=2)+'\n')
 for r in results:print(f'{r["name"]}: {r["instructions"]} instructions, {len(r["direct_calls"])} direct calls, {len(r["conditional_branches"])} conditional branches, {len(r["direct_jumps"])} direct jumps, {len(r["indirect_transfers"])} indirect transfers, {sum(map(len,r["gte_commands"].values()))} GTE commands')
if __name__=='__main__':main()

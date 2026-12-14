#!/usr/bin/env python3
"""Authenticate privately supplied PS-X EXEs and regenerate/audit all known JP code sites.
Does not redistribute executable bytes or claim historical compiler matches."""
import argparse,csv,hashlib,json,re,struct,subprocess,sys
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
EXPECTED={'jp_main':'968f3ed561728c4212b44a3593fcf4d5331f9858a6a482e78ba8581bb5b32401','eu_main':'1ed9da06062c19fdc9decfc1915542b428ae865125c273219c323eaea381188d','jp_boot':'b909e1b1edf50800a5d0f7e117d85f44f34a2be6b45fc8aebec41e3d672fa6a6','eu_boot':'4433984ddc82bb1aba3f01e56f34215affd37af255055b6e303b484e5317eb59'}
def digest(b):return hashlib.sha256(b).hexdigest()
def main():
 p=argparse.ArgumentParser(description=__doc__)
 for k in EXPECTED:p.add_argument('--'+k.replace('_','-'),type=Path,required=True)
 p.add_argument('--out',type=Path,default=ROOT/'reports/r99_retail_recovery.json');a=p.parse_args()
 exes={}
 for k,expected in EXPECTED.items():
  path=getattr(a,k);b=path.read_bytes();actual=digest(b)
  if actual!=expected or b[:8]!=b'PS-X EXE':raise SystemExit(f'{k}: unexpected executable')
  pc,gp,base,size=struct.unpack_from('<4I',b,16)
  if len(b)!=2048+size:raise SystemExit(f'{k}: payload size mismatch')
  exes[k]={'filename':path.name,'sha256':actual,'bytes':len(b),'entry':hex(pc),'header_gp':hex(gp),'load_address':hex(base),'payload_bytes':size}
 jp=a.jp_main.read_bytes();base=0x80010000
 def region(start,end):return jp[2048+start-base:2048+end-base]
 inventory=list(csv.DictReader((ROOT/'reports/R98_decomp_inventory/unmatched_asm.csv').open()))
 for r in inventory:
  start,end=int(r['start'],16),int(r['end'],16)
  if digest(region(start,end))!=r['retail_sha256']:raise SystemExit(f'ASM range mismatch: {r["start"]}')
 subprocess.run([sys.executable,str(ROOT/'tools/generate.py'),str(a.jp_main.resolve())],cwd=ROOT,check=True)
 subprocess.run([sys.executable,str(ROOT/'new/generate_bootstrap.py'),str(a.jp_boot.resolve()),str(ROOT/'build/bootstrap/boot_aot.c')],cwd=ROOT,check=True)
 sites=set()
 for f in (ROOT/'build/generated').glob('block_*.c'):sites.update(int(x,16) for x in re.findall(r'AT\((0x[0-9a-f]+)u\)',f.read_text()))
 expected_sites={i for r in csv.DictReader((ROOT/'reference/jp_layout.csv').open()) if r['kind'] in ('asm','c') for i in range(int(r['start'],16),int(r['end'],16),4)}
 if sites!=expected_sites:raise SystemExit('Generated code site mismatch')
 previous=json.loads((ROOT/'reports/R98_decomp_inventory/retained_site_coverage.json').read_text())['ranges'];graphics=[]
 for r in previous:
  if r['staged']:continue
  start,end=int(r['start'],16),int(r['end'],16);n=sum(i in sites for i in range(start,end,4))
  graphics.append({'start':r['start'],'name':r['name'],'end':r['end'],'previous_sites':r['retained_sites'],'recovered_sites':n-r['retained_sites'],'current_sites':n,'expected_sites':r['instruction_sites'],'retail_sha256':digest(region(start,end))})
 table=list(struct.unpack('<14I',region(0x80011d20,0x80011d58)))
 report={'exes':exes,'verified_asm_ranges':len(inventory),'verified_asm_bytes':sum(int(r['bytes']) for r in inventory),'generated_instruction_sites':len(sites),'expected_instruction_sites':len(expected_sites),'newly_recovered_graphics_sites':sum(r['recovered_sites'] for r in graphics),'graphics':graphics,'jp_ecd_selector_targets':[hex(x) for x in table],'jp_ecd_selector_14_15_fallback':'0x8002f6d0','generation':json.loads((ROOT/'reports/generation.json').read_text()),'scope':'Retail authentication and static C lowering coverage only. No EU function-address equivalence, no newly matched historical C, no gameplay or production rebuild claim.'}
 a.out.parent.mkdir(parents=True,exist_ok=True);a.out.write_text(json.dumps(report,indent=2)+'\n');print(f'{len(inventory)} ASM hashes and {len(sites)} code sites verified; {report["newly_recovered_graphics_sites"]} graphics sites recovered.')
if __name__=='__main__':main()

#!/usr/bin/env python3
"""Exercise the actual post-assembly bridge, and fail closed if cc1 cannot run."""
import argparse,json,os,struct,subprocess,sys,tempfile
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]; sys.path.insert(0,str(ROOT/'tools'))
import historical_psx_adapter as h
import hybrid_match as m
p=argparse.ArgumentParser(); p.add_argument('--cc1',required=True,type=Path); p.add_argument('--baserom',required=True,type=Path); p.add_argument('--layout',required=True,type=Path); p.add_argument('--out',required=True,type=Path); a=p.parse_args()
rt=m.Retail(a.baserom,a.layout); checks=[]
def check(name,ok):
    if not ok: raise AssertionError(name)
    checks.append(name); print('PASS',name,flush=True)
def rejects(name,fn):
    try: fn()
    except (ValueError,RuntimeError,OSError): check(name,True)
    else: check(name,False)
with tempfile.TemporaryDirectory() as t:
    d=Path(t); cc=h.authenticate(a.cc1); check('historical compiler SHA authenticated',h.sha(cc)==h.CC1_SHA)
    bad=d/'wrong_cc1'; bad.write_bytes(b'not the compiler'); rejects('wrong compiler refused',lambda:h.authenticate(bad))
    pre=h.probe(cc,d/'preflight'); check('preflight evidence records attempts',bool(pre['attempts']))
    name='auto_leaf_8006c8b8'; r=rt.section(name)
    fixture=ROOT/'fixtures/control.s'; elf=d/'control.elf'
    meta=h.assemble_and_link(fixture,elf,name,r['start']); cmp=m.compare(rt,r,elf,name)
    check('real MASPSX + assembler + link, control has exact retail bytes',cmp['exact_bytes_at_address'] and meta['function_size']==8)
    e2=d/'control2.elf'; h.assemble_and_link(fixture,e2,name,r['start']); check('independent assembly replay reproduces bytes',m.elf_function(elf,name)==m.elf_function(e2,name))
    wrong=d/'wrong.elf'; h.assemble_and_link(fixture,wrong,name,r['start']+4); check('same instruction bytes at wrong address rejected',not m.compare(rt,r,wrong,name)['exact_bytes_at_address'])
    rejects('existing output refused',lambda:h.assemble_and_link(fixture,elf,name,r['start']))
    rejects('invalid target symbol refused',lambda:h.assemble_and_link(fixture,d/'invalid.elf','bad;name',r['start']))
    rejects('unaligned address refused',lambda:h.assemble_and_link(fixture,d/'invalid.elf',name,r['start']+1))
    rejects('target alias override refused',lambda:h.assemble_and_link(fixture,d/'invalid.elf',name,r['start'],alias={name:r['start']}))
    call=d/'call.s'; call.write_text('''\t.text\n\t.align 2\n\t.globl test_call\n\t.ent test_call\ntest_call:\n\t.set noreorder\n\tjal extcallee\n\tnop\n\tjr $ra\n\tnop\n\t.set reorder\n\t.end test_call\n''')
    addr=0x80030000; dest=0x80064090; e=d/'call.elf'; h.assemble_and_link(call,e,'test_call',addr,alias={'extcallee':dest}); value,body=m.elf_function(e,'test_call')
    check('explicit external relocation resolved to supplied retail address',value==addr and struct.unpack_from('<I',body)[0]==0x0c000000|((dest>>2)&0x03ffffff))
    rejects('unresolved external relocation refused',lambda:h.assemble_and_link(call,d/'missing.elf','test_call',addr))
    check('failed link emits no final ELF',not (d/'missing.elf').exists())
    for source in sorted((ROOT/'candidates').glob('*.c')):
        output=d/(source.stem+'.i'); h.preprocess(source,output); check('freestanding preprocessing '+source.name,output.stat().st_size>0 and '#include' not in output.read_text())
    if not pre['passed']:
        e=d/'blocked.elf'; proc=subprocess.run([sys.executable,str(ROOT/'tools/historical_psx_adapter.py'),'--cc1',str(cc),'--source',str(ROOT/'candidates'/f'{name}.c'),'--elf',str(e),'--symbol',name,'--address',hex(r['start']),'--','-O2'],capture_output=True,text=True)
        pr=json.loads(e.with_suffix('.provenance.json').read_text()); check('blocked historical compile produces no fallback ELF',proc.returncode!=0 and not e.exists() and pr['stage']=='preflight' and not pr['preflight']['passed'])
    else:
        e=d/'historical.elf'; proc=subprocess.run([sys.executable,str(ROOT/'tools/historical_psx_adapter.py'),'--cc1',str(cc),'--source',str(ROOT/'candidates'/f'{name}.c'),'--elf',str(e),'--symbol',name,'--address',hex(r['start']),'--','-O2','-fomit-frame-pointer'],capture_output=True,text=True)
        check('actual historical compiler control',proc.returncode==0 and m.compare(rt,r,e,name)['exact_bytes_at_address'])
    result=dict(checks=checks,passed=len(checks),historical_cc1_executed=pre['passed'],preflight=pre,assembly_control=meta,assembly_control_exact=cmp['exact_bytes_at_address'],scope='Synthetic assembly control only unless historical_cc1_executed is true. No new C promotions.')
    a.out.parent.mkdir(parents=True,exist_ok=True); a.out.write_text(json.dumps(result,indent=2)+'\n')

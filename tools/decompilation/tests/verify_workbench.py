#!/usr/bin/env python3
"""Integration checks on privately supplied retail EXEs and R173 reference source."""
import argparse
import csv
import json
from pathlib import Path
import shutil
import struct
import subprocess
import sys
import tempfile

ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/'tools'))
import hybrid_match as m

p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--project',required=True,type=Path); p.add_argument('--baserom',required=True,type=Path); p.add_argument('--european',required=True,type=Path); p.add_argument('--out',required=True,type=Path)
a=p.parse_args(); project=a.project.resolve(); layout=project/'reference/jp_layout.csv'; rt=m.Retail(a.baserom,layout)
checks=[]
def check(name,value):
    if not value: raise AssertionError(name)
    checks.append(name); print('PASS',name,flush=True)
def rejects(name,fn):
    try: fn()
    except (ValueError,OSError,struct.error): check(name,True)
    else: check(name,False)

with tempfile.TemporaryDirectory() as temp:
    d=Path(temp); manifest=project/'reports/r159_decomp_inventory/unmatched_asm.csv'
    bad=d/'bad.exe'; b=bytearray(a.baserom.read_bytes()); b[-1]^=1; bad.write_bytes(b)
    rejects('modified JP retail refused',lambda:m.Retail(bad,layout))
    badlayout=d/'layout.csv'; badlayout.write_text(layout.read_text().replace('0x80010000,','0x80010004,',1))
    rejects('layout gap refused',lambda:m.Retail(a.baserom,badlayout))
    rejects('non-entry address refused',lambda:rt.section('0x8006c8bc'))
    check('branch sign extension',m.target(0x80010010,0x1000fffe)==0x8001000c)
    check('JAL region target',m.target(0x80010000,0x0c017d75)==0x8005f5d4)
    check('return decode',m.disasm(0,0x03e00008)=='jr $ra')
    check('GTE register move decode',m.mnemonic(0x48840000)=='mtc2')
    q=m.inventory(rt,d/'queue',manifest)
    check('layout inventory exact totals',q['unmatched_ranges']==256 and q['unmatched_bytes']==229364 and q['bytes']['c']==229424 and q['staged_ranges']==26 and q['staged_bytes']==34324)
    rows=list(csv.DictReader((d/'queue/queue.csv').open()))
    check('hardware stack-switch family classified separately',all(r['review_lane']=='hardware_or_shared_review' and 'explicit_stack_switch' in r['review_flags'] for r in rows if 0x8009d734<=int(r['start'],16)<0x8009d934) and sum(0x8009d734<=int(r['start'],16)<0x8009d934 for r in rows)==8)
    wrapper=m.inspect(rt,rt.section('auto_func_8009d734'))
    check('direct call and delay slot evidence',wrapper['outgoing'][0]['target']=='0x8005f5d4' and '[delay] nop' in wrapper['disassembly'][7])
    check('five direct wrapper call sites',len(wrapper['incoming'])==5)
    cross=m.crossbuild(rt,a.european,d/'crossbuild')
    check('EU inventory all ranges',sum(cross['status_counts'].values())==256 and cross['ranges']==256)
    check('crossbuild expected counts',cross['status_counts']=={'unique_shape':97,'no_full_range_match':50,'unique_exact':97,'multiple_shape':12})
    rejects('JP image refused as EU',lambda:m.crossbuild(rt,a.baserom,d/'invalid_eu'))
    eu=a.european.read_bytes()[2048:]; crossrows=list(csv.DictReader((d/'crossbuild/crossbuild.csv').open()))
    # Independent direct slice verification of all reported exact and shape hits.
    count=0
    for row in crossrows:
        jp=rt.bytes(rt.section(row['jp_start']))
        for hit in filter(None,row['exact_eu_addresses'].split(';')):
            pos=int(hit,16)-m.BASE; assert pos%4==0 and eu[pos:pos+len(jp)]==jp; count+=1
        for hit in filter(None,row['shape_only_eu_addresses'].split(';')):
            pos=int(hit,16)-m.BASE; b=eu[pos:pos+len(jp)]; assert pos%4==0 and b!=jp and list(map(m.shape_word,m.words(b)))==list(map(m.shape_word,m.words(jp))); count+=1
    check('every reported crossbuild hit independently slice-checked',count>194)
    source=project/'reference/auto_leaf_8006c8b8.c'; r=rt.section('auto_leaf_8006c8b8'); matrix=ROOT/'tools/clang_diagnostic_matrix.json'
    positive=m.run_matrix(rt,r,source,r['name'],matrix,d/'positive',4,30)
    check('eight-profile actual compiler sweep',positive['status_counts']=={'different':2,'exact':6})
    check('six exact candidates reproduced from fresh workspaces',len(positive['exact_repeats'])==6 and all(x['passed'] for x in positive['exact_repeats']))
    elf=d/'positive/O2/candidate.elf'; c=m.compare(rt,r,elf,r['name']); check('exact length bytes and correct linked address',c['exact_bytes_at_address'] and c['candidate_bytes']==8)
    rejects('relocatable object refused',lambda:m.elf_function(d/'positive/O2/candidate.o',r['name']))
    rejects('missing symbol refused',lambda:m.elf_function(elf,'does_not_exist'))
    trunc=d/'truncated.elf'; trunc.write_bytes(elf.read_bytes()[:52]); rejects('truncated ELF refused',lambda:m.elf_function(trunc,r['name']))
    wrong=d/'wrong.elf'; subprocess.run([sys.executable,str(ROOT/'tools/clang_mips_adapter.py'),'--source',str(source),'--elf',str(wrong),'--symbol',r['name'],'--address','0x8006c8c0','--','-O2','-fomit-frame-pointer'],check=True,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
    c=m.compare(rt,r,wrong,r['name']); check('identical bytes at wrong address rejected',not c['exact_bytes_at_address'] and not c['address_correct'] and c['expected_sha256']==c['candidate_sha256'])
    badcode=d/'badcode.elf'; blob=bytearray(elf.read_bytes()); value,body=m.elf_function(elf,r['name']); phoff=struct.unpack_from('<I',blob,28)[0]; phnum=struct.unpack_from('<H',blob,44)[0]
    for i in range(phnum):
        t,off,v,pa,sz,ms,fl,al=struct.unpack_from('<8I',blob,phoff+32*i)
        if t==1 and fl&1 and v<=value< v+sz: blob[off+value-v+4]^=1; break
    badcode.write_bytes(blob); c=m.compare(rt,r,badcode,r['name']); check('one-word mismatch rejected and reported',not c['exact_bytes_at_address'] and c['positional_word_distance']==1 and c['mismatches'][0]['offset']=='0x00000004')
    r2=rt.section('auto_leaf_80027db4'); negative=m.run_matrix(rt,r2,project/'reference/auto_leaf_80027db4.c',r2['name'],matrix,d/'negative',4,30)
    check('second historical C function modern compiler mismatch retained',negative['status_counts']=={'different':8} and not negative['exact_repeats'])
    check('ranked closest nonmatching output',negative['ranked'][0]['aligned_edit_word_count']==6)
    alt=d/'alt.c'; alt.write_text('void auto_leaf_8006c8b8(void) { volatile int x=42; (void)x; }\n')
    tiny=d/'matrix.json'; conf=json.loads(matrix.read_text()); conf['profiles']=[next(x for x in conf['profiles'] if x['name']=='O2')]; tiny.write_text(json.dumps(conf))
    variants=m.sweep_set(rt,r,[source,alt],r['name'],tiny,d/'variants',2,30)
    check('multi-source search ranks exact ahead of altered implementation',variants['profiles']==2 and variants['ranked'][0]['variant']=='variant_000' and variants['ranked'][0]['status']=='exact' and variants['ranked'][1]['status']=='different')
    rejects('output preservation refuses nonempty sweep dir',lambda:m.run_matrix(rt,r,source,r['name'],matrix,d/'positive',2,30))
    # Test failed compiler and timeout reporting with trusted local synthetic commands.
    fake=d/'fail.json'; fake.write_text(json.dumps(dict(command=['{python}','-c','raise SystemExit(3)'],profiles=[dict(name='failure',flags=[])])))
    f=m.run_matrix(rt,r,source,r['name'],fake,d/'fail',1,2); check('compiler error recorded',f['status_counts']=={'compile_or_link_failed':1})
    fake=d/'timeout.json'; fake.write_text(json.dumps(dict(command=['{python}','-c','import time; time.sleep(20)'],profiles=[dict(name='timeout',flags=[])])))
    f=m.run_matrix(rt,r,source,r['name'],fake,d/'timeout',1,1); check('timeout recorded',f['status_counts']=={'error':1})
    # Strip path-specific commands and raw instruction diffs from distributable summary.
    report=dict(checks=checks,passed=len(checks),queue=q,crossbuild=cross,positive={k:v for k,v in positive.items() if k!='ranked'},negative={k:v for k,v in negative.items() if k!='ranked'},variant_profiles=variants['profiles'],variant_distinct_outputs=variants['distinct_compiled_byte_sequences'],compiler=subprocess.check_output(['clang','--version'],text=True).splitlines()[0],linker=subprocess.check_output(['ld.lld','--version'],text=True).strip(),scope='Tool integration tests only; no new historical matching-C promotions, no retail images included.')
    m.write_json(a.out,report)
print(f'{len(checks)} checks passed')

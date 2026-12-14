#!/usr/bin/env python3
"""Validate source-backed additions without altering the retail or PC build."""
import csv, hashlib, json
from pathlib import Path
P=Path(__file__).resolve().parents[2]
M=json.loads((P/'reference/matching_c/manifest.json').read_text())
def read(p):
    with (P/p).open(newline='') as f: return list(csv.DictReader(f))
a=read(M['runtime_layout']); b=read(M['decompilation_layout'])
assert len(a)==len(b)
expected={v['name']:v for v in M['new_matching_functions']}
changed=set()
for x,y in zip(a,b):
    assert (x['start'],x['end'],x['name'])==(y['start'],y['end'],y['name'])
    if x['kind']!=y['kind']:
        n=x['name']; v=expected[n]; changed.add(n)
        assert x['kind']=='asm' and y['kind']=='c'
        assert int(x['end'],16)-int(x['start'],16)==v['bytes']
        assert hashlib.sha256((P/v['source']).read_bytes()).hexdigest()==v['source_sha256']
        report=json.loads((P/v['report']).read_text())
        assert report['exact_bytes_at_address'] and report['address_correct']
        assert report['source_sha256']==v['source_sha256']
        assert report['candidate_sha256']==report['expected_sha256']==v['retail_sha256']
        assert (P/v['linked_script']).is_file()
assert changed==set(expected)
assert sum(v['bytes'] for v in expected.values())==M['merged_inventory']['c_bytes']-M['baseline']['c_bytes']
for key,kind in [('c_bytes','c'),('asm_bytes','asm')]:
    assert sum(int(r['end'],16)-int(r['start'],16) for r in b if r['kind']==kind)==M['merged_inventory'][key]
print(f"PASS: {len(expected)} source-backed matches, {sum(v['bytes'] for v in expected.values())} bytes, consistent layout. This check verifies source hashes and archived reports only.")

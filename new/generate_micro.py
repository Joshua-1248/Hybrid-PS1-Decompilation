#!/usr/bin/env python3
"""Build optional native-optimized copies, never rewrite retail/reference/AOT sources."""
from pathlib import Path
import csv,re,hashlib
root=Path(__file__).resolve().parents[1]
out=root/'new/generated';out.mkdir(exist_ok=True)
hot={int(line.split()[0],16) for line in (root/'new/profile_hot.txt').read_text().splitlines() if line and not line.startswith('#')}
# Renderer setup, entity models, room geometry, ordering and draw traversal.
ranges=[(0x8002b32c,0x8003207c),(0x80065980,0x800660b8)]
blocks={}
for path in sorted((root/'build/generated').glob('block_*.c')):
    src=path.read_text()
    matches=list(re.finditer(r'^case (0x[0-9a-f]+)u:\{\n|^default:',src,re.M))
    for i,m in enumerate(matches[:-1]):
        if not m.group(1):continue
        addr=int(m.group(1),16)
        if addr in hot or any(a<=addr<b for a,b in ranges):
            blocks[addr]=src[m.start():matches[i+1].start()]
if not blocks:raise SystemExit('Generate original AOT source first')
# Keep groups small enough for quick native compilation; preserve every AT,
# branch delay, option check and original call boundary.
items=sorted(blocks.items()); parts=[items[i::4] for i in range(4)]
for i,part in enumerate(parts):
    (out/f'micro_{i}.c').write_text('#include "micro_ops.h"\n#include <limits.h>\n'+f'int micro_group_{i}(H*h){{switch(h->pc){{\n'+''.join(b for a,b in part).replace('return;','return 1;')+'default:return 0;}}\n')
# The AT macro itself returns void on a fault/budget; use equivalent int form.
    p=out/f'micro_{i}.c';s=p.read_text().replace('#include <limits.h>','#include <limits.h>\n#undef AT\n#define AT(a) do { h->at=(a); if(h->stopped || h->steps>=h->limit) { if(!h->stopped) stop(h,"instruction budget",h->at); return 1; } } while(0)');p.write_text(s)
bitmap=[0]*(0x200000//128)
for r in csv.DictReader((root/'reference/jp_layout.csv').open()):
    if r['kind'] in ('asm','c'):
        for a in range(int(r['start'],16)-0x80000000,int(r['end'],16)-0x80000000,4):
            bitmap[a>>7]|=1<<((a>>2)&31)
# Exact group routing: use a two-level byte table instead of a large switch.
# 256 guest words per page; page zero is shared by all absent pages.
base=items[0][0]&~1023
end=(items[-1][0]&~1023)+1024
pages={}
for i,part in enumerate(parts):
    for a,b in part:
        page=(a-base)>>10
        pages.setdefault(page,{})[(a>>2)&255]=i+1
assert len(pages)<256
s=['#include "micro_dispatch.h"\n']+[f'int micro_group_{i}(H*);\n' for i in range(4)]
s+=['const uint32_t micro_code_words[RAM_SIZE/128]={\n']+[f'[{i}]=0x{v:08x}u,\n' for i,v in enumerate(bitmap) if v]+['};\n']
s += [f'static const uint8_t micro_pages[{(end-base)//1024}]={{\n']+[f'[{p}]={i},\n' for i,p in enumerate(sorted(pages),1)]+['};\n']
s += [f'static const uint8_t micro_routes[{len(pages)+1}][256]={{\n']
for i,p in enumerate(sorted(pages),1):
    s += [f'[{i}]={{'+','.join(f'[{k}]={v}' for k,v in sorted(pages[p].items()))+'},\n']
s += ['};\n',f'int micro_dispatch(H*h){{uint32_t off=h->pc-0x{base:08x}u;\n',f'if((off&3u)||off>=0x{end-base:x}u)return 0;\n',
      'switch(micro_routes[micro_pages[off>>10]][(off>>2)&255u]){\n']
for i in range(4):s += [f'case {i+1}:return micro_group_{i}(h);\n']
s += ['default:return 0;}}\n'];(out/'micro_dispatch.c').write_text(''.join(s))
(out/'stamp').write_text(f'{len(items)} optimized block entries\n');print(f'{len(items)} optimized block entries, {sum(a in hot for a,b in items)} profiled entries, {len(pages)} populated dispatch pages')

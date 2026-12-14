#!/usr/bin/env python3
"""Merge user-owned extracted Japanese and European retail files, preserving both ENC and MUF variants."""
import argparse
from pathlib import Path
import shutil

p=argparse.ArgumentParser(description=__doc__)
p.add_argument('japan', type=Path)
p.add_argument('europe', type=Path)
p.add_argument('destination', type=Path)
a=p.parse_args()
for root in (a.japan,a.europe):
    if not (root/'ENDGAME'/'CREDITS.ENC').is_file():
        p.error(f'{root}: expected extracted disc root (contains ENDGAME/CREDITS.ENC)')
if a.destination.resolve() in (a.japan.resolve(),a.europe.resolve()):
    p.error('use a separate destination, not either input tree')
# Preflight all collisions before changing anything.
plan={}
for f in a.japan.rglob('*'):
    if f.is_file(): plan[f.relative_to(a.japan)]=f
for f in a.europe.rglob('*'):
    if not f.is_file() or f.suffix.upper()!='.ENC': continue
    rel=f.relative_to(a.europe)
    if rel in plan and plan[rel].read_bytes()!=f.read_bytes():
        backup=rel.with_name('O'+rel.name)
        if backup in plan: p.error(f'backup collision: {backup}')
        plan[backup]=plan[rel]
    plan[rel]=f
# Preserve regional MUFs in ISO-compatible, same-length alternate names.
# Original Japanese files always retain their original names. Only the audited
# menu/font paths are selected by the runtime; level MUFs are archived here for
# future record-level localization.
for f in a.europe.rglob('*.MUF'):
    rel=f.relative_to(a.europe)
    if rel not in plan or plan[rel].read_bytes()==f.read_bytes(): continue
    alias=rel.with_name('E'+rel.name[1:])
    if alias in plan: p.error(f'MUF alias collision: {alias}')
    plan[alias]=f
# Same-name regional full-screen menu artwork.
rel=Path('FRONT/PASENTER.TIM')
if (a.europe/rel).is_file() and rel in plan and (a.europe/rel).read_bytes()!=plan[rel].read_bytes():
    alias=rel.with_name('E'+rel.name[1:])
    if alias in plan: p.error(f'TIM alias collision: {alias}')
    plan[alias]=a.europe/rel
for rel,src in plan.items():
    dst=a.destination/rel
    if dst.exists() and (not dst.is_file() or dst.read_bytes()!=src.read_bytes()):
        original=a.japan/rel
        if not (original.is_file() and dst.is_file() and dst.read_bytes()==original.read_bytes() and rel.with_name('O'+rel.name) in plan):
            p.error(f'will not overwrite unrelated existing asset: {dst}')
for rel,src in sorted(plan.items(),key=lambda x:not x[0].name.startswith('O')):
    dst=a.destination/rel
    dst.parent.mkdir(parents=True,exist_ok=True)
    if not dst.exists() or dst.read_bytes()!=src.read_bytes(): shutil.copyfile(src,dst)
print(f'Prepared {len(plan)} files; Japanese assets preserved, English ENC conflicts backed up with O prefix; regional MUFs preserved with E aliases.')

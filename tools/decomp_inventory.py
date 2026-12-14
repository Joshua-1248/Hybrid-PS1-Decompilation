#!/usr/bin/env python3
"""Audit historical layout and stage coverage, without promoting any C."""
import argparse
import collections
import csv
import hashlib
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
EXE_SHA = '968f3ed561728c4212b44a3593fcf4d5331f9858a6a482e78ba8581bb5b32401'
BASE, END = 0x80010000, 0x800DA800
STAGED = {
    0x80030224: 'room_renderer_80030224.c',
    0x8002a304: 'model_renderer_8002a304.c',
    0x8002a0fc: 'model_file_load_8002a0fc.c',
    0x8003213c: 'room_flat_subdivision_8003213c.c',
    0x80032610: 'room_textured_subdivision_80032610.c',
    0x80029d6c: 'gte_nclip_positive_80029d6c.c',
    0x8002b32c: 'ecd_primitive_8002b32c.c',
    0x8002bae4: 'ecd_billboard_8002bae4.c',
    0x8002bfc0: 'ecd_radial_8002bfc0.c',
    0x8002c768: 'ecd_geometry_8002c768.c',
    0x8002cd68: 'ecd_subdivided_geometry_8002cd68.c',
    0x8002d454: 'ecd_wireframe_8002d454.c',
    0x8002d760: 'ecd_vertical_8002d760.c',
    0x8002dc44: 'model_render_setup_8002dc44.c',
    0x8002e0ac: 'ecd_render_model_8002e0ac.c',
    0x8002e584: 'world_debug_label_8002e584.c',
    0x8002e664: 'world_line_8002e664.c',
    0x8002e88c: 'overlay_geometry_8002e88c.c',
    0x8002ef20: 'ecd_dispatch_8002ef20.c',
    0x8002f7f4: 'room_render_gte_setup_8002f7f4.c',
    0x8002fa1c: 'project_f4_marker_8002fa1c.c',
    0x8002fb88: 'project_line_f2_8002fb88.c',
    0x8002fd7c: 'screen_clipped_ft4_8002fd7c.c',
    0x8003207c: 'room_emit_black_quad_8003207c.c',
    0x8003abbc: 'quad_edge_predicates.c',
    0x8005defc: 'quad_edge_predicates.c',
}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--baserom', type=Path, required=True)
    parser.add_argument('--out', type=Path, required=True)
    args = parser.parse_args()
    data = args.baserom.read_bytes()
    if len(data) != END - BASE + 2048 or hashlib.sha256(data).hexdigest() != EXE_SHA:
        raise SystemExit('Wrong original executable: expected Japanese retail 5.877')
    args.out.mkdir(parents=True, exist_ok=True)
    with (ROOT / 'reference/jp_layout.csv').open(newline='') as f:
        rows = list(csv.DictReader(f))
    sizes, counts = collections.Counter(), collections.Counter()
    remaining = []
    pos = BASE
    seen = set()
    for r in rows:
        start, end = int(r['start'], 16), int(r['end'], 16)
        if start != pos or end <= start or end > END:
            raise SystemExit(f'Gap, overlap or invalid interval at {r}')
        pos = end
        size = end - start
        kind = r['kind']
        sizes[kind] += size
        counts[kind] += 1
        if start in STAGED:
            if kind != 'asm' or not (ROOT / 'decomp_drafts' / STAGED[start]).is_file():
                raise SystemExit(f'Invalid staging mapping at {r}')
            seen.add(start)
        if kind == 'asm':
            remaining.append(dict(r, bytes=size, staged_draft=STAGED.get(start, ''),
                                  retail_sha256=hashlib.sha256(data[2048+start-BASE:2048+end-BASE]).hexdigest()))
    if pos != END or seen != set(STAGED):
        raise SystemExit('Incomplete coverage or invalid staged ranges')
    staged = [r for r in remaining if r['staged_draft']]
    if len(rows) != 3974 or sizes['c'] != 229424 or sizes['asm'] != 229364:
        raise SystemExit('Unexpected historical layout baseline')
    fields = ['start', 'end', 'kind', 'name', 'bytes', 'staged_draft', 'retail_sha256']
    with (args.out / 'unmatched_asm.csv').open('w', newline='') as f:
        w = csv.DictWriter(f, fields)
        w.writeheader()
        w.writerows(remaining)
    # Explicit review window, not a claim that every routine in it is a renderer.
    window = [r for r in remaining if 0x80029d6c <= int(r['start'], 16) < 0x8003372c]
    with (args.out / 'rendering_address_window.csv').open('w', newline='') as f:
        w = csv.DictWriter(f, fields)
        w.writeheader()
        w.writerows(window)
    out = {'retail_exe_sha256': EXE_SHA, 'layout_intervals': len(rows),
           'historical_bytes': dict(sizes), 'historical_sections': dict(counts),
           'historical_matching_c_percent': 100*sizes['c']/(sizes['c']+sizes['asm']),
           'staged_complete_sections': len(staged),
           'staged_original_asm_bytes': sum(r['bytes'] for r in staged),
           'unstaged_historical_asm_sections': len(remaining)-len(staged),
           'unstaged_historical_asm_bytes': sizes['asm']-sum(r['bytes'] for r in staged),
           'new_matching_promotions': 0,
           'scope': 'Historical layout and stage inventory only; no compiler rebuild. ASM includes special assembly routines.'}
    (args.out / 'summary.json').write_text(json.dumps(out, indent=2)+'\n')
    print(json.dumps(out, indent=2))

if __name__ == '__main__':
    main()

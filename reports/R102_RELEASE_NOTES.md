# R102 — Partial visible-room geometry renderer, continued

Starting from R101, four additional nonoverlapping ranges of the last
focused graphics section [80030224,8003207c) are staged semantic C in
`decomp_drafts/room_renderer_geometry_setup_800305c4.c`:

- [800305c4,80030884): 704 bytes. Camera-relative room corner transform,
  original rotation matrix helper, top/bottom vertex lists, side mask
  setup, minimum depth and room visitation branch.
- [80030884,80030bb8): 820 bytes. Revisited-room flat surface selection,
  original NCLIP backface test, surface-mask iteration and shared flat
  subdivision calls. Actual original edge-index table used in tests.
- [80030bb8,80030f4c): 916 bytes. Signed texture ID/indirection lookup,
  texture parameters and fixed-point grid step calculations. Divisors
  must be nonzero; invalid data and retail divide-trap semantics are not
  verified. The draft stops on division by zero, not a complete trap model.
- [80031f84,8003207c): 248 bytes. Original draw-mode helper, packet linkage,
  room-list advancement and epilogue. The alternate entry at 80031ff0
  and direct epilogue at 80032018 are supported.

Total newly staged 2688 original bytes (672 sites); cumulative room staged
3616/7768 bytes (46.55%). The contiguous unimplemented range is
[80030f4c,80031f84), 4152 bytes / 1038 sites. Whole-function integration and
first-visit polygon traversal, subdivision calls and clipping remain open.
No full-section promotion. Focused graphics 23/24 complete; including
partial room work, 29584/33736 bytes (87.69%). Historical matched C remains
229424/458788 (50.0065%); complete staged original ASM remains 26556 bytes.

Tests: fresh authenticated Japanese P69.EXE instruction blocks, R93
hash-pinned runtime services, synthetic fixtures with PC options disabled.
512 fixtures per stage per compiler; 4096 new comparisons. Check all GPRs
except architectural zero, full RAM, scratchpad, GTE data/control and
command count, HI/LO and projection metadata. Actual generated retail
rotation, draw-mode and flat subdivision callees execute in both arms;
no stubbed calls. Revisit fixtures emitted 803 flat packets per compiler;
2 exits to final draw-mode and 510 to room advance. Geometry setup exits:
74 buffer exhausted, 146 revisit, 292 first-visit. Tail: 171 next-room,
341 function returns. R101 regression: 3072 combined comparisons, all
passing; total 7168 comparisons. No claim of exhaustive branch or retail
level coverage, cycle matching, historical byte matching or production
integration. The original geometry helper calls are not replaced by their
staged C implementations in these new boundary tests. The full room
renderer cannot yet be executed solely through the staged C.

User-reported Geometry Holes model protrusions intentionally left
unchanged. Both R93 Linux binaries remain identical; no fresh production
build or OpenGL changes. No retail executable, game assets, or generated
AOT source included.

Reproduction (privately extracted Japanese retail executable):

```sh
for cc in gcc clang; do
  python3 tools/test_r102_room_geometry.py --compiler "$cc" --baserom /path/to/Japan/P69.EXE
  python3 tools/test_r101_renderer_entry.py --compiler "$cc" --baserom /path/to/Japan/P69.EXE
done
python3 tools/decomp_inventory.py --baserom /path/to/Japan/P69.EXE --out reports/R102_decomp_inventory
```

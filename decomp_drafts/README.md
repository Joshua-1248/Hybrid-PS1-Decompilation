# Parallel reconstruction staging — R79

Canonical Japanese retail 5.877 (SLPS-01102), main EXE SHA-256
`968f3ed561728c4212b44a3593fcf4d5331f9858a6a482e78ba8581bb5b32401`.

`room_emit_black_quad_8003207c.c` is an unpromoted host-side C reconstruction
of `split_8003207c`, address range `[0x8003207c,0x8003213c)` (192 bytes),
classified as ASM in the retained Pass 362 layout. It builds a flat black
GP0 0x28 quad, projects four 8-byte GTE vectors (RTPT then RTPS), advances the
primitive pool by 24 bytes and links the quad into ordering-table slot 32.
The observed v0 contains the final slot word; this does not prove the original
C return type. The draft is intentionally NOT linked into game dispatch.

Reproduce (after generating and building the port with private retail inputs):

```
make BUILD=build/gcc CC=gcc build/gcc/test_r79_decomp
build/gcc/test_r79_decomp /path/to/P69.EXE
make BUILD=build/clang CC=clang build/clang/test_r79_decomp
build/clang/test_r79_decomp /path/to/P69.EXE
```

512 randomized controlled cases per compiler compare original AOT execution
with the C draft: full guest RAM, GTE registers, command count, screen
projection metadata, DMA-header provenance and observed return register.
This does not test per-instruction guest timing, interruptibility, exact
caller-saved registers, historical compiler output, or full retail rebuild.
Do not promote the draft until the appropriate proof gates pass. No original
reference file or generator changed. Pass 362 full source tree and historic
matching compiler/link workflow were not recovered this turn; the retained
layout and handoff are historical evidence, not a fresh matched build.
Matching C remains 229,424 / 458,788 bytes (50.0065389679%) as last reported.

## R80: GTE NCLIP predicate

`gte_nclip_positive_80029d6c.c` reconstructs the 56-byte ASM section
`gte_nclip_positive`, `[0x80029d6c,0x80029da4)`. It transfers three
packed screen coordinates to GTE SXY registers, performs NCLIP, stores
MAC0 in the observed stack scratch location, and returns whether the
signed result is strictly positive. The actual original function was
executed against the authenticated Japanese executable in 1,024 cases
per compiler (408 positive and 616 nonpositive). Full RAM, GTE registers,
command count, projection metadata, stack pointer and return agree.

```
make BUILD=build/gcc CC=gcc build/gcc/test_r80_decomp
build/gcc/test_r80_decomp /path/to/P69.EXE
```

This is an unpromoted behavioral draft, not a historical MIPS compiler
match. Together with R79, 248 original ASM bytes are represented by the
two staged drafts; neither is integrated into dispatch. Pass 362's
historical 229,424/458,788 matching-C count remains unchanged.

## R81 — Four-edge predicates
`quad_edge_predicates.c` stages the original ASM sections at 0x8003abbc
(264 bytes) and 0x8005defc (324 bytes). Both evaluate four directed
quad edges using GTE NCLIP, preserving order, scratch-stack writes, early
rejection and different zero-boundary rules. The former rejects zero
(strict interior), whereas the latter admits zero (inclusive interior).
Record layouts differ. The 2,048 original-AOT-vs-C comparisons per compiler
include randomized signed coordinates, interior and boundary fixtures;
RAM, GTE registers, command counts, stack pointer and return values agree.
Together with R79 and R80, 836 original ASM bytes are staged as semantic
C drafts. None is integrated into dispatch or certified as matching C.
Historical Pass 362 matching-C progress is unchanged.

```
make BUILD=build/gcc CC=gcc build/gcc/test_r81_decomp
build/gcc/test_r81_decomp /path/to/P69.EXE
```

## R82 — Screen-clipped FT4 emission

`screen_clipped_ft4_8002fd7c.c` stages the 608-byte ASM function
`gpu_emit_clipped_poly_ft4`, [0x8002fd7c,0x8002ffdc). It performs trivial
screen rectangle rejection (all four vertices beyond one side), allocates
and writes a 0x2e FT4 packet and links it into ordering-table slot 32.
It is not true geometric near-plane clipping. Tests execute the original
JP function and compare full RAM, GTE state, stack pointer and projection
provenance tags with the C draft. 1,024 cases per compiler pass (475
submitted, 549 rejected), including exact screen boundaries. Caller-saved
registers, per-instruction timing and original C return type are not claimed.
Total staged semantic C: 1,444 original ASM bytes. No dispatch integration or
historical matching-compiler verification. Pass 362 matching-C count remains
229,424/458,788 bytes (50.0065%, historical).

```
make BUILD=build/gcc CC=gcc build/gcc/test_r82_decomp
build/gcc/test_r82_decomp /path/to/P69.EXE
```

## R83 — Projected F4 marker emission

`project_f4_marker_8002fa1c.c` stages the 364-byte original ASM section
`gpu_project_emit_poly_f4_marker` at `[0x8002fa1c,0x8002fb88)`. It performs
the original MVMVA coordinate transformation, screen-boundary rejection,
2x2 flat marker packet construction and ordering-table slot 29 insertion.
It preserves the observed stack scratch writes and v0 result. 1,024 tests
per compiler execute the original AOT function with randomized packet,
stack, color, and position values, translated GTE state and explicit screen
boundaries; 289 emitted and 735 rejected. Complete RAM, GTE registers,
command count, stack pointer, projection tags and v0 agree. It is not a
historical compiler match or a replacement for the original dispatch.
Total staged semantic C: 1,808 bytes (six routines); historical matching-C
count remains 229,424/458,788 (50.0065389679%).

```
make BUILD=build/gcc CC=gcc build/gcc/test_r83_decomp
build/gcc/test_r83_decomp /path/to/P69.EXE
```

## R84 — Projected F2 line emission

`project_line_f2_8002fb88.c` reconstructs the 500-byte original ASM section
`gpu_project_emit_line_f2` at `[0x8002fb88,0x8002fd7c)`. It retains the
original arithmetic shifts, MVMVA transforms, asymmetric endpoint acceptance
(including the second endpoint's X < 150 check), RGB/XY packet layout,
ordering-table slot 29, and line count. 1,024 differential cases per compiler
pass (625 emitted, 399 rejected), including boundary coordinates. Full RAM,
GTE data/control, command count, stack pointer, projection tags and observed
v0 agree. No dispatch integration or historical compiler match. Total staged
semantic C: 2,308 original ASM bytes; historical matching-C count unchanged.

```
make BUILD=build/gcc CC=gcc build/gcc/test_r84_decomp
build/gcc/test_r84_decomp /path/to/P69.EXE
```

## R85 — Room rendering GTE setup

`room_render_gte_setup_8002f7f4.c` reconstructs the 292-byte caller at
`[0x8002f7f4,0x8002f918)`: builds full camera and yaw-only rotation matrices,
clears translation, loads GTE matrix registers, sets projection and fog,
and clears far color. RotMatrix calls are delegated to the original translated
library routine; the other caller operations and fog arithmetic are C. 1,024
comparisons per compiler passed against the original, including angular
boundaries, focal range, full RAM, GTE state, HI/LO, and observed v0. No
historical compiler match or native dispatch integration. Total staged
semantic C covers 2,600 original ASM bytes across eight routines (including
this reconstructed caller); historical matching-C count unchanged.

```
make BUILD=build/gcc CC=gcc build/gcc/test_r85_decomp
build/gcc/test_r85_decomp /path/to/P69.EXE
```

## R86 — World-space F2 line emission

`world_line_8002e664.c` reconstructs `gpu_emit_world_line` at
`[0x8002e664,0x8002e7fc)` (408 original ASM bytes). It checks primitive
buffer capacity, subtracts the original camera position from two vertices,
projects endpoint B first, rejects when its depth is below 81, then
projects endpoint A and emits an F2 packet into OT slot 32. Preserve the
original asymmetric depth check, byte color fields and stack scratch
writes. 1,024 full RAM/GTE/tag/HI-LO/return comparisons per compiler:
448 emitted, 448 depth rejected, 128 buffer-full. Staged semantic C totals
3,008 ASM bytes across nine routines; no verified historical compiler match
or dispatch replacement. Historical Pass 362 remains 229,424 / 458,788
bytes (50.0065389679%).

```
make BUILD=build/gcc CC=gcc build/gcc/test_r86_decomp
build/gcc/test_r86_decomp /path/to/P69.EXE
```

## R87/R88 — World debug label

`world_debug_label_8002e584.c` reconstructs the original 224-byte
`world_debug_label_render` routine at `[0x8002e584,0x8002e664)`. R87's
staged draft now passes the full differential test under the R88 GTE
and cache: 1,024 comparisons per compiler, 448 emitted, 448 depth-rejected,
128 buffer-full; RAM, GTE registers, projection tags, HI/LO and return.
Ten staged routines total 3,232 original ASM bytes. These are not promoted
matching C. Historical Pass 362 stays 229,424 / 458,788 (50.0065389679%).

## R90 — ECD textured-quad packet-writing tail

`ecd_ft4_packet_tail_8002cc00.c` reconstructs the 308-byte block
`[0x8002cc00,0x8002cd34)` within the still-unmatched 1,536-byte
`ecd_render_geometry_8002c768` routine. It copies projected stack vertices,
computes UV endpoints with original byte truncation, sets CLUT and texture
page, and links the packet into ordering-table slot 32 while retaining the
upper bytes. The C draft deliberately uses the original store addresses for
PC projection metadata bookkeeping. The 512-case differential test per
compiler compares all RAM, vertex tags and GTE registers at the end of the
block. This is **not a whole reconstructed function**, ABI/step parity, or a
matching-C promotion. Ten prior complete semantic routines remain 3,232
bytes; this new partial block adds 308 bytes of separately staged semantics.

```
make BUILD=build/gcc CC=gcc build/gcc/test_r90_decomp
build/gcc/test_r90_decomp
```

## R92 — ECD wireframe volume renderer

`ecd_wireframe_8002d454.c` reconstructs the complete original 780-byte routine
`[0x8002d454,0x8002d760)`. It preserves signed extent handling, the original
corner ordering, camera transforms, GTE depth rejection, repeated line edges,
initial buffer admission and partial submission, and ordering-table slot 32.
512 differential comparisons per compiler pass: 120 complete, 120 partial,
240 depth-rejected, 32 buffer-full, including RAM, GTE state, metadata and return.
This is a behavioral draft, not byte-identical historical C or a native dispatch
replacement. Eleven complete staged routines now cover 4,012 original bytes;
with the 308-byte partial ECD block the total staged coverage is 4,320 bytes.
Historical Pass 362 remains 229,424 / 458,788 (50.0065389679%).

```
make BUILD=build/gcc CC=gcc build/gcc/test_r92_decomp
build/gcc/test_r92_decomp
```

## R94 — Complete ECD geometry and vertical primitive renderers

Two complete original ASM functions are now represented by staged semantic C:

- `ecd_geometry_8002c768.c`: `[0x8002c768,0x8002cd68)`, 1,536 bytes.
  Reconstructs the complete textured-quad caller, including signed scale,
  original matrix setup and transforms, visibility, lighting, texture blend
  modes, primitive allocation and ordering-table linking. Uses the prior
  308-byte packet-tail draft as a helper, so that region is counted only once.
  Original Psy-Q matrix helpers still execute through translated dispatch.
- `ecd_vertical_8002d760.c`: `[0x8002d760,0x8002daf8)`, 920 bytes.
  Reconstructs vertical outline geometry, including asymmetric depth test,
  signed width division (and original zero-height fallback), original buffer
  admission and four F2 line packets.

Both are guest-state-aware host C drafts, not historical MIPS matching source.
They retain the original guest stack scratch writes and use the existing GTE
and memory APIs. They are not integrated into production dispatch. Original
callee-saved behavior and observable state are exercised, but no complete
caller-saved register, instruction-timing or interruptibility equivalence is
claimed. The observed return registers are not proof of original C prototypes.

1,024 controlled original-AOT-vs-C comparisons per function per compiler
(4,096 combined) pass on GCC and Clang, checking complete guest RAM, GTE
registers, command count, projection metadata fields, HI/LO, stack pointer
and observed return value. See reports/r94_*log.

Thirteen complete staged functions cover 6,468 original ASM bytes, a net gain
of 2,148 unique bytes over R92/R93 (the previously staged 308-byte tail is now
part of the full function). Historical matching-C remains 229,424/458,788
(50.0065389679%). No byte-matching promotions were made.

After generating the AOT source using your private Japanese retail executable:

```
make generate BASEROM=/path/to/P69.EXE
make BUILD=build/gcc CC=gcc build/gcc/test_r94_vertical build/gcc/test_r94_ecd_full
build/gcc/test_r94_vertical /path/to/P69.EXE
build/gcc/test_r94_ecd_full /path/to/P69.EXE
make BUILD=build/clang CC=clang build/clang/test_r94_vertical build/clang/test_r94_ecd_full
build/clang/test_r94_vertical /path/to/P69.EXE
build/clang/test_r94_ecd_full /path/to/P69.EXE
```

`tools/decomp_inventory.py` authenticates the retail executable, validates the
Pass 362 layout, deduplicates staged ranges and writes an unmatched ASM manifest
with individual original-range SHA-256 digests. It does not match any C.
`tools/decomp_compiler_preflight.py` checks the recovered historical cc1 hash
and tries a trivial compile; this is an execution probe, not a matching build.

## R95 — Camera-facing billboard and radial effect renderer

Two new complete staged C functions cover 2912 original ASM bytes:
`ecd_billboard_8002bae4.c` (1244) and `ecd_radial_8002bfc0.c` (1668).
Both pass 1024 original-AOT-vs-C differential fixtures per compiler. The
radial draft retains translated calls to the original draw-mode and angle
helpers. Neither draft is integrated into production or historically matched;
exceptional division traps and interrupt timing remain unverified. See
`reports/R95_RELEASE_NOTES.md` for the exact proof scope and reproduction.
Total staged coverage: 15 complete functions, 9380 unique bytes.

## R96 — ECD textured centre and radial Gouraud fan

`ecd_primitive_8002b32c.c` stages the complete 1,788-byte range
`[0x8002b32c,0x8002ba28)`, reconstructed manually from all 447 retained
instruction sites. Preserves the capacity check, GTE projection, signed size
arithmetic, single FT4 centre packet, per-segment G2 line and two G3
triangles, two original draw-mode calls and OT slot 31. Tested on synthetic
fixtures using the hash-pinned R93 GCC and Clang binaries as AOT oracles,
512 cases each. This is not a fresh authenticated retail rebuild; no original
EXE was available. Malformed segment counts and exceptional division traps
are not verified. Retained oracle loading uses a temporary copy, never edits
the production binary. Reproduce with:

```
python3 tools/test_retained_ecd_oracle.py --compiler gcc
python3 tools/test_retained_ecd_oracle.py --compiler clang
```

Historical matching C remains 229,424/458,788. Staging covers 16 complete
routine ranges (11,168 original ASM bytes), including this draft. It is not
linked into dispatch. See `reports/R96_RELEASE_NOTES.md`.

## R97 — Model wrappers and subdivided ECD geometry

Three complete staged reconstructions cover 4,000 additional original bytes:
`ecd_render_model_8002e0ac.c` (1100), `model_render_setup_8002dc44.c` (1128),
and `ecd_subdivided_geometry_8002cd68.c` (1772). Common guest memory and
lighting utilities reside in `rendering_draft_shared.h`. Model wrappers call
the existing original model pipeline; subdivided ECD calls the existing FT4
emitter. Both model boundary calls are explicit test seams; subdivided ECD
executes its real AOT emitter. 512 fixtures per function per compiler pass,
plus 512 R96 primitive regression fixtures per compiler. No byte-matching
promotion or production integration. See `reports/R97_RELEASE_NOTES.md`.

## R98 — Target overlay and ECD dispatch

`overlay_geometry_8002e88c.c` (1684 bytes) and
`ecd_dispatch_8002ef20.c` (2088 bytes) stage the original overlay and ECD
renderer coordination. The latter reads the guest jump table rather than
hard-coding an unverified numeric selector mapping. Retained stack switch
and draw-mode calls are real AOT calls; dispatcher test seams record other
calls without asserting they drew. Each draft passes 1024 synthetic
fixtures per compiler. 21 staged ranges cover 18,940 unique original ASM
bytes. See R98 release notes. No matching-C promotions or production
integration.

## R100 — Model-file loading and room subdivision

`model_file_load_8002a0fc.c` (256), `room_flat_subdivision_8003213c.c`
(1236), `room_textured_subdivision_80032610.c` (1988) cover 3480 additional
original bytes. `room_subdivision_shared.h` preserves in-place child order,
stack padding, signed midpoint arithmetic, GTE projection and common black
quad fallback. The complete retail-derived instruction blocks are now the
oracle for these target functions, with R93 runtime services and explicit
model I/O/relocation seams. No historical matching promotion or production
integration. See R100 release notes for proof limits and reproduction.

## R101 — Shared model renderer and partial visible room entry

`model_renderer_8002a304.c` is a complete staged semantic draft of the
4136-byte model renderer, with shared packet logic for all eight primitive
formats. `room_renderer_entry_80030224.c` stages only the first 928 bytes of
the room renderer (lighting, visibility entry and entity sorting); it is not
counted as complete. Both use `renderer_entry_shared.h`. Fresh authenticated
JP oracle tests pass under GCC and Clang, 3072 total comparisons. No production
integration or new matching promotion. See `reports/R101_RELEASE_NOTES.md`.

## R102 — Continued partial room renderer

`room_renderer_geometry_setup_800305c4.c` stages 2688 additional original bytes in four boundary-tested ranges: geometry transform, revisited-room flat rendering, first-visit texture grid preparation, and completion/epilogue. 3616/7768 room bytes staged. Remaining [80030f4c,80031f84) is not reconstructed. Tests call actual fresh retail helpers; no production integration. See `reports/R102_RELEASE_NOTES.md`.

## R103 — Complete staged visible room renderer

`room_renderer_horizontal_80030f4c.c` completes the final 4152 original bytes (floor/ceiling and wall tiles). `room_renderer_80030224.c` connects every internal semantic stage, with the original external helper calls preserved. `room_renderer_entry_80030224.c` supports the next-room continuation without repeating the prologue. Complete staged section, not historical byte matching or production integration. See `reports/R103_RELEASE_NOTES.md`.

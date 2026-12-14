# R90 — ECD projected quad metadata preservation

Baseline: R89 complete archive. Both compilers rebuilt runtime, main and all
four micro-optimization objects with the existing release flags, and
relinked with the existing unaffected objects. No new GTE arithmetic change.

## Fix
The original Japanese ECD geometry function at 0x8002c768 stores its four
GTE SXY values in stack words (0x48, 0x50, 0x58, 0x60 relative to SP).
The packet writer at 0x8002cc00 copies the low and high halves separately,
thereby losing every projection tag. At the four high-half write sites,
retain a source tag only if the exact source/destination words, valid RAM
bounds, active packet allocator, original register and instruction site all
agree. Require an active rendering correction; reject boot/IRQ contexts,
stale metadata and repair-only tags when crack repair is off. Implement
identically for the normal and Micro-Optimized memory stores. Preserve
original coordinates, packet bytes, GPU ordering and Quicksave layout.
Other inspected ECD writers generate screen-space geometry via arithmetic;
do not infer depth for those. No speculative change to ordering-table depth
or polygon-buffer limits. No claim that ECD metadata loss caused the user's
particular diagonal split, flickering, or distant-wall corruption.

## Verification
- R89 baseline ordinary execution: 16 original ECD packet fixture cases,
  44 eligible tags, 44 lost. Linked against saved R89 runtime object with
  other unaffected objects; Micro-Optimizations disabled in this comparison.
- R90: 32 original ECD packet fixtures, 88 eligible tags, zero lost, both
  ordinary and Micro-Optimized paths; GCC and Clang. GTE-generated source
  projections, all eight option masks, normal and saturated coordinates.
  The original packet-emission block is executed, not the whole ECD routine.
- Both compilers: 44 safety cases, plus GPU DMA execution confirms both
  triangles select requested warp/affine correction on normal geometry.
- Both compilers: all 21 selected R89 regression suites pass.
- Retail JP checkpoint: 24 option/distance combinations and 1,152 frame
  advances per compiler. Both logs identical to each other AND R89's
  original replay log. This confirms no regression in this scene; does not
  establish the changed ECD path was exercised in the live checkpoint.
- New 308-byte staged C block 0x8002cc00..0x8002cd34: 512 differential
  comparisons per compiler, all RAM, projection tags and GTE registers.
  Ten earlier complete staged functions total 3,232 bytes; new partial
  block is tracked separately. No historical matching-C promotion.

## Compiler recovery
Recovered user Library GCC.7z, containing ten historical compiler archives
including gcc-2.7.2-cdk.tar.gz. Its cc1 is a statically linked 32-bit i386
ELF executable; attempted invocation failed with Exec format error. No
qemu-i386 available. Exact Sony compiler identity and ASPSX workflow not
established. Hybrid_RE.7z contains asset/event research and not the complete
Pass 362 matching source. Neither archive redistributed. Historical matching
C checkpoint remains 229424/458788 (50.0065389679%); not a fresh rebuild.

## Reproduce
```
make BUILD=build/gcc CC=gcc build/gcc/test_r90_ecd_tags build/gcc/test_r90_decomp
build/gcc/test_r90_ecd_tags
build/gcc/test_r90_decomp
build/gcc/test_r89_campaign_options /path/to/P69.EXE /path/to/project /path/to/controls.cfg.quicksave
```
Build the R89 replay test target first if necessary. Use the same disc layout
as the checkpoint. No private retail files, save, or historical compiler
included. Physical GPU and exact room/camera from the report not tested.
No live OBS check, full campaign, original hardware parity, or performance
benchmark. Existing nonfatal GCC misleading-indentation warning retained.

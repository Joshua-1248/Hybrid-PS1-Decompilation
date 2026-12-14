# R88 — Projection stability and extended-distance audit

Base: R87 GTE wall test build. Both GCC and Clang executables were relinked
with freshly compiled affected translation units. Original reference material,
main and micro AOT generated code, and generators are retained unchanged.

## Changes
- Four-probe exact-address projection cache: preserves the primary hash and
  existing serialized cache layout; invalidates matching entries on writes,
  rejects wrong words and stale entries; uses bounded replacement. Collisions
  are less likely to drop the metadata, but cannot be ruled out under all load.
- Ordinary quad interpolation must remain coherent with noncanonical raw
  coordinates and repair-only metadata, including with crack fix disabled.
- GTE MVMVA discarded far-color intermediate saturation uses signed 32-bit
  truncated value; final MAC overflow checking/shift ordering reviewed and
  aligned to the recovered reference. No optional distance setting changes.

## Verified
Both compilers: 48 repeated-frame collision and 180 noncanonical SXY cases
without inconsistent images. R87 controlled baseline: 48/48 and 84/180
inconsistent respectively. 262,144 UNR depth/projection, 65,536 AVSZ3/4
and 1,024 MVMVA tests; 0 mismatches (R87: 1,023 MVMVA mismatches). 1,536
MAC/IR boundary and 2,688 earlier textured-quad tests pass. All 15 selected
regression suites in r88_*_test.log completed, including the 2,048-case
model culling matrix (95 recoverable false rejections) and the previous R87
world-debug-label draft (1,024 full differential comparisons per compiler).
Ten staged functions total 3,232 original ASM bytes; no new byte-identical
matching-C promotions. Historical matching-C count 229424/458788.

## Live scene replay
A real Japanese retail campaign checkpoint was generated through SDL input
in an isolated X11 display. This is a different room from the user's exact
reported room. The checkpoint was created with Draw Distance/Fog Distance
4x and the crack, no-affine, no-warp and micro-optimization settings on.
Replayed 25 draw/fog pairs x 24 frontend-budget advances x two reloads
= 1,200 advances per compiler. Held right input during advances 8–15;
no input otherwise. Full frame sequence, final RAM and generated audio
sample counts matched on repeat loads and between GCC/Clang. Both the
cold-cache diagnostic (clearing only host tags) and full saved-tag replay
passed. The distributed test retains the complete saved projection cache.
The disc extraction is missing CD audio tracks and some XA sound groups;
this test compares audio counts, not original audio fidelity. No game
assets or checkpoint are included.

Reproduce with your own Japanese retail assets and a compatible gameplay
Quicksave made with the same disc layout. The root must be the project
root containing bin/game or a supported disc layout, not the extracted
game directory directly.

```
make BUILD=build/gcc CC=gcc build/gcc/test_r88_vertex_cache build/gcc/test_r88_gte_depth build/gcc/test_r88_campaign_replay
build/gcc/test_r88_vertex_cache
build/gcc/test_r88_gte_depth
build/gcc/test_r88_campaign_replay /path/to/P69.EXE /path/to/project /path/to/controls.cfg.quicksave
```

Use Clang and build/clang for the equivalent compiler checks. The live scene
was visually inspected using the software renderer. It demonstrates that
all setting pairs are executable and deterministic in this scene, not
that the reported flicker has been definitively eliminated. No physical
GPU, exact reported camera/room, performance benchmark, full campaign or
physical OBS test has been completed. Historical R87 menu test remains in
its own report; no title/menu changes in R88. One existing misleading-
indentation warning from player_modifiers.h remains in GCC build log.

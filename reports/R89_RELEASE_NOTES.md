# R89 — Independent model projection and oversized-quad consistency

Baseline: exact R88 release. Fresh runtime, GPU, main and four micro objects
per compiler, relinked with existing unaffected AOT and other objects.

## Changes
- Keep positive projection tags at the original model scratchpad stores and
  28 authenticated face-copy sites if any of Geometry Crack Fix, affine
  correction or vertex correction is active. Repair-only negative tags
  cannot be read while crack fix is off, including after a setting change.
- Oversized quads use the same complete-quad policy as ordinary quads;
  partial vertex metadata cannot select corrected interpolation for only
  one constituent triangle. Native size rejection and separate clipping /
  saturation recovery rules remain unchanged. No change to GTE arithmetic.
- Add two differential tests and retail replay test; update Makefile.

## Evidence
Both compilers: 128 model-face emission cases across all eight visual
option combinations and both execution paths, zero erroneous tags; R88
GCC direct comparison 168 erroneous tags. 16 additional model-face cases
check hiding negative tags when disabling crack fix. 2,688 oversized quad
partial-tag comparisons (native/high resolution, both orientation axes,
shaded/flat and semi-enabled packets), zero inconsistent images; R88 GCC
672 inconsistent images. All 21 selected suites in r89_*_test.log pass,
including R88 projection and depth tests, R87 culling, all tested near-plane
paths and Diagnostics. No new core GTE calculation changes.

Retail Japanese campaign checkpoint from R88 loaded with same disc layout.
Eight combinations of the three visual settings, each at draw=fog=1,4,5
(5=Unlimited), two loads and 24 frontend-budget advances per load.
1,152 advances per compiler; repeat-load frame/RAM/audio-count digests and
GCC/Clang logs identical. Direct R88 baseline with all three visual settings
OFF and Micro-Optimizations ON: identical frame/RAM/audio-count digests for
all three distance settings. These tests establish determinism in one scene,
not absence of visible flicker in all scenes. A first replay invocation with
an incorrect disc root failed the expected disc-layout check; corrected
root is the R88 test project containing bin/game. Final runs pass.

All ten existing C drafts rechecked through nine suites, 9,728 differential
cases per compiler. No new C draft or historical matching promotion. Pass
362: historical 229424/458788 code bytes (50.0065389679%), 3,232 bytes of
staged semantic C separately. Complete historical toolchain not recovered
in this sweep. Original reference sources and generators remain unchanged.

## Reproduce
```
make BUILD=build/gcc CC=gcc build/gcc/test_r89_model_policy build/gcc/test_r89_oversize_quad build/gcc/test_r89_campaign_options
build/gcc/test_r89_model_policy
build/gcc/test_r89_oversize_quad
build/gcc/test_r89_campaign_options /path/to/P69.EXE /path/to/project /path/to/controls.cfg.quicksave
```
Use the same disc layout as the save, with the project root containing
bin/game or a supported disc layout. No original retail assets, private save,
or historical compiler are included. Replace gcc with clang for Clang.

## Limitations
Exact reported room/camera, actual physical GPU and OBS capture not tested.
Software campaign replay is not visual parity against original PS1. The
late Red Book audio onset remains open. No full campaign or new performance
benchmark. Existing GCC misleading-indentation warning in player_modifiers.h
is not changed. All original game data and snapshot layout are unchanged.

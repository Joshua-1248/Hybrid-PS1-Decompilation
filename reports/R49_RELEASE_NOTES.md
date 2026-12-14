# Hybrid PC R49 — display and enhanced True Color host optimization

Baseline: authenticated R48 ZIP; all existing source files in the working tree matched that archive before changes. Software remains default. Existing user options, licensing and notices remain intact. No additional external code or game assets distributed.

## Changes
- `new/visual_display.h`: exact BGR555 to XRGB8888 conversion with SSE2 and scalar fallback. Native display reads branch once for full-color mode rather than once per pixel; wrapped rows use contiguous copies/conversion. Contiguous enhanced display uses the same helper; 24-bit guest display and noninteger resampling remain unchanged. True Color shadow initialization uses the same conversion.
- `new/gl_high_color_pairs.h`: pack native + full RGB pairs with explicit odd-tail handling; commit two covered lanes together, retain individually guarded writes for skipped lanes. Full original shader readback validation and CPU oracle remain unchanged. No GPU synchronization or traffic reduction is claimed.
- `src/gpu.c` and `new/gl_high.inc` are host-only integration changes. No change to original reference functions or AOT generation.

## Verification
GCC and Clang: changed host objects recompiled and both binaries relinked using existing generated objects; all 65,536 native color values plus 20,000 randomized wrapped rows and packed color tests pass. Both compilers' scalar fallback and ASan/UBSan tests pass. All 256 matrix results match R48 (64 options x 2 compilers x 2 renderer modes). The freshly benchmarked 40 960x720 cases and 12 1920x1440 cases match display/native VRAM hashes. Both enhanced and blending suites, GPU regression and Japanese retail quicksave/replay passed. See reports for exact timings and counts.

## Focused operation benchmarks (median of five runs; ms per 1920x1440-sized array)
| Operation | GCC R48-style -> R49 | Clang R48-style -> R49 |
|---|---:|---:|
| RGB15 conversion | 1.246466 -> 1.204267 | 1.142982 -> 1.266527 |
| Full-color packing | 1.157350 -> 1.317771 | 1.207572 -> 1.215993 |
| Full-color covered-pair commit | 1.693062 -> 1.401874 | 1.726878 -> 1.325631 |
The reference loops in the helper benchmark are compiled with optimization and may be auto-vectorized. The commit benchmark uses fully covered pairs, not all possible transparency patterns. Display and packing performance is mixed; commit time improves in the targeted workload.

## Synthetic mixed-scene FPS
Identical `test_r47_visual` workloads, medians of three runs. Mesa llvmpipe via Xvfb, two software GL threads and two raster threads. The baseline executable is the previous R48 test binary, freshly benchmarked. Full tables and frame times in r49_*_visual*, r49_*_base*, and r49_*_high*. Selected 1920x1440 cases:
| Mode | GCC R48 -> R49 | Clang R48 -> R49 |
|---|---:|---:|
| Software Window-Resolution 3D | 30.02 -> 29.64 | 26.72 -> 29.85 |
| Software Window-Resolution 3D + True Color | 25.69 -> 24.76 | 21.17 -> 24.88 |
| Software all six raster enhancements | 22.73 -> 22.36 | 19.36 -> 20.64 |
| OpenGL Window-Resolution 3D | 12.77 -> 12.56 | 13.73 -> 13.45 |
| OpenGL Window-Resolution 3D + True Color | 9.97 -> 10.44 | 9.08 -> 10.66 |
| OpenGL all six raster enhancements | 14.21 -> 15.69 | 14.43 -> 15.33 |
960x720 results are mixed, with slower configurations as well as faster ones. Not a demonstrated universal improvement. Physical GPU, campaign gameplay FPS, full regression suite and non-raster enhancement audit remain unverified. Retail startup tests are not campaign gameplay. Persistent enhanced GPU framebuffer, batching/deferred readback and native-resolution GPU True Color remain outstanding.

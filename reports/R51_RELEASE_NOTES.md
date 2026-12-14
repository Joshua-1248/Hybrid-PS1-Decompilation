# R51 — experimental enhanced quad batching

R50 baseline source verified before edits. Software stays default; `HYBRID_GL_HIGH_QUAD=1` is opt-in. Two verified destination-independent opaque affine enhanced triangles in one GP0 quadrilateral share immutable source and span-plan buffers. Disjoint output offsets permit two dispatches followed by one barrier and one readback. Native draws still execute in original order, with enhanced mirroring suppressed as in the existing path. First-use paired layout/color oracle compares the entire union rectangle before accepting future commits. Both CPU surfaces stay authoritative at every packet boundary. Reject any native destination band overlapping either possible texture page or CLUT, as well as semi-transparent or destination-mask checking draws, geometry correction options, replay/scheduled modes, unsupported or unverified draws. GL errors disable compute; malformed output disables enhanced compute. No persistent enhanced framebuffer or whole-frame deferred readback. No new third-party code; original notices and reference/generator sources preserved. Host job preparation extracted in src/gpu.c; the CPU raster math and native draw loops unchanged. Changed host objects recompiled and both executables relinked using existing generated objects.

## Dedicated quad regression and benchmark

Each compiler: 288 frames at each of three policies (CPU, separate enhanced GL, pair enabled), comparing display and native VRAM hashes at 960x720 and 1920x1440, both color modes. Pair-enabled sweep: 158 committed pairs, 2 first-use checks, 160 paired readbacks, zero unexpected failures. Explicit feedback/mask/blend exclusion, first-use readback corruption, malformed verified output, active True Color quicksave and exact next-draw replay passed. Benchmark of eight changing opaque quads per frame, 12 frames x three runs, median FPS. Pair path reduces measured enhanced readback calls from 576 to 288 per color mode across timed runs. Earlier timing runs mixed; not a universal speedup.

| Compiler | Policy (0 CPU, 1 individual GL, 2 paired GL) | True Color | FPS | ms | readbacks |
|---|---:|---:|---:|---:|---:|
| gcc | 0 | 0 | 54.727 | 18.273 | 0 |
| gcc | 0 | 1 | 62.296 | 16.052 | 0 |
| gcc | 1 | 0 | 35.330 | 28.304 | 576 |
| gcc | 1 | 1 | 33.519 | 29.834 | 576 |
| gcc | 2 | 0 | 37.317 | 26.798 | 288 |
| gcc | 2 | 1 | 33.817 | 29.571 | 288 |
| clang | 0 | 0 | 65.165 | 15.346 | 0 |
| clang | 0 | 1 | 53.890 | 18.556 | 0 |
| clang | 1 | 0 | 38.363 | 26.067 | 576 |
| clang | 1 | 1 | 32.260 | 30.998 | 576 |
| clang | 2 | 0 | 39.676 | 25.204 | 288 |
| clang | 2 | 1 | 34.016 | 29.398 | 288 |

## R50 vs R51 visual audit (batching off)

384 enhancement matrix hashes and 46 timed comparisons passed. 64 combinations in Software, ordinary OpenGL and opt-in quad shader for each compiler; the mixed raster matrix mainly tests triangles/sprites, not the dedicated quad workload. All timings synthetic, Mesa llvmpipe/Xvfb, 2 GL/raster threads. Physical GPU and retail campaign FPS unverified. Timing variation and regressions retained. Mask bits: 1 WR3D, 2 True Color, 4 disable dithering, 8 disable affine, 16 disable warp, 32 crack fix. gl=0 Software, gl=1 compute.

| Compiler | gl | Viewport | mask | R50 FPS | R51 FPS | R51 ms |
|---|---:|---|---:|---:|---:|---:|
| gcc | 0 | 960x720 | 00 | 318.478 | 343.815 | 2.909 |
| gcc | 0 | 960x720 | 01 | 75.263 | 74.691 | 13.389 |
| gcc | 0 | 960x720 | 02 | 309.051 | 336.771 | 2.969 |
| gcc | 0 | 960x720 | 03 | 73.996 | 60.463 | 16.539 |
| gcc | 0 | 960x720 | 04 | 332.492 | 363.069 | 2.754 |
| gcc | 0 | 960x720 | 05 | 71.193 | 70.380 | 14.209 |
| gcc | 0 | 960x720 | 09 | 60.921 | 66.193 | 15.107 |
| gcc | 0 | 960x720 | 17 | 72.314 | 75.145 | 13.308 |
| gcc | 0 | 960x720 | 33 | 71.908 | 69.215 | 14.448 |
| gcc | 0 | 960x720 | 63 | 54.772 | 61.400 | 16.287 |
| gcc | 1 | 960x720 | 00 | 275.589 | 278.788 | 3.587 |
| gcc | 1 | 960x720 | 01 | 40.420 | 37.195 | 26.885 |
| gcc | 1 | 960x720 | 02 | 332.561 | 314.716 | 3.177 |
| gcc | 1 | 960x720 | 03 | 36.423 | 31.028 | 32.229 |
| gcc | 1 | 960x720 | 04 | 266.096 | 251.599 | 3.975 |
| gcc | 1 | 960x720 | 05 | 45.212 | 41.004 | 24.388 |
| gcc | 1 | 960x720 | 09 | 37.291 | 36.023 | 27.760 |
| gcc | 1 | 960x720 | 17 | 58.519 | 57.675 | 17.338 |
| gcc | 1 | 960x720 | 33 | 48.116 | 53.688 | 18.626 |
| gcc | 1 | 960x720 | 63 | 48.493 | 44.290 | 22.579 |
| gcc | 1 | 1920x1440 | 01 | 12.202 | 12.137 | 82.396 |
| gcc | 1 | 1920x1440 | 03 | 10.180 | 10.292 | 97.161 |
| gcc | 1 | 1920x1440 | 63 | 14.665 | 15.097 | 66.238 |
| clang | 0 | 960x720 | 00 | 298.814 | 278.512 | 3.591 |
| clang | 0 | 960x720 | 01 | 67.625 | 78.840 | 12.684 |
| clang | 0 | 960x720 | 02 | 256.491 | 272.837 | 3.665 |
| clang | 0 | 960x720 | 03 | 56.310 | 65.677 | 15.226 |
| clang | 0 | 960x720 | 04 | 293.167 | 278.194 | 3.595 |
| clang | 0 | 960x720 | 05 | 81.316 | 80.771 | 12.381 |
| clang | 0 | 960x720 | 09 | 67.847 | 67.493 | 14.816 |
| clang | 0 | 960x720 | 17 | 76.183 | 74.059 | 13.503 |
| clang | 0 | 960x720 | 33 | 77.384 | 69.504 | 14.388 |
| clang | 0 | 960x720 | 63 | 54.817 | 48.883 | 20.457 |
| clang | 1 | 960x720 | 00 | 269.632 | 266.501 | 3.752 |
| clang | 1 | 960x720 | 01 | 40.258 | 40.730 | 24.552 |
| clang | 1 | 960x720 | 02 | 246.479 | 236.945 | 4.220 |
| clang | 1 | 960x720 | 03 | 30.971 | 30.449 | 32.842 |
| clang | 1 | 960x720 | 04 | 275.728 | 235.370 | 4.249 |
| clang | 1 | 960x720 | 05 | 41.066 | 40.245 | 24.848 |
| clang | 1 | 960x720 | 09 | 37.704 | 38.329 | 26.090 |
| clang | 1 | 960x720 | 17 | 57.261 | 60.366 | 16.566 |
| clang | 1 | 960x720 | 33 | 49.080 | 53.811 | 18.584 |
| clang | 1 | 960x720 | 63 | 44.088 | 43.344 | 23.071 |
| clang | 1 | 1920x1440 | 01 | 13.252 | 10.881 | 91.900 |
| clang | 1 | 1920x1440 | 03 | 9.829 | 10.485 | 95.373 |
| clang | 1 | 1920x1440 | 63 | 12.875 | 14.354 | 69.666 |

## Retail startup
- gcc, renderer requested 0: Frames presented: 120 in 2.07 s (57.96 fps), guest vblanks 120, audio samples 88187
- gcc, renderer requested 1: Frames presented: 120 in 2.08 s (57.78 fps), guest vblanks 120, audio samples 88187 (Hardware falls back to Software on this host)
- clang, renderer requested 0: Frames presented: 120 in 2.06 s (58.15 fps), guest vblanks 120, audio samples 88187
- clang, renderer requested 1: Frames presented: 120 in 2.07 s (57.93 fps), guest vblanks 120, audio samples 88187 (Hardware falls back to Software on this host)

Both compilers passed test_r37_high, test_r40_blend, test_r42_perspective, test_r36_dma and retail quicksave. Retail data used locally only; separate CD audio absent. Complete regression suite and non-raster performance audit not run.

# Hybrid PC R47 — True Color and visual enhancements performance audit

R46 source/archive matched all 1,068 entries before work. Host rasterizer integration changes in src/gpu.c, new original shared shading helper new/visual_shading.h, and original OpenGL shader/readback optimization in new/gl_high.inc. Guest code, references, AOT generator, existing third-party notices and licenses unchanged. Software remains default. No commercial files distributed. Native True Color without Window-Resolution 3D uses CPU even when OpenGL is selected.

## Verification methodology
- R46 and R47 host objects linked against the same generated AOT and native runtime objects. Mesa llvmpipe via Xvfb :97; LP_NUM_THREADS=2, HYBRID_RASTER_THREADS=2, SDL_AUDIODRIVER=dummy. No physical GPU or live campaign FPS claim.
- 960x720: 3 runs of 8 frames per selected option; median FPS, setup/warmup/final hash excluded from timing. Full matrix: 64 combinations at 2 frames each, parity rather than reliable individual timings. 1920x1440: 3 runs of 6 frames, selected enhanced configurations. Real GP0/DMA tagged and untagged triangles, clipping, palette formats, masked and blended sprites and texture feedback. Hashes of final visible frame and native VRAM checked against R46, and across runs.
- Mask bits: 1 Window-Resolution 3D, 2 True Color, 4 Disable Dithering, 8 Disable Affine Mapping, 16 Disable Warping, 32 Geometry Crack Fix. Other gameplay/timing modifiers (60 FPS paired hack, CPU clock, Micro-Optimizations etc.) are not raster switches and are not included in the frame timing matrix.
- The shader change does not expand native True Color coverage or add GPU-resident enhanced surfaces. Existing first-use gates retained. Upload/readback volume unchanged for this workload.

## 960x720 median FPS (native resolution when Window-Resolution 3D off)

| Compiler | Compute | Mask | R46 FPS | R47 FPS | R46 ms | R47 ms |
|---|---|---:|---:|---:|---:|---:|
| gcc | 0 | 0 | 320.898 | 346.331 | 3.116 | 2.887 |
| gcc | 0 | 1 | 61.622 | 69.866 | 16.228 | 14.313 |
| gcc | 0 | 2 | 274.644 | 302.280 | 3.641 | 3.308 |
| gcc | 0 | 3 | 54.587 | 61.599 | 18.319 | 16.234 |
| gcc | 0 | 4 | 327.946 | 336.639 | 3.049 | 2.971 |
| gcc | 0 | 5 | 60.512 | 75.560 | 16.526 | 13.235 |
| gcc | 0 | 9 | 51.896 | 61.688 | 19.269 | 16.211 |
| gcc | 0 | 17 | 57.966 | 69.483 | 17.251 | 14.392 |
| gcc | 0 | 33 | 63.533 | 64.480 | 15.740 | 15.509 |
| gcc | 0 | 63 | 41.991 | 57.919 | 23.815 | 17.265 |
| gcc | 1 | 0 | 260.782 | 262.573 | 3.835 | 3.808 |
| gcc | 1 | 1 | 34.442 | 39.099 | 29.034 | 25.576 |
| gcc | 1 | 2 | 267.977 | 325.288 | 3.732 | 3.074 |
| gcc | 1 | 3 | 25.673 | 31.137 | 38.952 | 32.116 |
| gcc | 1 | 4 | 269.664 | 256.673 | 3.708 | 3.896 |
| gcc | 1 | 5 | 36.525 | 34.578 | 27.378 | 28.921 |
| gcc | 1 | 9 | 31.944 | 30.952 | 31.304 | 32.308 |
| gcc | 1 | 17 | 46.012 | 51.298 | 21.734 | 19.494 |
| gcc | 1 | 33 | 43.035 | 47.332 | 23.237 | 21.127 |
| gcc | 1 | 63 | 37.374 | 38.520 | 26.757 | 25.960 |
| clang | 0 | 0 | 262.273 | 296.713 | 3.813 | 3.370 |
| clang | 0 | 1 | 63.003 | 69.463 | 15.872 | 14.396 |
| clang | 0 | 2 | 223.781 | 268.302 | 4.469 | 3.727 |
| clang | 0 | 3 | 43.711 | 55.755 | 22.877 | 17.936 |
| clang | 0 | 4 | 281.162 | 293.778 | 3.557 | 3.404 |
| clang | 0 | 5 | 61.385 | 81.257 | 16.291 | 12.307 |
| clang | 0 | 9 | 54.917 | 66.930 | 18.209 | 14.941 |
| clang | 0 | 17 | 53.372 | 70.026 | 18.737 | 14.280 |
| clang | 0 | 33 | 59.794 | 73.959 | 16.724 | 13.521 |
| clang | 0 | 63 | 43.070 | 55.140 | 23.218 | 18.136 |
| clang | 1 | 0 | 258.155 | 263.856 | 3.874 | 3.790 |
| clang | 1 | 1 | 37.482 | 40.715 | 26.679 | 24.561 |
| clang | 1 | 2 | 222.652 | 265.637 | 4.491 | 3.765 |
| clang | 1 | 3 | 29.946 | 34.767 | 33.394 | 28.763 |
| clang | 1 | 4 | 265.083 | 263.044 | 3.772 | 3.802 |
| clang | 1 | 5 | 37.084 | 40.241 | 26.966 | 24.850 |
| clang | 1 | 9 | 32.011 | 35.100 | 31.239 | 28.490 |
| clang | 1 | 17 | 49.382 | 52.114 | 20.250 | 19.189 |
| clang | 1 | 33 | 48.124 | 51.648 | 20.780 | 19.362 |
| clang | 1 | 63 | 34.169 | 40.725 | 29.266 | 24.555 |

## 64-option parity matrix

- gcc GL=0: all 64 combinations match R46.
- gcc GL=1: all 64 combinations match R46.
- clang GL=0: all 64 combinations match R46.
- clang GL=1: all 64 combinations match R46.

## 1920x1440 median FPS

| Compiler | Compute | Mask | R46 FPS | R47 FPS | R46 ms | R47 ms |
|---|---|---:|---:|---:|---:|---:|
| gcc | 0 | 1 | 22.264 | 30.577 | 44.915 | 32.704 |
| gcc | 0 | 3 | 18.353 | 25.257 | 54.486 | 39.592 |
| gcc | 0 | 63 | 16.148 | 20.805 | 61.928 | 48.065 |
| gcc | 1 | 1 | 11.162 | 12.063 | 89.587 | 82.901 |
| gcc | 1 | 3 | 8.918 | 9.747 | 112.138 | 102.591 |
| gcc | 1 | 63 | 11.513 | 15.730 | 86.862 | 63.572 |
| clang | 0 | 1 | 24.754 | 30.400 | 40.398 | 32.895 |
| clang | 0 | 3 | 18.207 | 24.865 | 54.923 | 40.217 |
| clang | 0 | 63 | 15.034 | 19.916 | 66.517 | 50.212 |
| clang | 1 | 1 | 11.346 | 11.936 | 88.137 | 83.778 |
| clang | 1 | 3 | 9.395 | 9.546 | 106.439 | 104.758 |
| clang | 1 | 63 | 11.843 | 14.976 | 84.435 | 66.771 |

## Tests
- 1,048,576 randomized shading/destination-mask/blend comparisons per compiler against the existing CPU shade equations.
- Enhanced GP0, 504 blend/mask sequences, perspective, native DMA recovery, 14 rasterizer groups, 16 tagged 1920x1440 parallel cases, Japanese retail quicksave and 120-frame startup verified on both builds.
- Initial test_r39 invocation omitted the required original executable argument; rerun with authenticated P69.EXE passed (see logs).
- Existing 60 FPS/clock and preference menu logic unmodified; no retail campaign performance claim. Complete test suite not rerun. Separate CD audio tracks not present.
- Persistent enhanced surfaces, cross-packet enhanced batching and deferred readback remain outstanding. Higher resolution and True Color still cost additional CPU time and memory bandwidth. Mixed timing improvements are not a universal gain.


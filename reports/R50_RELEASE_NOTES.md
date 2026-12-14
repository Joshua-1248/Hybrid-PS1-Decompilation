# R50 — narrow enhanced texture synchronization

R49 baseline. Software remains default. No change to shader math, CPU rasterization, native GPU primitive batching, guest logic or original reference code. New original host dependency planner validates the actual affine grid reciprocal and conservatively includes one extra texel on either side of the vertex V range; maps texture-window band bits exactly and includes CLUT. Perspective, unaligned pages and uncertain data use full-page synchronization. `HYBRID_GL_HIGH_NARROW_DEPS=0` restores R49 policy. `HYBRID_GL_AUDIT=1` reports band checks omitted and narrowed draws.

Both compilers: 20,000 randomized dependency layouts and 2,623,438 mapped rows; 120 frame/VRAM hash comparisons per policy against Software. Focused texture update workload uploads 6,103,040 bytes with full policy and 1,278,464 with narrowed policy (79.05% reduction); 1,720 band checks omitted across 120 draws. This is not a FPS improvement claim. 256 visual matrix hashes and 46 timed comparisons match R49. Both enhanced, blend/mask, perspective, native DMA recovery and retail quicksave tests passed. Changed host object(s) recompiled and game executables relinked with the existing generated objects. No commercial assets or additional third-party code bundled; existing notices preserved.

## FPS audit
Medians of three runs of the same mixed rendering workload, with Xvfb, Mesa llvmpipe and two GL/raster threads; not physical GPU or retail campaign measurements. Software timings vary despite no Software rasterizer changes. gl=0 Software; gl=1 compute. Mask bits: 1 WR3D, 2 True Color, 4 disable dithering, 8 disable affine, 16 disable warping, 32 crack fix. Full GPU-resident enhanced framebuffer, batching and deferred readback remain outstanding. Non-raster options and full regression suite not audited.

| Compiler | gl | Viewport | mask | R49 FPS | R50 FPS | R50 ms |
|---|---:|---|---:|---:|---:|---:|
| gcc | 0 | 960x720 | 0 | 344.564 | 334.790 | 2.987 |
| gcc | 0 | 960x720 | 1 | 64.683 | 83.398 | 11.991 |
| gcc | 0 | 960x720 | 2 | 352.437 | 345.856 | 2.891 |
| gcc | 0 | 960x720 | 3 | 70.054 | 75.631 | 13.222 |
| gcc | 0 | 960x720 | 4 | 365.195 | 360.944 | 2.771 |
| gcc | 0 | 960x720 | 5 | 79.368 | 66.129 | 15.122 |
| gcc | 0 | 960x720 | 9 | 62.461 | 68.330 | 14.635 |
| gcc | 0 | 960x720 | 17 | 62.543 | 75.832 | 13.187 |
| gcc | 0 | 960x720 | 33 | 64.757 | 74.908 | 13.350 |
| gcc | 0 | 960x720 | 63 | 61.448 | 65.193 | 15.339 |
| gcc | 1 | 960x720 | 0 | 249.528 | 276.501 | 3.617 |
| gcc | 1 | 960x720 | 1 | 42.099 | 36.124 | 27.682 |
| gcc | 1 | 960x720 | 2 | 344.679 | 328.989 | 3.040 |
| gcc | 1 | 960x720 | 3 | 34.771 | 35.187 | 28.420 |
| gcc | 1 | 960x720 | 4 | 276.438 | 315.578 | 3.169 |
| gcc | 1 | 960x720 | 5 | 44.718 | 43.254 | 23.119 |
| gcc | 1 | 960x720 | 9 | 36.864 | 37.917 | 26.373 |
| gcc | 1 | 960x720 | 17 | 57.148 | 59.498 | 16.807 |
| gcc | 1 | 960x720 | 33 | 53.855 | 52.379 | 19.092 |
| gcc | 1 | 960x720 | 63 | 47.406 | 50.129 | 19.949 |
| gcc | 1 | 1920x1440 | 1 | 12.118 | 12.649 | 79.058 |
| gcc | 1 | 1920x1440 | 3 | 10.203 | 10.557 | 94.720 |
| gcc | 1 | 1920x1440 | 63 | 16.421 | 14.584 | 68.568 |
| clang | 0 | 960x720 | 0 | 262.575 | 279.305 | 3.580 |
| clang | 0 | 960x720 | 1 | 59.440 | 59.379 | 16.841 |
| clang | 0 | 960x720 | 2 | 276.721 | 248.329 | 4.027 |
| clang | 0 | 960x720 | 3 | 51.209 | 51.154 | 19.549 |
| clang | 0 | 960x720 | 4 | 284.687 | 191.714 | 5.216 |
| clang | 0 | 960x720 | 5 | 71.910 | 57.436 | 17.411 |
| clang | 0 | 960x720 | 9 | 61.494 | 61.200 | 16.340 |
| clang | 0 | 960x720 | 17 | 74.242 | 72.449 | 13.803 |
| clang | 0 | 960x720 | 33 | 74.755 | 65.642 | 15.234 |
| clang | 0 | 960x720 | 63 | 46.095 | 56.437 | 17.719 |
| clang | 1 | 960x720 | 0 | 269.233 | 263.013 | 3.802 |
| clang | 1 | 960x720 | 1 | 38.885 | 38.130 | 26.226 |
| clang | 1 | 960x720 | 2 | 266.970 | 276.093 | 3.622 |
| clang | 1 | 960x720 | 3 | 33.484 | 34.832 | 28.709 |
| clang | 1 | 960x720 | 4 | 264.649 | 253.346 | 3.947 |
| clang | 1 | 960x720 | 5 | 40.906 | 43.525 | 22.975 |
| clang | 1 | 960x720 | 9 | 37.969 | 34.115 | 29.312 |
| clang | 1 | 960x720 | 17 | 55.515 | 54.176 | 18.458 |
| clang | 1 | 960x720 | 33 | 49.624 | 49.960 | 20.016 |
| clang | 1 | 960x720 | 63 | 42.268 | 41.411 | 24.148 |
| clang | 1 | 1920x1440 | 1 | 13.105 | 12.980 | 77.044 |
| clang | 1 | 1920x1440 | 3 | 10.242 | 10.627 | 94.102 |
| clang | 1 | 1920x1440 | 63 | 14.324 | 14.527 | 68.835 |

## Retail startup
- gcc renderer requested 0: 58.15 FPS (120 frames; hardware falls back to Software).
- gcc renderer requested 1: 58.21 FPS (120 frames; hardware falls back to Software).
- clang renderer requested 0: 58.11 FPS (120 frames; hardware falls back to Software).
- clang renderer requested 1: 58.18 FPS (120 frames; hardware falls back to Software).
Retail assets used only locally. Separate CD audio tracks are absent. Physical GPU and actual campaign FPS remain unverified.

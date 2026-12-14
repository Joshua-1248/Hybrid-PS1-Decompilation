# R52 — paired enhanced OpenGL scheduling

R51's two-triangle GP0 batch previously rejected the row scheduler. R52 removes that restriction, constructs two independent bounded row/schedule tables in a single immutable combined upload, and uses a per-triangle dispatch shape. Each of the 18 paired color/layout keys has a separate whole-union CPU parity gate; four keys exercised in the combined quad sweep. The original compact-only modes remain available. Replay, texture feedback, destination-dependent draws, corrected geometry and unsupported primitives remain excluded from this batch path. The CPU surfaces remain authoritative at every GP0 packet boundary. No new third-party code; all existing notices, original reference/generator and src files retained. Incremental host recompilation and relinking for both GCC and Clang, using existing generated objects. Software remains default. Both experimental switches remain opt-in.

Enable with `HYBRID_GL_HIGH_QUAD=1 HYBRID_GL_HIGH_SCHEDULE=1 HYBRID_GL_AUDIT=1 ./bin/hybrid_pc_gcc` and select Hardware + Window-Resolution 3D. On a software driver the production frontend falls back to Software. Audit adds scheduled paired draws and avoided workgroups.

## Quad FPS audit

Median of three 12-frame timed runs, eight moving quads per frame, 960x720. Policy 0=Software, 1=ordinary GL, 2=quad batching, 3=row scheduling, 4=both. Mesa llvmpipe, Xvfb, two GL/raster threads. Not actual physical GPU or campaign FPS. Some configurations are slower than scheduling alone.

| Compiler | Policy | True Color | FPS | ms | Readbacks |
|---|---:|---:|---:|---:|---:|
| gcc | 0 | 0 | 57.260 | 17.464 | 0 |
| gcc | 0 | 1 | 68.253 | 14.651 | 0 |
| gcc | 1 | 0 | 37.604 | 26.593 | 576 |
| gcc | 1 | 1 | 34.897 | 28.656 | 576 |
| gcc | 2 | 0 | 40.023 | 24.986 | 288 |
| gcc | 2 | 1 | 35.906 | 27.850 | 288 |
| gcc | 3 | 0 | 44.977 | 22.234 | 576 |
| gcc | 3 | 1 | 45.591 | 21.934 | 576 |
| gcc | 4 | 0 | 45.110 | 22.168 | 288 |
| gcc | 4 | 1 | 40.189 | 24.882 | 288 |
| clang | 0 | 0 | 57.326 | 17.444 | 0 |
| clang | 0 | 1 | 56.930 | 17.566 | 0 |
| clang | 1 | 0 | 38.724 | 25.824 | 576 |
| clang | 1 | 1 | 34.442 | 29.035 | 576 |
| clang | 2 | 0 | 39.576 | 25.268 | 288 |
| clang | 2 | 1 | 34.563 | 28.932 | 288 |
| clang | 3 | 0 | 45.561 | 21.948 | 576 |
| clang | 3 | 1 | 36.392 | 27.479 | 576 |
| clang | 4 | 0 | 43.213 | 23.141 | 288 |
| clang | 4 | 1 | 43.662 | 22.903 | 288 |

Each compiler completed 288 reference frames under each of five policies (1,152 GPU-vs-CPU frame and native VRAM comparisons), 960x720 and 1920x1440, both color modes, with zero unexpected pixel mismatches. Combined correctness sweep: 156 committed pairs, four first-use checks, 160 paired readbacks, 262 scheduled paired triangle dispatches and 296,346 avoided workgroups. In the timed combined workloads, 552/648 paired scheduled draws avoided 156,750/317,238 groups (ordinary/True Color); 288 readbacks per color, down from 576. Dedicated first scheduled-pair valid-value corruption test retained the CPU result for all 12 frames. Combined True Color quicksave/next-frame replay passed. Existing enhanced render test and retail quicksave passed both compilers. The additional 128 visual-option matrix results matched R51 exactly. First fault-test compilation had a duplicate main definition; corrected the test-only embedding guard and reran successfully. The full regression suite and non-raster enhancement performance audit were not run. Physical GPU and campaign performance remain unverified.

## Retail startup
- gcc renderer 0: Frames presented: 120 in 2.08 s (57.81 fps), guest vblanks 120, audio samples 88187
- gcc renderer 1: Frames presented: 120 in 2.07 s (57.91 fps), guest vblanks 120, audio samples 88187 (Hardware requested, Software fallback)
- clang renderer 0: Frames presented: 120 in 2.07 s (57.93 fps), guest vblanks 120, audio samples 88187
- clang renderer 1: Frames presented: 120 in 2.07 s (57.86 fps), guest vblanks 120, audio samples 88187 (Hardware requested, Software fallback)

# R106 — Enhanced GPU residency and corrected batching

## Implementation

- Admit independently verified subpixel, perspective, and mixed ordinary/corrected polygons into the existing bounded enhanced run. Preserve source texture/CLUT dependency checks, packet order, clipping, color formats, and existing CPU fallback. Destination-dependent masking, semi-transparency, speculative seam expansion and feedback still use the existing ordered paths. Perspective shader batches now set and reset their own output/plan bases and subpixel grids. Corrected batches have their own first-use parity gates, separately from ordinary affine layouts.
- For at least four independent draws, when the union of the final bounding boxes is substantially smaller than the packed intermediate results, clear a bounded GPU overlay using optional OpenGL 4.3 `glClearBufferSubData`. Each compute invocation writes only its own valid pixel; later draws overwrite earlier valid pixels in original order, with storage barriers between dispatches. Transparent and rejected pixels do not modify earlier output. The overlay uses one 32-bit native pixel/validity word, plus an RGB word for True Color, with a final atomic UV-ambiguity flag. No intermediate polygon output is downloaded. The whole final region is checked before committing, and a first-use gate compares the entire rectangle to the CPU implementation. Malformed data fails closed. An ambiguous perspective sample rejects the entire transaction without permanently disabling a valid backend. Other runs retain the existing packed path.
- Add corrected-batch/overlay audit counters and optional A/B switches (`HYBRID_GL_CORRECTED_BATCH=0`, `HYBRID_GL_HIGH_RESIDENT=0`). No changes to Software renderer algorithms, geometry hole policy, guest timing, game logic, retail/reference source or historical matching counts. No new dependencies. Existing native 128-job runs are retained.

## Verification

Build normal executables with existing generated AOT from authenticated Japanese retail files (P69.EXE SHA-256 `968f3ed561728c4212b44a3593fcf4d5331f9858a6a482e78ba8581bb5b32401`; SLPS_011.02 SHA-256 `b909e1b1edf50800a5d0f7e117d85f44f34a2be6b45fc8aebec41e3d672fa6a6`). Host changes recompiled and both executables relinked. AOT generated from the same inputs in R105 reused; no new AOT matching claim. All tests executed through real OpenGL using Mesa llvmpipe via Xvfb, not a physical GPU. Both compilers completed all four listed suites with exit code zero.

Per compiler: 144 timed byte-exact frame/VRAM comparisons (three configurations, four correction styles, two color modes and six repetitions); 48 mixed varying-UV fixtures with varied run sizes and a subsequent independent draw; injected malformed output replay; injected overlay ambiguity replay without disabling the backend. R104 actual model packet test: 144 complete pixel comparisons; R105 native DMA: 512 planner tests, nine boundary fixtures at both run limits, 800-triangle per-limit benchmark, 200-triangle capacity crossing, injected and corrupted readback failure tests. R58: 44 exact scene comparisons at each of three modes (software reference, pair, long-run); benchmark hashes; malformed long-run replay; True Color quicksave/restore and exact next DMA replay. No unexpected parity failures.

The 72-triangle timed fixtures are deliberately overlapping and use controlled projected depth/UV metadata. For style 2 (perspective + subpixel), R105-style individual path vs R106 overlay:

| Metric | Standard color | True Color |
| --- | ---: | ---: |
| Readbacks | 72 -> 6 | 72 -> 6 |
| Bytes | 18,679,104 -> 5,178,624 | 41,948,928 -> 10,357,224 |
| Reduction | 72.28% | 75.31% |

Corrected batching alone (no overlay) reduced calls to six but increased the bytes in this fixture to 39,890,880 / 89,929,440. The overlay is therefore important. Across the eight correction/color combinations, R106 overlay reduced downloaded bytes versus the former individual path for both compilers. Wall-clock performance was mixed versus R105-style individual rendering on llvmpipe; the raw draw-only times are in the logs. Tests were run concurrently on the same host and are not physical-GPU benchmarks. The overlay's reductions depend on scene overlap and admission. Non-overlapping or destination-dependent primitives may receive no benefit.

## Reproduce

```
make generate BASEROM=/path/to/JP/STARTUP/P69.EXE
make -j4 CC=gcc BUILD=build/gcc BOOTROM=/path/to/JP/SLPS_011.02 binary build/gcc/test_r106_corrected_batch build/gcc/test_r104_model_gl build/gcc/test_r105_resident_dma build/gcc/test_r58_run
xvfb-run -a env LIBGL_ALWAYS_SOFTWARE=1 build/gcc/test_r106_corrected_batch
xvfb-run -a env LIBGL_ALWAYS_SOFTWARE=1 build/gcc/test_r104_model_gl
xvfb-run -a env LIBGL_ALWAYS_SOFTWARE=1 build/gcc/test_r105_resident_dma
xvfb-run -a env LIBGL_ALWAYS_SOFTWARE=1 build/gcc/test_r58_run
```

Repeat using Clang. The production detector still rejects software GL as physical hardware acceleration. On the user's physical GPU, use the normal executable and `HYBRID_GL_AUDIT=1`, compare identical scenes and settings. The existing guest/display pacing was not altered.

## Remaining work

Full-frame GPU residency (including destination-dependent blending, mask and feedback operations), removing CPU native mirror work, small-polygon admission, GPU-native frame extraction/presentation, GPU post-processing, actual gameplay and physical hardware profiling remain outstanding. The current CPU mirror is intentionally retained to ensure native VRAM, textures, guest reads and save states remain authoritative. The original Geometry Holes model mitigation is unchanged. No third-party renderer code was imported; existing DuckStation SPU-table provenance concern remains open. This private build is not public-release clearance.

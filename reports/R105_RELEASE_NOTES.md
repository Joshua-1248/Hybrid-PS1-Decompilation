# R105 — Bounded GPU-resident native DMA runs

R105 is a first step in the GPU residency migration, not a full GPU-resident framebuffer or a direct presentation renderer. The original Software backend, R104 model silhouette mitigation, original instruction-level execution and 59.94 Hz guest pacing remain intact. No new decompilation matching claims.

## Implementation

* Extend verified-only native triangle DMA2 runs to 128 jobs (previously 16). Keep ordered GPU writes in the existing native VRAM SSBO, synchronize all needed texture/destination bands before dispatch, and gather only final destination regions on return to CPU-visible operations. The new planner covers dirty regions using at most 16 disjoint 32-row strips. Padded pixels read by the gather are explicitly synchronized. No intermediate per-triangle output is written for long runs. Short transactions retain the earlier implementation. The work limit remains bounded, and unsupported draws, first-use mode verification, GP0 read/transfers, invalid DMA termination, and other existing boundaries drain the queue. A failed transaction replays the original CPU operations in order. First gather still needs a CPU comparison before committing.
* `HYBRID_GL_NATIVE_RUN=16` restores the original native DMA limit for A/B tests. The existing enhanced path is unchanged, including its own 16-job limit, destination-dependent fallbacks, native CPU mirror and CPU presentation. The new 128-job path still dispatches each triangle separately; it is not a batched vertex draw.
* Add GL vendor/renderer/version at initialization, native long-run commits/readback byte diagnostics, and optional CPU polygon loop/bounding-box workload counters under `HYBRID_GL_AUDIT=1`. CPU counters include first-use checks and fallback replay; count candidate bounding-box pixels, not actual pixels, and exclude non-triangle operations. These counters are host-only and do not affect guest saves or timing. The prior phase and readback timing reports remain available.

## Tests

Both GCC and Clang freshly built against authenticated Japanese P69.EXE and SLPS_011.02. R105 startup string confirmed in the new binaries. Retail and temporary AOT build inputs are not bundled as standalone files. Mesa llvmpipe via Xvfb; no physical GPU available.

Initial benchmark: 800 overlapping, eligible native triangles, 56 -> 8 readbacks and 4,729,696 -> 1,021,952 bytes for both compilers. GCC elapsed 65.225 -> 52.639 ms; Clang 58.347 -> 46.373 ms. Expanded repeat: GCC 59.741 -> 51.916 ms, Clang 57.429 -> 62.122 ms. Wall time is noisy and not a guaranteed improvement; transfer reductions reproduced exactly.

Per compiler: 512 deterministic strip plans; nine DMA boundary fixtures compared to software at both 16 and 128 limits; 800 benchmark triangles at each limit with exact framebuffer comparisons; 200-triangle capacity crossing (13 -> 2 readbacks, zero CPU native raster loops for warmed GPU cases); injected readback error after 101 dispatches replayed exact VRAM; corrupted first gather passed CPU retention/replay. 144 R104 model GL comparisons (native, enhanced, enhanced precision corrections) pass, and R36's original DMA test suite passes at the legacy 16 limit, including quicksave/restore, 16 boundary cases, six extended cases, injected error, and corrupt first gather. See individual logs.

## Reproduce

```
make generate BASEROM=/path/to/JP/STARTUP/P69.EXE
make -j4 CC=gcc BUILD=build/gcc BOOTROM=/path/to/JP/SLPS_011.02 binary build/gcc/test_r105_resident_dma build/gcc/test_r104_model_gl build/gcc/test_r36_dma
xvfb-run -a env LIBGL_ALWAYS_SOFTWARE=1 HYBRID_GL_AUDIT=1 build/gcc/test_r105_resident_dma
xvfb-run -a env LIBGL_ALWAYS_SOFTWARE=1 build/gcc/test_r104_model_gl
xvfb-run -a env LIBGL_ALWAYS_SOFTWARE=1 HYBRID_GL_NATIVE_RUN=16 build/gcc/test_r36_dma
```
Repeat with Clang. Software GL is allowed by the test harness, not by the production hardware detector. For local game diagnostics launch the normal R105 executable with `HYBRID_GL_AUDIT=1` and compare identical settings/scenes. The 59.94 Hz frontend pace can mask a speed difference. No game speed or frame pacing change was made.

## Outstanding

Native CPU authority outside bounded runs, small triangle admission, high-resolution GPU surface residency, elimination of the native CPU mirror, GPU-resident presentation, timing-aware semantic room/model integration, physical GPU profiling and actual campaign verification. This revision does not establish that actual gameplay is faster. Geometry Holes behavior unchanged from R104. Public distribution remains subject to the provenance and release compliance review in SOURCE_PROVENANCE.md and RELEASE_COMPLIANCE.md.

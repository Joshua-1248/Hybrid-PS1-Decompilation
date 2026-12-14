# R107 — Experimental native mirror acceleration

## Scope

R106's enhanced run still calls `native_triangle` for each polygon to update guest-visible VRAM. R107 optionally probes the existing native GL backend after an enhanced run has completed, then reuses its verified ordered batch path for affine non-True-Color geometry. It does not reinterpret enhanced pixel samples as native pixels. The original native sample grid and fixed-point gradients are preserved. Any run containing seam, warp, perspective, near-recovered or otherwise ineligible native geometry uses the original mirror path. Native shader first-use and gathered-region first-use checks remain in place; unsuccessful submissions replay the remaining native jobs with high-surface writes suppressed. The guest still sees complete native VRAM at the synchronous DMA boundary. Normal renderer behavior is unchanged unless `HYBRID_GL_NATIVE_MIRROR=1` is explicitly requested. Audit counters report CPU mirror loops, native mirror GPU batches and native mirror GPU triangles.

This is a targeted experiment, NOT a full-frame residency or direct-presentation implementation. The native GPU batch still needs an additional CPU-visible result transfer, and the enhanced host surface remains CPU-authoritative. It is not a measured gameplay FPS improvement. No geometry-hole, guest timing, software rasterizer, game behavior or historical matching changes.

## Reproduction

```
make generate BASEROM=/path/to/JP/STARTUP/P69.EXE
make -j4 CC=gcc BUILD=build/gcc BOOTROM=/path/to/JP/SLPS_011.02 binary build/gcc/test_r107_native_mirror build/gcc/test_r106_corrected_batch
xvfb-run -a env LIBGL_ALWAYS_SOFTWARE=1 LP_NUM_THREADS=2 build/gcc/test_r107_native_mirror
xvfb-run -a env LIBGL_ALWAYS_SOFTWARE=1 LP_NUM_THREADS=2 HYBRID_GL_NATIVE_MIRROR=0 build/gcc/test_r106_corrected_batch
```

Use Clang and `build/clang` for the second compiler. Both retail source inputs were extracted locally and authenticated: P69.EXE SHA-256 `968f3ed561728c4212b44a3593fcf4d5331f9858a6a482e78ba8581bb5b32401`; SLPS_011.02 SHA-256 `b909e1b1edf50800a5d0f7e117d85f44f34a2be6b45fc8aebec41e3d672fa6a6`. No retail files or private generated AOT tree are included. All timing results are synthetic, software OpenGL (Mesa llvmpipe) and subject to concurrent build/test load. The initial GCC test compilation failed due to a nested test main macro; the fixture inclusion was corrected, and the GCC rerun compiled and passed.

## Physical GPU A/B

Use identical save, scene, video options and executable for each run. Enable Hardware and Window-Resolution 3D; for this experiment turn off True Color and precision correction. `HYBRID_GL_AUDIT=1 HYBRID_GL_NATIVE_MIRROR=0 ./hybrid_pc_gcc` is baseline; change `0` to `1` for the experiment. Compare guest, readback and presentation time, not just capped FPS. The production GL device detector remains unchanged. True Color and actual corrected geometry still use their existing paths.

## Licensing

Independently authored changes to the existing Hybrid backend and local tests only. No DuckStation code imported. Preserve prior source notices and credits. The prior SPU table provenance and game-derived code distribution issues remain open. Private development build, not cleared for public distribution.

## Observed results

Both GCC and Clang normal binaries were freshly built using authenticated Japanese inputs. Both mirror suites completed 54 byte-exact complete-frame/native-VRAM comparisons (108 combined). Each compiler recorded 121 -> 5 CPU mirror raster loops, 9 GPU batches / 116 GPU triangles, and 14 -> 23 readbacks across nine affine scenes. All nine True Color and nine precision-corrected timed fixtures declined the native mirror experiment. GCC draw times for the nine affine scenes: 588.241 -> 678.131 ms; Clang: 348.680 -> 369.597 ms. Concurrent build/test load and the software driver limit these timings; they do not demonstrate a speedup. Both R106 regression suites passed 144 timed frame comparisons plus 48 mixed UV fixtures and two injected failure/ambiguity cases per compiler, with the experimental native mirror disabled. The R107-specific replay-on-GL-error path has not received its own injected fault test. See raw logs and exit status files in `reports/R107_video/`.

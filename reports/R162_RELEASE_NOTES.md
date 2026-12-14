# R162 — Contiguous ordered batch uploads (full Linux build checkpoint)

Baseline: user-supplied R161 source and Linux executable archive. R162 targets host GL submission overhead in the ordered paired and True 3D depth paths. The actual Fusion Cannon/Dragonfire Launcher rapid-fire gameplay benchmark is still outstanding.

## Implementation

- Reserve a 16 KiB maximum job prefix in the existing tile-list allocation. At flush, copy only the live jobs into the tail of that prefix and upload the live job and tile records together in one data-bearing `glBufferData`. R161 orphaned the buffer and populated it using two `glBufferSubData` calls. No tile-list copy, padding upload, shader ABI, job order, dispatch geometry, texture snapshot, depth or blend changes. Tile allocation failure and surface-discard teardown free the base allocation, not the interior list pointer.
- Default on. `HYBRID_GL_BATCH_UPLOAD=0` restores the R161 upload call sequence for diagnostic A/B testing. Existing R161 cached shaders, GPU defaults and compatibility controls are unchanged. True 3D Rendering and Full Vertical Look remain optional.
- Revision label and profile filename prefix advanced to R162 in source. No new matching-C promotions; retained historical handoff remains 229,424 / 458,788 bytes (50.0065%), reconfirmed by fresh retail AOT generation; no new C matching audit.

## Verification

- GCC and Clang compiled the production renderer, main and profiling frontend translation units separately. Both compiled and linked the retail-independent OpenGL regression executable.
- Real Mesa llvmpipe OpenGL 4.5 via SDL offscreen: six complete A/B comparisons per compiler, with ordinary paired and True 3D depth paths, 1/32/33 textured overlapping jobs, 1x/2x enhanced surfaces, three blend modes, mixed opaque/semitransparent/transparent texels and True Color. Native VRAM, native RGB, enhanced 15-bit and enhanced RGB buffers all compare byte-for-byte. Each case also requires nontrivial output and active ordered batches, not a software fallback. The 33-job submission produces two batches.
- Instrumentation on the actual batch buffer: 1 data store plus 2 subdata calls per R161 batch, versus 1 populated data store and 0 subdata calls per R162 batch. Eight batches per A/B variant across six cases, 24 upload API calls -> 8, same bytes and dispatch geometry. This is a submission-call reduction, not a measured 3x speedup.
- Test logs and executable SHA-256 values are in `reports/R162/`. No physical NVIDIA hardware test, real gameplay FPS measurement, all existing regression targets, or full matching PS1 rebuild performed.

## Full build recovery and local rebuild

The original R161 archive did not contain the retail generation inputs. The user subsequently provided both extracted retail disc archives. Both Japanese executables match the generator's expected SHA-256 values exactly. Fresh main and startup AOT code, and micro blocks, were generated using the unchanged R162 generator. The canonical target remains Japanese 5.877; European files were used only to prepare regional assets for private testing. Both normal game and profiling executables were freshly linked using GCC and Clang with the original build flags. See `reports/R162/full_build/` for hashes, logs and tests. The first GCC startup test mistakenly mounted the README-only `bin/game` directory; that setup issue was corrected and the test repeated with all 514 prepared files. Both corrected boot regression results are required to pass before packaging. No original game assets or generated AOT source/object trees are included. This is a private development checkpoint, not a public-rights clearance.

With the verified original Japanese 5.877 files placed in the indicated paths, from the project root run:

```sh
make -j"$(nproc)" all CC=gcc BUILD=build/gcc
make -j"$(nproc)" profile CC=gcc BUILD=build/gcc
make -j"$(nproc)" all CC=clang BUILD=build/clang
make -j"$(nproc)" profile CC=clang BUILD=build/clang
cp build/gcc/hybrid_pc bin/hybrid_pc_gcc
cp build/clang/hybrid_pc bin/hybrid_pc_clang
cp build/gcc/hybrid_pc_profile bin/hybrid_pc_profile_gcc
cp build/clang/hybrid_pc_profile bin/hybrid_pc_profile_clang
```

The equivalent full build commands were verified with explicit paths to the authenticated retail files. `tools/generate.py` checks the retail P69.EXE SHA-256. Retail-independent checks can be run without any original game media:

```sh
LIBGL_ALWAYS_SOFTWARE=1 SDL_VIDEODRIVER=offscreen make test-r162-upload CC=gcc BUILD=build/gcc
LIBGL_ALWAYS_SOFTWARE=1 SDL_VIDEODRIVER=offscreen make test-r162-upload CC=clang BUILD=build/clang
```

The two precompiled test executables in `bin/renderer_tests/` can also be used with the same environment. They are not the playable game. After a full build, use the normal profiler executable for the same rapid-fire benchmark and return the `hybrid_r162_profile_frames.csv` and `hybrid_r162_profile_gpu.csv` files. No opt-in setting is required for the new upload path.

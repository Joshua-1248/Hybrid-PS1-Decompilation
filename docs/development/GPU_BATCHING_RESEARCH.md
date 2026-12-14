# Hybrid PC — ordered paired OpenGL batching

## Provenance

Independent Claude-assisted branch `R158-Claude-GL01`, based on the canonical R158 archive (SHA-256 `f4a5b5f4ac2171903f7b3c07d3c91e8b3c635387684c93c1246ca5dcf6790b00`). Reviewed against the R158 archive and the supplied patch and reports. This note is a candidate for the eventual GitHub `docs/development/` tree, not a claim that the branch has been merged.

## Architecture

The branch queues at most 32 paired native/enhanced triangle jobs within a DMA scope. A CPU-generated union of 8x8 destination tiles carries a 32-bit job mask per tile. Each shader lane owns a pixel and visits matching jobs in submission order, using the existing shading kernels with per-job parameters in an SSBO rather than per-triangle uniforms. This preserves ordered blending, coverage, mask tests, and dithering. Batches are flushed across other surface operations, uploads, DMA boundaries, perspective variants and capacity limits. The path defaults on; `HYBRID_GL_PAIR_BATCH=0` selects the prior route. Enhanced-only depth rendering is not covered by the paired batch implementation.

## Reported verification (Claude)

- 24-effect fixture: 48 -> 3 compute launches; 461,628 -> 58,832 workgroups; identical framebuffer and native VRAM hashes.
- 184 three-way cases (software, batched GL, per-triangle GL), 19 regression targets passed per compiler. The R154 and R157 instrumentation tests explicitly select the older per-triangle route.
- Mesa llvmpipe timings were noisy; no established physical-GPU or gameplay FPS gain. Fewer workgroups do not imply proportionally fewer shading operations because a lane can execute multiple jobs.
- Pass 362 strict full-image reconstruction reported identical to retail SHA-256 `968f3ed561728c4212b44a3593fcf4d5331f9858a6a482e78ba8581bb5b32401`; 229,424/458,788 matching C bytes (50.0065%) unchanged. No new matching promotions. The historical compiler execution blocker was resolved on an i386-compatible Linux host. The proposed classification of rotmatrix and rotmatrixyxz as handwritten assembly is not a banked promotion.

## Independent archive review

Both ZIPs passed CRC checks. No R158 files were removed. Production changes are confined to `new/gl_surface.inc`, `new/gl_surface.h` and `src/main.c` (revision label), plus Makefile, tests, binaries and reports. Both executable SHA-256 values agree with the supplied BUILD_HASHES.txt and ZIP permissions are executable. The patch was normalized to remove absolute source paths, applied to a pristine R158 extraction, and all seven affected source/build/test files were byte-identical to the full Claude archive. No independent build, GPU execution, or historical matching rebuild was performed in this review.

## Integration gates

1. Fix or test surface recreation while the GL context remains alive: `pb_admit()` initializes `pb.mask`, `pb.list`, `pb.tw` and `pb.th` only once, and `glr_discard()` does not call `pb_destroy()`. `gpu_window_prepare`'s surface recreation route can change `rg.w/rg.h` without resetting the batch allocation. Reallocate on dimension change or release batch storage when the enhanced surface is discarded; also check `pb_mark()` success instead of silently accepting partial coverage. Test small -> large -> small resolution, True Color toggling and Quickload with pending jobs.
2. Verify deferred failure handling: `glr_native_run_finish()` checks `ng.disabled` before `rg_scope_close()` (which can flush the batch and set `ng.disabled`). Ensure failures discovered during flush cannot be committed as successful native readbacks. Exercise fault injection for failed batch dispatch and recovery of both surfaces. Recheck disabled state after an admission-triggered flush.
3. Run physical-GPU A/B benchmarks, including close-range Rapid Fire at the user's normal resolution, ordinary room/model rendering and both True 3D modes. Keep all existing visual quality and default acceleration behavior.
4. Extend ordered batching to enhanced-only and depth-aware routes only with independent parity tests. Preserve the user-confirmed R146 billboard behavior and R158 pickup filters. Keep genuine matching C separate from runtime adapters.
5. Retain the original reports and accurate contributor attribution. Do not publish proprietary retail data or compiler binaries without authorization.

## R159 integration and user-confirmed GL01 regression

The user observed flickering 3D models even with True 3D Rendering disabled, then confirmed that `HYBRID_GL_PAIR_BATCH=0` eliminated the flickering. This isolates the ordered paired path as necessary to the observed failure. Independent testing of unmodified GL01 reproduced a different enhanced frame (with identical native VRAM) when the same context grew from 640x480 to 1170x877 with an offset display region. The retained tile-map dimensions and ignored tile-mark result explain this demonstrated missing-coverage case. R159 releases the tile map on surface discard, rejects and rolls back incomplete tile jobs, flushes before native-run drop, and propagates deferred dispatch errors to native replay and enhanced-surface recovery. Both compilers pass 16 resize comparisons, 16 repeated retail-model frame comparisons (32 ordered batches in ordinary mode), six lifetime/color comparisons, injected-error recovery and a 20-case three-way batch smoke test. See `reports/R159_RELEASE_NOTES.md` and `reports/R159/logs/`. This is independent integration work based on Claude's batch architecture, not a claim that all physical GPU flicker has been solved. Live confirmation remains outstanding; the batch path stays enabled by default. Preserve this history when preparing the eventual public repository.

### R160 — profile-guided enhanced depth batching

R159 flickering stopped in the user test. R159 RTX 3060 capture showed 1,487,692 depth draws, so the GL01 ordered tile-job approach was extended to enhanced-only depth batches; ordinary pair batching remains intact. New batches preserve epochs and ordered per-pixel depth/shading while native-only transactions use independent surfaces. Eight depth A/B fixtures passed under both compilers in packed and SSBO coverage modes. 40-overlap fixture total dispatches 81 -> 44, output exact. Physical hardware and shader compatibility still require confirmation. See R160 release notes.

### R162 — contiguous batch submission

R161 destination cache remains in place. Use a reserved live-job prefix and the original tile list for a single populated buffer store. GCC and Clang direct GL A/B tests verify matching output and 3-to-1 upload API calls per batch. Full game build blocked by missing retail AOT inputs; no physical-GPU timing claim. See `reports/R162_RELEASE_NOTES.md`.

# R159 — Ordered paired batching integration and model visibility regression

## Baseline and scope

Integrates the independently Claude-assisted `R158-Claude-GL01` branch (source archive SHA-256 `1ff1f56ff4322cbc655fa2035d6b00ca69323458ff564c5e1f4e273bea750e57`). R158 remains the pre-batch comparison point. The user confirmed that GL01 model flicker occurs with True 3D off and disappears with `HYBRID_GL_PAIR_BATCH=0`. This establishes a batching dependency, but does not prove which specific fault caused every live artifact.

## Corrections

- Release the paired tile masks, tile list and dimension metadata whenever the enhanced surface is discarded; initialize them using the new dimensions on subsequent admission. GL01 allocated these once per context and silently failed to cover parts of larger surfaces.
- Check both native and enhanced tile-mark operations. If either rejects the proposed job, undo only its job bit, flush the accepted jobs, and let the existing non-batch route handle the rejected job. Never accept partially recorded coverage.
- Treat a deferred batch dispatch failure as sticky until surface release. Recheck error state after scope closure and admission flushes; refuse invalid enhanced presentation or readback, and use existing native replay. Recreate the enhanced surface from authoritative native pixels on subsequent preparation. The native GPU transaction may remain disabled after a driver error; it is not silently re-enabled with unverified contents.
- Flush pending batches before dropping a native run, including overwrite cases.
- Retain maximum GPU acceleration and ordered paired batching as default, with the existing explicit diagnostic opt-out. True 3D and Full Vertical Look remain off by default. No original gameplay or billboard math changed, and no matching-C promotions claimed.

## Independent results

- Unmodified GL01 offset/resize fixture: exact native VRAM but different enhanced frame at 1170x877 after 640x480, with batching enabled. See `R159/logs/baseline-offset-resize.log` (expected exit 1). R159 passes 16 comparisons per compiler, including repeated enlargement/shrinkage and both True 3D modes.
- Authentic model projection and GT4 packet writer: 16 repeated-frame comparisons per compiler, alternating both display pages and window sizes. Four objects remain visible in each frame; full frame and native VRAM exact against unbatched, noncompact reference. True 3D off/optimized path issues 32 actual ordered batches per compiler. True 3D on uses its separate depth path, not the ordered paired path.
- Batch lifetime suite: 6 same-context size/color cases per compiler, plus injected dispatch error. Native replay matches, enhanced presentation rejected on failure, surface recreated afterward.
- GL01 three-way test `--smoke`: 20 cases per compiler, with 24 overlapping effects, scattered sprites, mid-DMA texture upload, flat quads and clip-area changes, across all blend modes. Software, batch and single-pair full frame/native VRAM match. Aggregate dispatches 76 vs 380 and workgroups 584868 vs 2943184 in the 20 batched/unbatched fixtures (not frame-rate measurements). The full 184-case matrix was reported by Claude for GL01; not rerun in full for R159.
- Existing R132 pair defaults, R146 2688 billboard depth cases, R152 GT3/GT4 depth transitions, R158 pickup filtering passed under GCC and Clang. See recorded logs and exit codes.
- Both Linux executables relinked from R159 source using generated objects in the recovered working tree; no fresh clean-room build claimed. Historical matching-C remains 229424/458788 bytes (50.0065%); no new strict PS1 executable rebuild performed in this revision.

All GL execution tests used Mesa llvmpipe under Xvfb. The reproduced resize mismatch is fixed, but the exact live model flicker on the user's physical GPU has not been verified. No physical GPU FPS improvement is claimed. This is a private development checkpoint; inherited rights/provenance review remains required. No original disc content, retail executable, generated build directory or historical compiler binary included.

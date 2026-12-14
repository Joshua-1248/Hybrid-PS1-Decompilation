# R48 — VRAM fill/copy and OpenGL destination mask performance

Baseline: exact R47 release archive. Host-only changes to `src/gpu.c`, `new/gl_high.inc`, new `new/visual_rows.h` and `new/gl_high_mask_pack.h`. Software remains default. Original references, generators, existing licenses and attribution preserved. Native VRAM remains authoritative. No commercial data, generated AOT source, build objects or saves redistributed.

GP0 02 fill now fills contiguous row spans and mirrors the completed native color into scaled rows once, rather than writing every native pixel and mirroring twice with Full True Color. Fill still ignores mask checks and wraps both axes. GP0 80–9F copy stages one native/enhanced row at a time, preserves original vertical overlap order, wraps both axes, and preserves mask bit checks/setting and full color. All four mask modes are retained. Mask-only enhanced OpenGL upload packing uses SSE2 32-lane signed narrowing and movemask, with scalar prologue, tail and portable fallback. Packing layout, upload byte count, GPU shader coverage and CPU authority are unchanged. No added external dependencies, code or driver distribution.

## Verification

- GCC and Clang: changed host objects compiled and executable relinked with unchanged generated objects. No clean-from-zero build claimed.
- 34 exact whole-surface hash sets per compiler against separately built R47 gpu.c: native VRAM, native full-color shadow, enhanced 15-bit and enhanced RGB surfaces. Test covers wrap, overlapping copies, masks, zero and maximum command dimensions, and scales 2,4,6, plus no enhanced surface.
- All 64 R47 raster enhancement masks compared under both compilers, Software and OpenGL: 256 matching display/native VRAM hash pairs. Mixed 960x720 benchmark timings freshly rerun with archived R47 test executables and R48 tests, median of three runs, no full-frame physical GPU or retail gameplay FPS inferred.
- 20,000 randomized staged-row operations and 20,000 mask layouts per compiler; repeated in scalar and ASan/UBSan builds. Separate mask benchmark verifies non-word-aligned spans and preserved padding.
- Existing test_r40_blend, test_r37_high, test_raster, test_gpu and retail test_quicksave passed both compilers. 120-frame retail executable startup passed both requested renderers per compiler (Hardware correctly fell back from llvmpipe). Japanese disc data used locally only.

## Focused timings

1920x1440 GP0 fill/copy pair, median of three 30-pair runs, excluding setup/hash: GCC native-color R47 6.061 ms -> R48 0.445 ms, full-color 14.139 -> 3.868 ms. Clang native-color 5.131 -> 0.409 ms, full-color 12.295 -> 4.604 ms. These are operation-level timings, not complete gameplay frames.

Mask packing benchmark: 150 plans, 1920x256 nominal input lanes per plan with varying span lengths and unaligned bit starts; median five runs. GCC 292.794 -> 3.476 ms; Clang 257.276 -> 3.495 ms. The input was a deterministic pseudo-random mask distribution; the old scalar branch cost depends on mask distribution. This does not measure GPU bandwidth, draw FPS or gameplay.

Actual mixed-scene measurements vary. R48 does not guarantee a speedup in every enhancement combination. All OpenGL tests use Mesa llvmpipe, not physical GPU. Complete regression suite, actual campaign performance and CD-audio playback not verified. No persistent enhanced GPU framebuffer, enhanced batching or asynchronous readback implemented in this revision. True Color without Window-Resolution 3D still rasterizes on CPU. Remaining priorities: enhanced synchronization and native True Color coverage, measured hardware gameplay.

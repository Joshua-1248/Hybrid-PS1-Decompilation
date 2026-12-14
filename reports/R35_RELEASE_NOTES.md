# R35 — Ordered native GP0 quad batching and FPS audit

Software remains default. Hardware (OpenGL) remains optional; native compute needs desktop GL 4.3+. R35 batches the two eligible, previously verified native triangles belonging to one GP0 quad. Both dependency sets are synchronized before the first dispatch; a shader-storage barrier preserves guest ordering between dispatches. Each dispatch writes to its own output-buffer range; one contiguous synchronous readback retrieves both rectangles, then CPU VRAM/shadow are committed in original order. CPU VRAM is never stale outside a GP0 packet. If either triangle is ineligible, unverified, enhanced geometry is enabled, or the transaction fails, the existing individual triangle path is used (compute is disabled on GL failure). No cross-packet deferral or asynchronous readback is claimed. Output storage increases from 2 to 4 MiB on both CPU and GL; readback bytes do not decrease, only calls. `src/gpu.c` has a small explicit host bridge/probe change; original CPU raster loop remains unchanged. New backend code resides in `new/`; reference, generator, generated AOT and previous notices unchanged.

## FPS — same synthetic workload (not gameplay)

Median of three 30-frame runs, eight untimed warm-up frames each. 12 native textured/blended quads (24 triangles) per synthetic 320x240 frame, including a GP0 clear; no guest execution, presentation, audio or frame pacing. Same harness compiled against R34 and R35. Mesa llvmpipe with LP_NUM_THREADS=2, Xvfb, sequential runs. Timing is host-dependent and short; no physical GPU present.

| Mode | R34 FPS (ms/frame) | R35 FPS (ms/frame) |
|---|---:|---:|
| GCC CPU | 468.729 (2.133) | 489.098 (2.045) |
| GCC GL/llvmpipe | 235.095 (4.254) | 238.766 (4.188) |
| Clang CPU | 445.040 (2.247) | 450.747 (2.219) |
| Clang GL/llvmpipe | 197.433 (5.065) | 225.552 (4.434) |

GCC GL +1.56%, Clang GL +14.24% in these runs; CPU timing differences may be noise, not a claimed software optimization. Every run yielded the same final VRAM hash `b693dd67a77fd826`. With warm-ups included, 2736 triangle submissions (12 first-use comparisons + 2724 commits) required 1380 readback calls instead of 2736 (49.56% fewer). 1356 batches; byte counts unchanged at 113115136 upload and 71803584 readback bytes. 560 separate full-VRAM quad hash checks per compiler passed, including overlap, mask, shading, blend, texture window and winding variants. In parity suite 310 batches, 670 readbacks instead of 980. Existing R34 140-sequence/10-cache-case suite and deliberate single-triangle mismatch gate also passed.

## Actual executable startup audit (not gameplay)

120 presented frames per run, JP executable SHA-256 968f3ed561728c4212b44a3593fcf4d5331f9858a6a482e78ba8581bb5b32401, Xvfb, SDL dummy audio, missing original disc files, default settings. Software: GCC 50.56 FPS (19.78 ms/frame); Clang 57.77 FPS (17.31 ms/frame). Hardware requested, rejected llvmpipe and fell back to Software: GCC 50.22 FPS (19.91 ms/frame); Clang 57.94 FPS (17.26 ms/frame). These are actual startup presentation rates, not gameplay or accelerated GPU rates. Prior R34 15-frame numbers are not directly comparable. Physical GPU and retail gameplay FPS unavailable.

## Verification

Both compiler builds incrementally recompiled changed GPU, frontend and GL backend objects and relinked; 14 raster groups, GPU/DMA, 426 menu layouts, 80 damage-indicator cases, geometry crack, 16 enhanced-rendering hashes unchanged from R34, SDL GL/ES readback and fallback passed. Complete suite, new live Hardware quickload, deliberate batched GL error injection, actual gameplay and physical GPU not tested. Source archive preserves prior source/notes and includes two refreshed native executables, no original game EXE, disc, generated AOT, build objects or additional dependencies. Existing licenses and attribution retained; no third-party rendering code imported.

Reproduce synthetic audit after generating/building with authenticated P69.EXE: `make BUILD=build/gcc CC=gcc build/gcc/test_r35_gl` then `LIBGL_ALWAYS_SOFTWARE=1 LP_NUM_THREADS=2 xvfb-run -a build/gcc/test_r35_gl`. Same for Clang; without forcing Mesa software the test may run on a physical GL 4.3+ GPU (test bypasses production software-driver rejection only). Next: cross-packet deferred readback requires comprehensive visibility boundaries and rollback; GPU high-resolution rendering and True Color remain pending.

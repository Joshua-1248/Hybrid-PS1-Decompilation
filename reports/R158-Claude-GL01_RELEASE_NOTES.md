# R158-Claude-GL01: ordered paired GPU batching

- **Base:** R158. Archive SHA-256 `f4a5b5f4…0b00` was verified, and the archive was extracted to an isolated copy.
- **Revision label:** `R158-Claude-GL01`. The owner assigns the canonical number.
- **Changed files:** see `patches/R158-Claude-GL01_ordered_pair_batch.patch`, a unified diff against pristine R158.
  - `new/gl_surface.inc`, `new/gl_surface.h`: the new batch path.
  - `tests/test_r159_pair_batch.c`: new test.
  - `tests/test_r154_dense_gl.c`, `tests/test_r157_uniform_gl.c`: these now pin the per-triangle route they characterise.
  - `Makefile`: new test target.
  - `src/main.c`: revision string.

## What changed

Paired native and enhanced triangles drawn inside one DMA run used to each launch their own compute dispatch, followed by a barrier whenever two of them overlapped. Now up to 32 consecutive pairs are queued and issued as one dispatch.

**How the batch works**
- The CPU builds a list of the 8x8 tiles, on both surfaces, that each job's conservative coverage plan touches. It reuses R154's plan cache. Each tile carries a 32-bit mask of the jobs that touch it.
- Each lane owns one destination pixel. It walks the jobs in submission order and runs the original, unchanged per-triangle kernel.
  - The kernel source is rewritten only so that it reads its parameters from the job buffer instead of uniforms.
  - Wide and non-wide enhanced variants can mix within one batch.
- As a result, the per-pixel read-modify-write order, blend modes, mask test and set, dither, the top-left rule and seam repair are all unchanged.

**When the batch is flushed**
- Before any other surface operation (scope use or close).
- Before any texture-snapshot upload or fresh native-band upload.
- At DMA end and at readback.
- On job-count overflow or a change of perspective variant.
- On a GL error the run is disabled, and the existing CPU replay restores exact native VRAM.

**Defaults and opt-out**
- On by default. `HYBRID_GL_PAIR_BATCH=0` restores the per-triangle dispatch.
- Draws outside a DMA scope keep the old path.
- No other default changed. True 3D and Full Vertical Look are untouched, and the R146 sprite geometry is untouched.

## Measurements

All measurements are on Mesa llvmpipe (LLVM 20.1.2, OpenGL 4.5 compatibility profile) under Xvfb. **No physical GPU was available, so there are no FPS claims.**

| Fixture (R150, 24 sustained effects) | R158 | GL01 |
|---|---:|---:|
| Compute launches | 48 | 3 |
| Workgroups | 461,628 | 58,832 (−87%) |
| Frame/VRAM hashes | e2386011… / bdb91428… | identical |

The R159 adversarial suite (184 cases) does the following:
- Its cases cover:
  - 1 to 40 overlapping quads;
  - all four blend modes;
  - mask set and check;
  - zero, opaque and semi-transparent texels;
  - native and True Color;
  - flat untextured quads;
  - scattered small sprites;
  - a VRAM upload into the texture page mid-list;
  - a draw-area change mid-list.
- Each case renders the same list three ways: software reference, GL batched, and GL per-triangle.
- Full frame and native VRAM are identical in every case.
- Totals across all cases:
  - Launches: 5,856 (per-triangle) vs 3,248 (batched).
  - Workgroups: 39.5M (per-triangle) vs 21.8M (batched).

R149 sustained-effect wall time per draw list (median ms, warm, glFinish-bracketed; 3 alternating runs each, raw logs in `logs/bench-*`):
- GCC:
  - Batching on: 669 / 665 / 759.
  - Batching off: 698 / 686 / 678.
- Clang:
  - Batching on: 655 / 687 / 745.
  - Batching off: 810 / 732 (third run killed).

On llvmpipe the wall-time difference is within noise. The real win is the 16x fewer launches and barriers and 7.8x fewer workgroups, which should matter far more on a physical GPU but has **not been measured**. To compare on real hardware, run `test_r149_rapid_effects` with and without `HYBRID_GL_PAIR_BATCH=0`.

## Regression results

19/19 pass on GCC 13.3 and 19/19 on Clang 18.1:
- r114
- r132
- r142
- r158_gather
- r158_pickup_filter
- r144
- r146
- r143
- r152
- r121
- r126
- r148
- r149
- r150
- r154
- r157
- r155
- r156
- r159

Notes:
- **r154 and r157 initially failed** with batching on. Their parity passed; what failed were assertions on per-triangle counters (tile-uniform uploads and uniform word deltas). Both now explicitly test the per-triangle route, which is still used outside a DMA scope and under the opt-out. Batched parity is covered by r159.
- The final GCC suite ran on the final source.
- The Clang suite ran before two later edits: a comment-only change in `gl_surface.inc` and the `main.c` revision string, which tests do not link. Both final executables were then rebuilt.
- **Not run:** live gameplay, Quickload during gameplay, deterministic retail replays. The A1 profiling capture, A3 and A4 were not implemented.

## Executables

- `bin/hybrid_pc_gcc`: `d66605b159598969ec76a4f24f9d241be61767b881e4cca3c771f973b0162274`
- `bin/hybrid_pc_clang`: `3b92bf1fc375a2bbb89d8edd0897f6ed8b5bb76cfe6d0d1124a217b077016a0e`

These were built from locally generated AOT using the authenticated JP inputs. No retail data, EXE or AOT source is included. Historical rights review still applies.

## Next targets

- Run on a physical GPU.
- Extend batching to the enhanced-only `glr_draw` route and to blits.
- Lift the 32-job limit using multi-word masks.
- A1 timer-query capture.

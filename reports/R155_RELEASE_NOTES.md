# R155 — Shared GTE projection and lighting optimization

Baseline: exact R154 source archive and retained GCC/Clang build trees. The R154 GL rasterizer, tile coverage planner, R146 user-confirmed billboard position/scale, and R152 model-depth policy are untouched. GPU acceleration remains enabled by default; True 3D and Full Vertical Look remain off by default. No gameplay or historical matching-C promotion.

## Changes

- The original UNR reciprocal uses a 257-entry seed table and two integer Newton refinements. Both refinements are a pure function of the normalized 16-bit denominator. R155 precomputes the exact 32,768 integer multipliers at first use, with 128 KiB static storage (previous seed table 257 bytes). The numerator multiplication, rounding, division-overflow check and saturation remain unchanged. No use of approximate floating-point reciprocals. No cross-command mutable guest state cached. First-use initialization costs more than R154; warmed measurements exclude that cost.
- The translated dot-product path shared by projection (RTPS/RTPT), MVMVA and colour-matrix lighting bypasses the two intermediate 44-bit accumulator wraps/checks only when `|translation| <= 2146697215`. Each signed 16-bit product has magnitude <= 2^30, so even the three-product sum is within signed 44-bit range at that bound. The fallback retains both original intermediate checks and wraps for larger translations. Final MAC/IR processing remains unchanged.
- RTPT now recognizes equality of the first two vertices as well as the previously handled final duplicates. All three FIFO shifts, projection metadata and final depth cue remain exact. Triple-normal lighting commands NCT, NCCT and NCDT reuse repeated normal arithmetic within a command, retaining all RGB FIFO pushes, accumulated flags, final MAC/IR and guest cycle accounting. No cross-command reuse of colors or vertices.

## Verification

Both compilers: 450,560 mixed command state comparisons and 524,288 depth/focal comparisons vs the exact R154 host GTE, including every 16-bit depth input with eight focal choices. Mixed cases cover 11 commands, all duplicate arrangements, varied projection policy, shift/limit settings and extreme matrix/translation boundaries. All compared registers, metadata and guest cycle counters agree. The denominator/focal test samples focal values rather than testing every pair of 16-bit operands. Existing GTE hand-computed command tests and R151 RTPT comparisons also pass.

Integrated tests passed for both compilers: 4,096 full-model comparisons (20,480 packet headers, 71,680 vertex tags); 2,944 room-renderer full-state comparisons plus 223 rejected-state checks; 2,688 sprite scaling cases; 42 complete CPU/OpenGL sprite surface comparisons; R137 room visibility and per-texel depth; R152 model-depth transitions; 8 sustained 24-quad Rapid Fire frame/native VRAM cases; paired default/opt-out; R142 quickload and clipped texture restoration. Exact exit codes and logs in `reports/R155_gte/`. OpenGL tests ran under Mesa llvmpipe/Xvfb, not a physical GPU.

## Warmed CPU timing

Sequential compiler runs, median of five 500,000-command batches, alternating prior/new execution order. These synthetic benchmarks use the R154 and R155 host GTE in the same executable and do not measure complete gameplay. The distinct NCDT fixture is slower under Clang in the sequential run; other measured cases improve. Actual prevalence of duplicate normals in real gameplay has not been measured. No guarantee of a frame-rate gain. The OpenGL dispatch workload itself is unchanged.

| Case | GCC R154 / R155 ms | Clang R154 / R155 ms |
|---|---:|---:|
| RTPT distinct | 35.319 / 28.841 | 33.081 / 27.659 |
| RTPT all duplicate | 24.852 / 13.481 | 27.395 / 13.957 |
| RTPT distinct, varied depth | 35.425 / 31.240 | 33.015 / 28.694 |
| MVMVA | 8.903 / 7.230 | 6.486 / 5.648 |
| NCDT distinct | 49.548 / 46.574 | 38.372 / 40.961 |
| NCDT all duplicate | 52.830 / 18.324 | 41.643 / 15.665 |

Both game executables incrementally rebuilt and relinked using retained generated objects. Both help banners identify R155. No new retail assets, external code, dependencies or historical matching-C promotions. No physical GPU benchmark, live Rapid Fire frame-rate measurement or full campaign run. This is CPU-side geometry optimization, not migration of GTE commands to OpenGL. GTE commands expose immediate register and flag results to the guest; a GPU port would need batching at whole rendering-routine boundaries to avoid synchronous readbacks per command.

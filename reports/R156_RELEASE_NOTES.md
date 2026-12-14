# R156 — Shared GTE arithmetic and GPU tile-edge preparation

Baseline: R155 archive verified file-for-file against the retained working tree before editing. No changes to original gameplay, sprite placement/proportions, True 3D model depth policy, OpenGL shaders, draw order or video defaults.

## Changes

- GTE: the existing conservative translated dot-product bound proves that all three additions, including the final sum, fit signed 44-bit range. Eliminate the redundant final check on this path; keep all three checks in the extreme-translation fallback. Also eliminate impossible 44-bit overflow checks for bounded signed 16-bit dot products, cross products, squares, RGB modulation and GPF. Guest saturation, signed 32-bit narrowing, FIFO pushes and flags remain intact.
- GTE depth cue: forward each intermediate saturated IR value directly into its final channel instead of committing intermediate MAC/IR registers and reading them back. IR0 and FC are independent of those writes. Preserve both overflow checks, intermediate IR flag behavior and final register state.
- OpenGL coverage planner: precompute each triangle edge's row-base value and X/Y increments rather than rebuilding the complete edge equation on each tile row. Correct the last partial row to use its actual last pixel. Exact same conservative tile coverage, group counts, and GPU rasterization.

## Differential verification (each compiler)

- 901,120 mixed full GTE state comparisons spanning all 22 supported commands, 524,288 depth/focal cases: exact against retained R155, including extreme control-register values, projection metadata and guest cycle counts.
- 100,000 exact coverage-plan comparisons vs R155 (93,321 accepted plans, 7,727,075 populated rows, 1,076,926,096 total planned workgroups), including extreme coordinates, repair biases, partial rows and rejected plans. The workgroups are planning totals, not physical dispatches.
- Existing GTE command tests, full model traversal, room-renderer parity, R146 sprite sizing, 42 full-surface billboard CPU/OpenGL comparisons, model-depth transitions, older compact and dense tile tests, GPU defaults, quickload restoration, and eight sustained 24-effect CPU/OpenGL frame/native VRAM comparisons passed. The sustained workload remains at 461,628 groups per fixture. All new build/test exit codes are zero; detailed logs retained in `reports/R156_geometry/`.

## Synthetic CPU performance

Median of five alternating warmed benchmark batches, prior/new in the same executable; measured sequentially per compiler. Times in milliseconds. Not physical GPU or gameplay FPS benchmarks.

| Case | GCC R155 / R156 | Clang R155 / R156 |
|---|---:|---:|
| 100,000 tile plans | 181.525 / 140.065 | 172.549 / 113.603 |
| 500,000 RTPT distinct | 28.263 / 28.054 | 28.653 / 28.025 |
| 500,000 RTPT duplicate | 13.122 / 12.645 | 14.355 / 14.265 |
| 500,000 RTPT varied depth | 30.440 / 29.494 | 29.115 / 28.694 |
| 500,000 MVMVA | 7.205 / 5.824 | 5.815 / 5.718 |
| 500,000 NCDT distinct | 45.271 / 35.194 | 36.536 / 35.733 |
| 500,000 NCDT duplicate | 17.092 / 13.262 | 14.865 / 15.299 |

Clang duplicate NCDT shows a roughly 2.9% regression in this run; no claim of universal improvement. Both builds use retained generated objects and are incrementally relinked. OpenGL verification uses Mesa llvmpipe under Xvfb; no physical GPU benchmark, full campaign or live Rapid Fire FPS measurement. The GTE and coverage planning remain on the CPU; no new GPU execution feature, original game matching-C promotion, imported third-party source or retail data. Maximum existing GPU acceleration remains on by default; optional True 3D and Full Vertical Look remain off. R146 user-confirmed sprite geometry remains unchanged. Existing provenance and private development distribution review remain applicable.

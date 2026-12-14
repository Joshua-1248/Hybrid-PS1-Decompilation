# R157 — Direct dense GPU coverage and incremental uniform uploads

Baseline R156 ZIP passed integrity checks; all existing files were compared against the working tree before packaging (only the intended four existing source/build files differed before documentation and executable updates). No GTE, original gameplay, R146 sprite projection or True 3D depth policy changes.

## Changes

- The resident OpenGL geometry cache now generates the dense tile uniform directly, removing the 6 KiB sparse scratch array and a separate pack pass on each miss. Leading and interior empty rows, trailing empty-row omission, exact clipping bounds, repair bias and workgroup order are preserved. Existing sparse planner entry remains available for tests.
- Resident triangle uniform arrays (`p`, `n_p`, `tile_rows`) upload only the contiguous changed interval when at least eight words can be omitted. Actual indexed uniform locations are queried and cached; no assumption about numeric driver location handles. Retain initialized tail values when a shorter prefix is used; invalidate caches when resident programs are discarded. Whole-array upload remains the fallback if the indexed location cannot be found. Enabled by default; `HYBRID_GL_PARTIAL_UNIFORMS=0` disables only partial updates for diagnostics. Existing uniform-cache and GPU opt-outs retained.

## Verification (GCC and Clang)

- 100,000 randomized coverage plans directly compared to exact R156 sparse planner plus dense packing: 93,271 accepted, 9,971,830 dense rows, 1,065,972,952 logical groups planned, identical lengths, row data and group counts. These totals are CPU planning results, not physical dispatches.
- 200,000 uniform shadow transitions, including shrinking/expanding prefixes and context resets, exactly matched full uploads.
- Actual SDL/OpenGL DMA test: eight overlapping effect quads, four blending modes, partial uniform updates disabled vs default, both exact against CPU reference full-frame and native VRAM. Aggregate per compiler 16,008 -> 14,440 uniform words (9.80% less), 340 calls in both modes, 44 -> 60 location queries. This is an A/B test of the new option, not a full R156 binary benchmark. Four extra location queries per fixture. The uniform test warms the renderer before counting but re-prepares the effect surface before measuring.
- Existing 24-quad sustained Rapid Fire test: eight exact full-frame and native VRAM comparisons, 48 paired dispatches and 461,628 groups per fixture, unchanged from R156. 1,064,960 launch-plan checks. Model depth transitions, 42 billboard CPU/OpenGL comparisons, 2,688 sprite movement cases, large compact dispatch and alternating singleton queues, GPU defaults and Quickload restoration all passed under both compilers. Logs and exit statuses in `reports/R157_submission/`.

## CPU geometry planning benchmark

Median of five alternating batches of 100,000 plans against R156, same executable per compiler. GCC: 164.084 -> 151.204 ms (7.85% reduction). Clang: 122.256 -> 130.410 ms (6.67% regression). Direct dense output remains enabled in both; report the tradeoff, not a universal speedup. No GPU workgroup reduction in the standard sustained explosion test. Actual frame-rate gain is unknown.

Both executables incrementally rebuilt and relinked with retained generated objects. Mesa llvmpipe/Xvfb used, no physical GPU or full gameplay benchmark. No matching-C promotion or newly GPU-executed GTE/packet-generation routines. No imported code, retail assets or new dependencies. Maximum GPU acceleration still enabled by default, True 3D and Full Vertical Look remain off. Prior distribution-rights review remains applicable.

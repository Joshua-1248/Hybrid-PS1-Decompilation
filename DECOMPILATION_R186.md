# Hybrid R186 — compiler-guided C variant search

Tools-only extension of R185; matching inventory and PC runtime are unchanged. The inherited source-backed limitation is unchanged.

| Search | Attempts | Compiled | Failed | Distinct compiled outputs | Best aligned word-edit score | Wall seconds |
|---|---:|---:|---:|---:|---:|---:|
| quad | 36 | 36 | 0 | 6 | 28 | 31.206 |
| quad2 | 16 | 4 | 12 | 2 | 26 | 9.381 |
| quad3 | 16 | 16 | 0 | 2 | 26 | 11.703 |
| control | 2 | 2 | 0 | 1 | 0 | 10.919 |

Control reproduces all 24 bytes at its original address and independently recompiles exactly. The quad searches produce no exact matches. The best draft is quad2; size 256 bytes vs 264 retail. The 12 failed trials in the exploratory second recipe reflect C89 scope/declaration errors; the corrected third recipe is included. The ranking score is heuristic, not proof of equivalence. No automatic promotions.

The tool uses a single authenticated compiler preflight per search and parallel bounded candidate compilation. See tools/decompilation/target_candidates/r186/README.md. No fresh PC builds, historical full relink, or new compiler binary included. Matching inventory: 230900/458788 bytes (50.3283%), 1136 C ranges; 246 ASM ranges.

# R197 — Matching C sweep

R196 is the cumulative baseline. `gpu_emit_clipped_poly_ft4` (0x8002FD7C): 608 bytes exact, GCC 2.7.2 PSX, MASPSX 2.86, Clang assembler and LLD. Reconstructed signed coordinate rejection, textured quad packet allocation, color/UV/texture page assignment, and ordering-table linkage. No GTE intrinsics or handwritten CPU instructions: empty compiler constraints only. Initial candidate: 620 bytes, 10 aligned edits. Separate load and constant constraints resolved the three load-delay scheduling differences. Independent recompilation repeated the exact result.

Completed search trials: {'nonmatching': 63, 'exact': 6}. Rectangle routine `auto_func_800448cc` now has 512 compiled bytes and 9 aligned edits; retained as a draft. `SendPAD` remains unchanged.

New inventory: 235,348/458,788 bytes (51.2978%), 1147 C ranges, 235 remaining ASM ranges. The 284 hardware-only bytes are excluded. Inherited historical inventory is not a guarantee that all matching sources are present. Full historical executable relinking, gameplay testing and new runtime builds were not performed. R173 runtime and Linux executables remain unchanged.

Use `tools/decompilation/build_merged_matches.py` with authenticated P69.EXE and cc1 to reproduce cumulative source-backed matches. Search candidates and reports are retained in the existing directories.

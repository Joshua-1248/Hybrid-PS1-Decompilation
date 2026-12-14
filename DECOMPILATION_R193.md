# R193 — Matching C sweep

R192 is the cumulative baseline. One new exact match at its original address was independently recompiled using authenticated GCC 2.7.2 PSX, MASPSX 2.86 mode, Clang assembler and LLD.

- `gpu_project_emit_poly_f4_marker` (0x8002FA1C): 364 bytes. Original projection, coordinate rejection, quadrilateral packet construction, color and ordering-table linkage. Uses explicit GTE intrinsics and empty register constraints. All ordinary CPU instructions, including the coordinate stores, are compiler-generated.
- `SendPAD`: still two differing instructions; no promotion.

96 compilation trials, {'nonmatching': 91, 'exact': 1, 'failed': 4}, and one independent repeat. Candidate variants and trial reports retained. New matching inventory: 233,336/458,788 bytes (50.8592%), 1143 C ranges, 239 remaining ASM ranges. The 284 bytes of hardware-only wrappers remain excluded.

Use tools/decompilation/build_merged_matches.py to reproduce with authenticated P69.EXE and cc1. Inherited historical inventory includes entries for which complete original C source is not available. Full historical executable relinking, gameplay regression testing, and new runtime builds were not performed; R173 hosted runtime and Linux executables retained unchanged.

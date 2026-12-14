# R195 — Matching C sweep

R194 is the cumulative baseline. `auto_func_8001fda4` (0x8001FDA4): 496 bytes exact, GCC 2.7.2 PSX, MASPSX 2.86, Clang assembler and LLD. C segment intersection/edge classification with four GTE NCLIP operations and empty register constraints. The previous R194 candidate was 32 aligned edits away; the sign-normalization search reduced that to 14, further branch/layout refinement to 3, and separate index arithmetic and pointer additions resolved the remaining three. Independent compilation repeated the exact result.

Completed search trials: {'nonmatching': 78, 'exact': 12, 'failed': 12}. Two unsupported compiler flags were rejected; the final search reached its execution time limit, so only completed trials are counted. `SendPAD` is unchanged.

New inventory: 234,332/458,788 bytes (51.0763%), 1145 C ranges, 237 remaining ASM ranges. The 284 hardware-only bytes are excluded. Inherited historical inventory is not a guarantee that all matching sources are present. Full historical executable relinking, gameplay testing and new runtime builds were not performed. R173 runtime and Linux executables remain unchanged.

Use `tools/decompilation/build_merged_matches.py` with authenticated P69.EXE and cc1 to reproduce cumulative source-backed matches. Search candidates and reports are retained in the existing directories.

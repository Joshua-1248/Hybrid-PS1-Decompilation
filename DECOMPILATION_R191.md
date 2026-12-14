# R191 — Matching C sweep

R190 is the cumulative baseline. One new exact match at the original address was independently recompiled using authenticated GCC 2.7.2 PSX, MASPSX 2.86 mode, Clang assembler and LLD.

- `world_debug_label_render` (0x8002E584): 224 bytes; C with explicit GTE projection intrinsics and empty register constraints. The compiler generates ordinary CPU operations.
- `room_render_gte_setup`: 292 retail bytes; best compiled candidate 292 bytes, seven aligned edits remain.
- `gpu_project_emit_poly_f4_marker`: 364 retail bytes; best score 33 aligned edits, candidate 352 or 356 bytes depending on variant. Nonmatching candidates are not promoted or claimed behaviorally verified.

192 compilation trials, {'nonmatching': 182, 'exact': 10}, and one independent repeat. All trials and candidate source variants retained. New matching inventory: 232,272/458,788 bytes (50.6273%), 1140 C ranges, 242 remaining ASM ranges. The 284 bytes of hardware-only wrappers remain excluded.

Use tools/decompilation/build_merged_matches.py to reproduce with the authenticated P69.EXE and cc1. The inherited historical inventory includes entries for which complete original C source is not available. Full historical executable relinking, gameplay regression testing, and new runtime builds were not performed; the R173 hosted runtime and Linux executables are retained unchanged.

# R194 — Matching C sweep

R193 is the cumulative baseline.

- `gpu_project_emit_line_f2` (0x8002FB88): 500 bytes exact, GCC 2.7.2 PSX, MASPSX 2.86, Clang assembler and LLD. The C contains explicit GTE hardware operations and empty register constraints. The endpoint visibility checks, LINE_F2 packet fields, ordering table slot 29 and global primitive count reproduce retail. The asymmetric visibility test is intentional.
- `SendPAD`: remains two differing stack-slot instructions. Eight additional searches did not improve the best result.
- `auto_func_8001fda4`: a compilable collision test draft; 500 compiled bytes versus 496 retail, 32 aligned instruction edits. Not validated semantically or promoted.

59 search compilations, {'nonmatching': 57, 'exact': 2}; one additional repeat. Two search variants for the line function matched exactly. New inventory: 233,836/458,788 bytes (50.9682%), 1144 C ranges, 238 remaining ASM ranges. The 284 hardware-only bytes are excluded. Inherited historical inventory is not a guarantee that all matching sources are present. Full historical executable relinking, gameplay testing and new runtime builds were not performed. R173 runtime and Linux executables remain unchanged.

Use `tools/decompilation/build_merged_matches.py` with authenticated P69.EXE and cc1 to reproduce cumulative source-backed matches. Search candidates and reports are retained under `tools/decompilation/target_candidates/r194` and `reports/decompilation/r194`.

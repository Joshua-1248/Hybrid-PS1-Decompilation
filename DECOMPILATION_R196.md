# R196 — Matching C sweep

R195 is the cumulative baseline. `xbuild_8005fb0c` (0x8005FB0C): 408 bytes exact, GCC 2.7.2 PSX, MASPSX 2.86, Clang assembler and LLD. C room-edge traversal with four-edge selection, neighboring quad lookup, GTE NCLIP and reciprocal edge search. Initial draft was 33 aligned edits away, then 24. Delaying the room-pointer assignment, explicit offset arithmetic, and loop restructuring plus `-fno-cse-follow-jumps` produced an exact result. Four search variants were exact; independent compilation repeated the result.

Completed search trials: {'nonmatching': 21, 'exact': 4}. `SendPAD` remains unchanged.

New inventory: 234,740/458,788 bytes (51.1652%), 1146 C ranges, 236 remaining ASM ranges. The 284 hardware-only bytes are excluded. Inherited historical inventory is not a guarantee that all matching sources are present. Full historical executable relinking, gameplay testing and new runtime builds were not performed. R173 runtime and Linux executables remain unchanged.

Use `tools/decompilation/build_merged_matches.py` with authenticated P69.EXE and cc1 to reproduce cumulative source-backed matches. Search candidates and reports are retained in the existing directories.

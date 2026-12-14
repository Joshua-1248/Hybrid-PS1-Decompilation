# R190 — Matching C sweep

R189 is the cumulative baseline. Three new exact matches at original addresses were independently recompiled using authenticated GCC 2.7.2 PSX, MASPSX 2.86 mode, Clang assembler and LLD.

| Function | Bytes | Classification |
|---|---:|---|
| auto_func_8001a85c | 404 | Ordinary C with empty register constraints; memory card directory/header probe |
| split_8003abbc | 264 | C with GTE intrinsics; four-edge test |
| xbuild_80020410 | 480 | C with GTE intrinsics; signed 16-bit edge threshold tests |

New matching bytes: 1,148. Matching inventory: 232,048/458,788 bytes (50.5785%), 1139 C ranges, 243 remaining ASM ranges. The 284 bytes of additional hardware-only wrappers reported in R188 remain excluded.

120 historical compiler attempts, {'nonmatching': 98, 'exact': 14, 'failed': 8}; three further independent exact recompilations. Search inputs and comparison reports are retained. An empty inline asm constraint emits no instructions; GTE hardware operations and required latency slots remain explicit in the two geometry functions. The new source files are historical PS1 code, not replacements in the hosted AOT runtime. Reproduce using tools/decompilation/build_merged_matches.py with the authenticated P69.EXE and cc1. The inherited inventory includes historical entries whose full C source tree is unavailable; full historical executable relinking and runtime builds were not performed. Existing runtime and GCC/Clang binaries remain R173.

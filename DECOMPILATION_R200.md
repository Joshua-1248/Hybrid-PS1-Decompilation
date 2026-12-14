# R200 — Next twelve previously untackled ASM routines

Twelve C89 candidates covering 11,344 retail bytes, compiled and linked using authenticated historical GCC 2.7.2 PSX, MASPSX and Clang/LLD. None has exact instruction parity or behavioral validation. The existing ASM remains authoritative.

| Function | Provisional purpose | Retail bytes | Best compiled bytes | Aligned instruction edits |
|---|---|---:|---:|---:|
| `CdGetToc2` | CD table of contents and track addresses | 548 | 548 | 14 |
| `auto_func_80023bcc` | Gameplay reset and per-type resource allocation | 1196 | 1204 | 193 |
| `auto_func_80049984` | Two-choice menu and controller input | 960 | 928 | 157 |
| `auto_func_80049d44` | Eight-row menu and option adjustment | 1164 | 1180 | 167 |
| `auto_func_8004b1ac` | Eleven-row menu and selection state | 1012 | 980 | 167 |
| `auto_func_80052668` | Memory-card load menu and error flow | 920 | 928 | 74 |
| `auto_func_8005a27c` | Scrolling wide-text display | 876 | 852 | 76 |
| `auto_func_8005c4cc` | Numbered scrollable text display | 756 | 736 | 112 |
| `auto_func_8005d12c` | Timed menu and inactivity handling | 1040 | 1052 | 115 |
| `auto_func_800692e4` | Sound/sequence slot allocation and initialization | 1028 | 1052 | 85 |
| `auto_large_80061ffc` | Fixed-point quadrilateral edge intersection | 1160 | 1236 | 308 |
| `xbuild_8001b448` | Memory-card directory and icon/header listing | 684 | 648 | 100 |

77 recorded compiler attempts; 75 successful nonmatching builds and 2 failures. Initial failures in the eleven-row menu had unresolved field expressions; corrected in subsequent builds. A symbol-variant driver initially assumed every source contained an extern declaration; fixed before compilation. Candidates are M2C-derived with manual corrections based on retail disassembly. Original MIPS load/store widths, halfword byte strides, pointer-table and stack-buffer layouts were examined. In the timed menu, the start tick was restored, including wrap handling and reset on activity. CdGetToc2 recovers BCD track numbers and four-byte track-record stride. Memory-card listing uses directory-entry size accounting and 256-byte result records. Geometry uses signed halfword coordinates and fixed-point arithmetic. The resource reset recovers GP-relative widths and 44-byte object strides. Function names, prototypes and inferred semantics are provisional; volatile and nonvolatile variants are speculative matching experiments, not runtime replacements. Do not consider the best-scoring C behaviorally validated.

See `reports/decompilation/r200/summary.json`, `best_candidates.csv`, and `tools/decompilation/target_candidates/r200/` for sources, linked symbol maps, and results. Reproduce with the existing historical_psx_adapter.py and the authenticated compiler and runner documented in R180. Use the selected target address and compiler flags, then compare through hybrid_match.py. All inherited files remain unchanged. No PC runtime change, full historical executable relink, or new runtime build was performed. No retail executable or candidate ELF is bundled.

# R201 — Twelve additional ASM reconstruction candidates

Twelve dedicated C89 reconstructions cover 21,344 Japanese retail bytes. All compiled and linked with authenticated GCC 2.7.2 PSX, MASPSX and Clang/LLD. No exact matching or behavioral validation is claimed. Original ASM remains authoritative. Purposes and prototypes are provisional.

| Function | Provisional purpose | Retail bytes | Best reviewed-variant compiled bytes | Aligned instruction edits |
|---|---|---:|---:|---:|
| `load_level_map` | Level map and spatial-list loading | 1212 | 1364 | 243 |
| `parse_muf` | MUF texture and palette parsing | 1372 | 1620 | 279 |
| `muf_postprocess` | Texture material and CLUT postprocessing | 828 | 884 | 118 |
| `split_8003779c` | Player damage and response effects | 1148 | 1024 | 188 |
| `auto_func_80041a80` | Timed seven-option adjustment screen | 1392 | 1356 | 329 |
| `auto_func_80041ff0` | Timed main options and audio settings | 2240 | 2112 | 443 |
| `trusted_func_800428b0` | Model-preview menu and input handling | 2200 | 2144 | 403 |
| `auto_func_80051980` | Five-slot memory-card selection | 2272 | 2220 | 248 |
| `auto_func_80052a00` | Memory-card save/error workflow | 2640 | 2508 | 234 |
| `auto_func_8005c7c0` | Grid-based code-entry interface | 2412 | 2264 | 360 |
| `auto_trap_800638d0` | Spatial grid traversal and candidate collection | 1652 | 1772 | 447 |
| `auto_func_8005a8a4` | Gameplay statistics and results display | 1976 | 2056 | 244 |

60 successful nonmatching compiler runs: O1/O2 baseline and reviewed O1/O2/nonvolatile variants. The best reviewed variant is selected by instruction edit count, not behavioral correctness. Removing volatile is a speculative scheduling experiment and may invalidate hardware/polling semantics. Retain the volatile reviewed reconstruction as the reference starting point for future review. Neither source variant is a runtime replacement.

Corrections relative to generated M2C include explicit memory widths, byte versus typed-pointer strides, contiguous four-halfword material rectangles, 32-element code-entry buffer, five-slot card records, 32-bit map-list counters, timed menu activity reset and unsigned tick arithmetic, missing player-damage sound call stack arguments, and missing minutes/seconds in the elapsed-time formatting call. Retail assembly was consulted for these edits; unreviewed control-flow and inferred field widths may still be inaccurate. Some initial generated C constructs were invalid (a case outside a switch, unresolved field expressions, undeclared stack alias and hex literal ending in E immediately followed by plus); corrected before the historical compilation batch. No binary code or commercial executable included in new files.

See reports/decompilation/r201/summary.json and best_candidates.csv for exact provenance and per-trial results, and tools/decompilation/target_candidates/r201/reviewed_reconstructions/ for the reviewed C and linked symbol maps. Use the historical adapter from R180 with flags and address from the report. No full historical relink, PC runtime changes, or fresh Linux binary build. All inherited archive entries preserved; the matching layout is unchanged.

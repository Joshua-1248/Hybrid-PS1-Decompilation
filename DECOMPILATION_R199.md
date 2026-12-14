# R199 — Twelve previously untackled assembly routines

Twelve manually reconstructed C89 candidates, covering 10,128 original bytes, all compiled and linked using authenticated historical GCC 2.7.2 PSX, MASPSX and Clang/LLD. None matches retail exactly. No matching-C inventory promotion.

| Function | Provisional purpose | Retail bytes | Best compiled bytes | Aligned instruction edits |
|---|---|---:|---:|---:|
| `auto_func_80019ac8` | Memory-card detection and initialization | 1076 | 1088 | 144 |
| `auto_func_80024340` | Timed sequence processing and dispatch | 704 | 716 | 40 |
| `auto_func_80043978` | Password/cheat code handling | 928 | 896 | 90 |
| `auto_func_80044acc` | Beveled HUD panel drawing | 896 | 832 | 233 |
| `auto_func_800453ac` | HUD textured bar drawing | 940 | 836 | 229 |
| `auto_func_8005a5e8` | Scrolling text presentation | 700 | 692 | 63 |
| `auto_func_8005be58` | Intermission/presentation flow | 888 | 916 | 144 |
| `auto_func_8006ae08` | Persistent game-state export | 704 | 740 | 94 |
| `auto_func_8006b0c8` | Persistent game-state import | 1160 | 1052 | 147 |
| `auto_static_8005c1d0` | Timed menu selection | 764 | 764 | 60 |
| `xbuild_8001cbf0` | CD sector reads and retries | 684 | 696 | 75 |
| `xbuild_80027fd0` | Display diagnostic loop | 684 | 672 | 108 |

101 recorded compilation attempts, 99 successful, 2 failures (historical lexer rejected hex literal ending in e immediately followed by +; corrected in later candidates).

The initial hand reconstructions use the retail instructions and R188 M2C output as evidence. In particular, the timed menu uses a saved start tick, resets it on wrap and after its modal call, rather than subtracting the live counter from itself. The state export/import pair preserves the 44-byte per-entry stride and 52-byte persistent record layout. These names, field meanings, function prototypes and semantics remain provisional; no behavioral parity test was conducted. Volatile and nonvolatile variants are speculative compiler-matching experiments, not runtime replacements. Do not treat the ranked best variant as behaviorally validated.

See `reports/decompilation/r199/summary.json`, `best_candidates.csv`, `all_trials.json`, and `tools/decompilation/target_candidates/r199/` for sources, symbol maps, linker scripts and results. To reproduce, run the existing `historical_psx_adapter.py` with the selected C file, original target address, a new ELF path and the flags in its trial report. Use the authenticated cc1 and runner environment described in R180. Compare through `hybrid_match.py`. The base archive and original runtime are unchanged; no PC build performed. No retail executable or candidate ELF is bundled.

# R189 — Compilable C reconstruction sweep

R188 is the preserved cumulative baseline. Three previously generated drafts were manually reconstructed as freestanding C89 candidates with original linked global and call addresses: `auto_func_8001a85c` (404 bytes; memory-card directory/header probe), `auto_static_8001bafc` (520 bytes; CD event handler), and `auto_trap_80049714` (504 bytes; HUD bar packet generation). They compile and link individually at original addresses using authenticated GCC 2.7.2 PSX, MASPSX 2.86 (-G8), Clang MIPS-I and LLD. They remain drafts, not behaviorally verified functions. The memory-card buffer dimensions and callback prototypes are inferred; the HUD routine requires additional trap and packet-order fidelity checking. The selected near-match uses register constraints, volatile access and PS1 32-bit address arithmetic; it is not portable host C.

44 trials: 42 linked nonmatching results; 2 unsupported compiler flag failures. No exact new matches. Best results (aligned instruction edit count is the toolkit's alignment metric, not necessarily positional mismatches):

| Function | Retail bytes | Compiled bytes | Aligned edits |
|---|---:|---:|---:|
| `auto_func_8001a85c` | 404 | 404 | 6 |
| `auto_trap_80049714` | 504 | 468 | 84 |
| `auto_static_8001bafc` | 520 | 456 | 82 |

The memory-card probe reproduces the original 240-byte stack frame and exact function size; the best comparison has six aligned edits (four positional word differences). It improves from 61 aligned edits in the initial -O2 candidate. No changes to matching layout, runtime, or binaries. Strict inherited matching C remains 230,900/458,788 bytes (50.3283%); the separate 284-byte hardware-wrapper tally is unchanged. Full historical relink and differential execution of these drafts remain outstanding.

## Reproduction

Run from the archive root after configuring the R180 authenticated compiler runner. `reports/decompilation/r189/all_trials.json` identifies the source and flags for each attempt. Each source has a sibling `.symbols.json` linking original addresses. Example (new output directory):

```sh
python tools/decompilation/tools/historical_psx_adapter.py --source tools/decompilation/target_candidates/r189/best/auto_func_8001a85c.c --elf /tmp/hybrid-r189-card.elf --symbol auto_func_8001a85c --address 0x8001a85c --small-data 8 -- -O2 -G0
```

Use the existing `hybrid_match.py compare` command with the authenticated JP `P69.EXE` and `reference/jp_layout_decomp.csv`. No target executable, object files, or original game assets added. All previous archive entries preserved at the same paths.

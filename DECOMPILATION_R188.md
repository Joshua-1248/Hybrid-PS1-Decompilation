# R188 — Full remaining inventory C-generation sweep

R187 is the unchanged cumulative baseline. All 246 assembly ranges in `reference/jp_layout_decomp.csv` were submitted to M2C. The first pass generated 97 drafts and 58 partial drafts (163,440 original bytes). The new `hybrid_m2c_switch.py` exporter supplies named jump tables to M2C only for the bounded guarded dispatches detected by the existing `hybrid_switch.py`, with every target inside the source range. Five previously failed ranges generated drafts (four unflagged, one partial), including `ecd_update_by_type`, `player_collect_pickup_ecd` and `weapon_fire`. Combined: 101 preliminary and 59 partial drafts, 181,784 original bytes; 86 ranges / 46,104 bytes produced no draft. A preliminary draft is merely output without the adapter's recognized partial flags; it may contain invalid types, omitted operations, incorrect stack layout, or unresolved symbols. No behavioral or compilation claims are made for these drafts.

Sixteen SDK GTE register access wrappers (284 bytes) now reproduce the complete retail function bytes under authenticated GCC 2.7.2 PSX (`-O2 -G0`, MASPSX 2.86 G8, Clang MIPS-I, LLD). The GTE operations are explicitly encoded hardware intrinsics and only the ordinary return is compiler-generated; these are separate from ordinary C matching, and are deliberately not promoted to the historical `c` layout. Source, linker scripts and exact-byte comparison reports are in `reference/matching_c/hardware_wrappers/` and `reports/decompilation/r188/`. `SendPAD` compiles and links to 40 bytes, with two stack return-address offset differences; the candidate is unpromoted. Three initial variants failed C89 declaration ordering, corrected variants did not improve the score.

## Reproduce

From the archive root, with authenticated private `P69.EXE` and the compiler environment from R180:

```sh
python tools/decompilation/tools/hybrid_m2c_switch.py --baserom /path/to/P69.EXE --layout reference/jp_layout_decomp.csv --out /tmp/hybrid-switch-drafts
```

The complete first-pass inventory can be regenerated with the original `hybrid_m2c_batch.py` using `--function NAME` for every `asm` row (see `reports/decompilation/r188/coverage.json`). Exact hardware-wrapper sources can be reproduced with `historical_psx_adapter.py` using the manifest flags and per-function linker address, then `hybrid_match.py compare`. Do not count raw M2C pseudocode or hardware-only wrappers as ordinary matching C.

Strict inherited matching C remains 230,900 / 458,788 bytes (50.3283%). The runtime, layout, and R173 executable files remain unchanged; full historical project relink remains outstanding. No retail executable, generated target object, or game assets added.

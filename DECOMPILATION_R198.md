# R198 — Previously unattempted assembly reconstruction

R197 remains the matching inventory baseline. This sweep selects three ASM ranges with no dedicated C candidate found by the filename-based inventory audit, excluding the mass-generated R187/R188 M2C drafts. The audit is not proof that no earlier research considered these functions.

- `auto_static_80055528` (760 B): timing counters, input polling and recording, countdown and timed notices.
- `auto_trap_80021fdc` (640 B): fixed-point line/edge intersection, scaling numerator and denominator, nearest endpoint fallback when denominator is zero.
- `auto_func_8001a514` (596 B): 128-byte memory-card sector copying, checksum for sectors >= 2, write and readback retry loops, mismatch notification, second sector handling. Original branch delay slots were inspected to recover retry counts (up to five write attempts, nine read attempts, nine outer attempts per sector).

All candidates are unverified C89 drafts. No source-backed exact matches in this sweep; no inventory promotion. All successful compiler trials used authenticated GCC 2.7.2 PSX with MASPSX 2.86 and Clang/LLD, not modern C compiler output. Best candidates ranked by aligned instruction edits, not by proven behavioral equivalence. The variants include speculative volatility/register/loop changes and are not approved for runtime use. Behavioral validation and original executable relinking were not performed.

See `reports/decompilation/r198/summary.json` and `all_trials.json`, and `tools/decompilation/target_candidates/r198/` for all new C and symbol maps. Reproduce a trial with `historical_psx_adapter.py --source <candidate.c> --elf <new-path.elf> --symbol <name> --address <start> -- -O2 -G0` using authenticated cc1 and the existing runner environment, then compare with `hybrid_match.py`.

All R197 archive entries preserved unchanged; original runtime and binaries remain R173. No new PC build performed.

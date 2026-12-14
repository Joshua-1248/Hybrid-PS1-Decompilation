# R187 — external matching tools integrated

R186 is the unchanged cumulative baseline. Added five recovered upstream source trees under `tools/decompilation/third_party/`, retaining their licenses: m2c, decomp-permuter, asm-differ, objdiff and decomp-kit. Only M2C and decomp-permuter are integrated and exercised in this revision. The other three are reference/source only, not built or tested. No proprietary retail executable or temporary target ELF is added.

## M2C batch export

`tools/decompilation/tools/hybrid_m2c_batch.py` authenticates the Japanese baserom, reads the existing layout, exports per-range MIPS control flow to a temporary file and invokes M2C in `mips-gcc-c` mode. External direct-call aliases are retained. Outputs are explicitly unverified and may have placeholder types, unresolved symbols, GP-relative accesses, omitted GTE operations or invalid C. An exit code of zero does not mean compilable or semantically correct C. The adapter flags recognized unsupported instructions and M2C error markers as partial. The first 30 selected ranges produced 18 drafts without those flags (10,888 retail bytes), 11 partial drafts (4,912 bytes), and one failed translation (692 bytes). Some ranges already had manual drafts; the new output is supplementary and does not replace them.

From the root of the archive:

```
python tools/decompilation/tools/hybrid_m2c_batch.py --baserom /path/to/P69.EXE --layout reference/jp_layout_decomp.csv --out /tmp/hybrid-m2c --limit 30 --jobs 4
```

Select a single function with `--function NAME`. Use a new output directory for each search. Results are candidates, not automatic promotions.

## Local decomp-permuter integration

`hybrid_permuter.py prepare` creates a private work directory with a preprocessed C draft, target ELF, compiler wrapper and settings. The wrapper invokes the authenticated GCC 2.7.2 PSX cc1 followed by existing MASPSX and Clang/LLD stages. Its scorer input is a narrow linked-function disassembly adapter, not a complete GNU objdump substitute. The upstream heuristic can ignore some differences and strip trailing nops; zero score does not authorize promotion. Recompile and use `hybrid_match.py compare` to require exact address, size and bytes.

Requires Python >=3.11 for the optional read-only TOML shim, Clang, LLD, cpp, and the existing historical compiler/runner environment described in R180. Set `HYBRID_CC1` and, when native i386 execution is unavailable, explicitly set `HYBRID_I386_RUNNER` to the existing executable runner. The native execution path is used otherwise. Set Unicorn Python/library paths as required for that runner. Do not use the network mode with this local shim.

```
export PYTHONPATH="$PWD/tools/decompilation/tools/permuter_compat:${PYTHONPATH:-}"
python tools/decompilation/tools/hybrid_permuter.py prepare --baserom /path/to/P69.EXE --layout reference/jp_layout_decomp.csv --source tools/decompilation/target_candidates/split_80033dd0.c --symbol split_80033dd0 --out /tmp/hybrid-permuter-room --g 8
timeout -s INT -k 3 120 python tools/decompilation/third_party/decomp-permuter-main/permuter.py /tmp/hybrid-permuter-room -j 4 --best-only --stop-on-zero
```

Run debug mode in a disposable working directory: it writes debug C/object files. Never distribute private target.o or compiled target fixtures. The local read-only TOML compatibility file is separate from upstream source. The first prepare attempt hit a section alignment error; fixed using SUBALIGN(4), then exact target parity checked. The known `auto_leaf_80027db4` control received score zero and independently passed strict 24-byte comparison. The unresolved `split_80033dd0` base received score 8430; 12 iterations, 11 successful and one failed compile, did not improve that score within the 22-second search. No additional strict matches. A longer or more focused search and improved type recovery are needed.

## Progress

1,136 inherited matching ranges; 246 unmatched ranges. 230,900 / 458,788 bytes (50.3283%), including hardware intrinsics and historical inventory. No runtime or executable changes. R173 GCC/Clang binaries are retained, not freshly rebuilt. Full historical source reconstruction remains incomplete. See `reports/decompilation/r187/` and the new `target_candidates/r187/m2c/summary.json`.

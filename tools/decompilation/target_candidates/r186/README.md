# R186 search recipes

Run from the unchanged `Hybrid_PC_R173` project root. Configure the recovered authenticated compiler and its native/QEMU/Unicorn runner as documented in `tools/decompilation/R180_README.md`.

```sh
python3 tools/decompilation/tools/hybrid_refine.py \
  --recipe tools/decompilation/target_candidates/r186/quad_search3.json \
  --baserom /path/to/P69.EXE --layout reference/jp_layout_decomp.csv \
  --cc1 "$HYBRID_CC1" --out /tmp/hybrid_quad_search --jobs 4 --max-trials 16
```

Use a new empty output directory for each run. `quad_search.json` is the first 36-way search; `quad_search2.json` is the exploratory second search, including intentionally retained unsuccessful edits. `quad_search3.json` corrects C89 scope/declaration issues from that search. `control_search.json` targets the already matched screen-offset routine.

A recipe lists a source path, linker script path, symbol, optional layout target, compiler profiles (flags and MASPSX G value), and groups of literal replacements. Paths are relative to the recipe. The unmodified source and first compiler profile are always the baseline. Each edit must match exactly one literal span; overlapping/conflicting groups abort. The Cartesian product is bounded by `--max-trials`; identical source/profile combinations are skipped before compilation. All candidates compile with authenticated GCC 2.7.2; Clang is used only for preprocessing and assembly. The score is a heuristic (aligned word edit count, then size difference, then positional difference, with incorrect addresses ranked last). It is not a proof of semantic equivalence. Exact results require raw byte identity at the original address and a second compilation, followed by manual review. No code or layout is automatically promoted. The best candidate is written to `best.c`; review its include paths if moving it.

The tool keeps per-trial source, assembly, diff and result records in the requested output directory. It does not persist a cross-run cache, infer arbitrary semantic rewrites, or replace the work of identifying meaningful candidate changes. Compile failures and timeouts are retained. No retail executable is distributed.

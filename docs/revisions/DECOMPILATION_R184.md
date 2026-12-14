# Hybrid R184 — cumulative decompilation and R173 PC runtime

This is the complete successor to `Hybrid_PC_R173_R183_DECOMPILATION_MERGED.zip`.
The internal root `Hybrid_PC_R173/` and all previous file paths are retained.
Use this complete archive for future revisions, not separate incremental source ZIPs.

## Matching additions

| Function | Address | Bytes | Status |
|---|---|---:|---|
| model_pipeline_p37_000 | 8002A0FC | 256 | Restored R181 result by independent reconstruction; exact C |
| xbuild_8006e85c | 8006E85C | 32 | New R184 match; GTE background colour conversion |
| xbuild_8006e72c | 8006E72C | 32 | New R184 match; GTE translation vector loading |

All three independently compile using authenticated GCC 2.7.2 PSX, -O2 -G0,
MASPSX 2.86 G8, Clang MIPS-I assembler, LLD and the existing Unicorn runner.
The model loader uses fixed GP-relative aliases and empty compiler constraints;
no CPU instruction words are inserted. The two GTE functions use explicit CTC2
hardware intrinsic encodings, because Clang's integrated assembler rejects
CTC2 mnemonics in this target mode. Their ordinary shifts and memory loads are
compiler generated. Seven cumulative source-backed matches (1,356 bytes) were
recompiled from the project tree and verified at their original addresses.

## Current layout

`reference/jp_layout_decomp.csv` is the ongoing decompilation inventory.
`reference/jp_layout.csv` remains the unchanged R173 PC generation layout.
`reference/matching_c/manifest.json` lists all seven recovered/new sources.
Matching C including GTE intrinsics: 230,780/458,788 bytes (50.3021%),
1,133/1,382 ranges; 249 ASM ranges / 228,008 bytes remain.
The gain relative to reported R183 is 64 bytes; relative to the source-backed
merged baseline it is 320 bytes. The previous R181 ZIP is still unavailable,
but the model-loader range now has an independently reconstructed exact source.
The original Pass 362 source tree is not fully present; the 229,424-byte
historical baseline remains inherited accounting, not a claim of full source
availability. No full historical relink or new PC runtime build was performed.
The included R173 executable files are preserved, not relabeled as R184 builds.

The previous R183 notes are retained as historical evidence and superseded by
this file for current accounting. No retail executables, historical compiler
binaries, or external Unicorn build products were added to the archive.

Reproduce the cumulative source-backed matches using the setup in
`tools/decompilation/R180_README.md` and `tools/decompilation/build_merged_matches.py`.

# Hybrid — R173 PC port + available R183 decompilation sources

This is a consolidated source archive, not a new PC executable revision. The supplied R173 runtime, GPU defaults, Makefile, original reference files, and GCC/Clang binaries are byte-for-byte unchanged. All new files are separate from the PC runtime's build. No commercial retail executables or compiler binaries have been added.

## Where the new C lives

- `reference/matching_c/`: four recovered byte-exact PS1-target functions from R182 and R183, with their linker scripts and a source-hash manifest. They use explicit GTE hardware intrinsics. The source files match the archived exact-comparison reports.
- `tools/decompilation/`: the complete recovered R180 toolkit, including R174–R176 analysis tools, the historical compiler runner/adapter, MASPSX, the seven R177/R178 unresolved candidates in their R180 versions, and tests and prior reports. Its directory structure is preserved so its scripts still resolve their inputs.
- `decomp_drafts/`: all original R173 host-side drafts, unchanged. These are not historical matching C.
- `reports/decompilation/`: original R182/R183 exact-comparison evidence and revision notes.

## Layouts and accounting

`reference/jp_layout.csv` is the unchanged R173 runtime generation layout. This also preserves the layout checksum required by the R180 oracle script. Use `reference/jp_layout_decomp.csv` for ongoing historical decompilation analysis; it promotes only the four recovered source-backed R182/R183 ranges. `reference/jp_layout_R183_reported.csv` is the earlier proposed full R183 inventory, retained as historical evidence only.

| Inventory | Matching ranges | Matching bytes | Percent |
|---|---:|---:|---:|
| R173 retained baseline | 1126 | 229,424 | 50.0065% |
| Merged source-backed increment | 1130 | 230,460 | 50.2324% |
| Previously reported R183 (includes missing R181 source) | 1131 | 230,716 | 50.2882% |

The R173 baseline is inherited historical accounting, not a claim that this PC archive contains every one of the 1,126 historical matching C translation units. The complete Pass 362 historical source tree is not present. The new 1,036 bytes are backed by the four actual recovered C files. They include GTE intrinsics; no additional non-intrinsic strict match is included. The seven R180 candidates (4,212 retail bytes) are not included in the exact-match count.

## Missing source

The R181 matching archive and standalone R177/R178 archives could not be downloaded from storage. R180 includes the seven earlier reconstruction bodies, but not the refined R181 rectangle candidate or exact 256-byte `model_pipeline_p37_000` C implementation. The existing R173 model-loader host draft remains present and is not counted as exact. The reported R183 layout documents the missing promotion without asserting that its source is here. No guessed substitute has been labeled matching.

## Continuing work

Read `tools/decompilation/R180_README.md` for compiler/Unicorn setup. The historical compiler is intentionally external (use the recovered authenticated GCC 2.7.2 PSX archive). From the project root, after configuring the historical runner as documented:

```sh
python3 tools/decompilation/build_merged_matches.py --cc1 /path/to/cc1 --baserom /path/to/P69.EXE --out /path/to/new_empty_results
```

The merged build script uses the preserved compiler/assembler flags and original linker scripts for all four recovered exact matches. For analysis tools use the decompilation layout rather than the unchanged PC-generation layout. Run `python3 tools/decompilation/check_merged_sources.py` to check inventory consistency and source hashes without private retail inputs.

Merge checks compare the archived source hashes, evidence hashes, and layout ranges; no fresh historical compilation, full PS1 relink, or new PC build was performed. Existing R173 binaries are retained and identified as R173, not relabeled as new game builds.

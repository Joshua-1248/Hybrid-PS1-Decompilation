> **R175 toolkit v2:** See [V2_README.md](V2_README.md) for the new symbolic, field-evidence and cross-version callsite tools. The original R174 documentation follows.

# Hybrid PS1 — R174 decompilation toolkit (v1)

Tool-only continuation of R173. No PC runtime, game source, historical layout or production binaries were changed. The tools use the R173 reference layout and privately supplied retail executables. The Japanese 5.877 executable remains the canonical matching target.

## Installation

Python 3.10+ (standard library only); Linux for parallel compiler timeout handling. Clang with MIPS-I target and LLD are optional, for the bundled modern diagnostic compiler adapter. The tested versions are recorded in `reports/verification.json`.

Merge the `tools/` directory into the R173 project, or run it directly from this independent toolkit directory. The commands below assume the toolkit has been merged into the R173 project root. Set the private paths, e.g.:

```sh
JP=/path/to/Japan/STARTUP/P69.EXE
EU=/path/to/Europe/STARTUP/P69.EXE
LAYOUT=reference/jp_layout.csv
```

Both tools authenticate the appropriate retail image by SHA-256 before analysis. No disc images, retail instruction dumps, linked retail executables or generated game code are included here. The included reports contain metadata, hashes, names, addresses and counts. Local commands generate more detailed private results.

## 1. Remaining-function priority queue and shape grouping

```sh
python3 tools/hybrid_match.py --baserom "$JP" --layout "$LAYOUT" queue \
  --staged-manifest reports/r159_decomp_inventory/unmatched_asm.csv \
  --out work/decomp_queue
```

`queue.csv` lists all remaining ASM layout ranges, size, control-flow features, direct incoming/outgoing counts, possible data-pointer counts, staging status, SHA-256, shape peers and a priority heuristic. Conventional candidates are listed first; flagged coprocessor, scratchpad/MMIO, explicit stack-switch, indirect control, syscall/trap, library/high-address labels, cross-range transfers and possible shared entries remain visible in a separate review lane. These flags are heuristics, not definitive classifications. Some ordinary C functions can use coprocessor operations or division traps; some routines in the conventional lane may still require assembly. The 62 conventional candidates are not the historical count of 103 ordinary ASM ranges in Pass 362.

`shape_groups.csv` groups same-length ranges with equal masked instruction patterns. The pattern retains register fields, branch displacements and SPECIAL/COP operation fields, but masks absolute jump targets and many other immediates. These groups are search leads, not semantic equivalence. No currently matched C range is a same-length exact or shape peer of the remaining ASM under this specific comparison. 78 unmatched ranges have another unmatched shape peer, including scratchpad wrappers and BIOS families.

The `--staged-manifest` option is optional; without it, no draft coverage is claimed. It reads the historical manifest's `staged_draft` column rather than inferring from filenames. Use the current verified manifest for later revisions.

## 2. Region comparison (JP against EU)

```sh
python3 tools/hybrid_match.py --baserom "$JP" --layout "$LAYOUT" crossbuild \
  --european "$EU" --out work/region_comparison
```

Scans the aligned European payload for exact whole-range JP byte sequences, plus equal normalized instruction shapes. The rarest four-word anchor limits candidate positions for shape checks; the entire shape is verified before reporting. The search includes European data, because no authenticated EU layout is supplied. A unique hit is not proof of a function boundary or matching behavior. Inspect surrounding control flow and call sites before borrowing evidence. Very short ranges (under four instructions) receive exact search only. Exact occurrence counts and additional shape-only counts are provided separately; unique exact does not imply there are no shape-only alternatives.

On R173, the cross-build scan reports 97 unique exact occurrences, 97 unique shape-only occurrences (where there was no exact occurrence), 12 multiple-shape results, and 50 ranges without a full-range hit. This is useful for selecting cross-region evidence, not an increase in matching C.

## 3. Function inspection and cross-references

```sh
python3 tools/hybrid_match.py --baserom "$JP" --layout "$LAYOUT" inspect \
  0x800448cc --out work/800448cc.json
```

Supports a unique layout name or exact code-range start. Reports an annotated MIPS-I instruction listing, delay-slot markers, direct callers and callees/transfers, and aligned data words resembling code pointers. Unknown instructions and most GTE commands are retained as raw words; no indirect target reconstruction, full jump-table analysis, dataflow, load-delay verification or C reconstruction is claimed. Use Ghidra/other established tools for those tasks. This is a quick local evidence bundle, not a replacement for reviewing actual code.

## 4. Strict compiled-function comparison

```sh
python3 tools/hybrid_match.py --baserom "$JP" --layout "$LAYOUT" compare \
  0x800448cc --elf candidate.elf --symbol candidate_function \
  --out work/800448cc_diff.json
```

Accepts a static linked ELF32 little-endian MIPS executable with section headers and one defined, nonempty `STT_FUNC` symbol in a file-backed executable load segment. Relocatable `.o` files, dynamically linked ELFs, wrong architecture and missing/truncated symbols are rejected. The symbol must be at the original retail address, have the exact original byte length, and match every byte. This is the strict comparison gate; no trimming, NOP tolerance or relocation masking. A same-byte function at a different address does not pass. The output also includes positional word differences and SequenceMatcher alignment blocks to guide edits when it fails. The aligned edit count is a heuristic, not a minimal edit-distance solver or proof of equivalence.

Exit status: `0` exact bytes at correct address, `1` difference, `2` invalid input. An exact comparison alone is not sufficient to establish authentic historical C, build provenance, or a full retail executable match. The tool never changes the original layout or promotes a routine.

## 5. Parallel compiler/source candidate search

Diagnostic example using an existing already-matched C leaf as a positive control:

```sh
python3 tools/hybrid_match.py --baserom "$JP" --layout "$LAYOUT" sweep \
  auto_leaf_8006c8b8 --source reference/auto_leaf_8006c8b8.c \
  --matrix tools/clang_diagnostic_matrix.json --jobs 4 --timeout 60 \
  --out work/leaf_control
```

Repeat `--source` for multiple hand-written C candidates with the same symbol. Each source and flag profile gets an isolated work directory, separate build log and JSON comparison. A multi-source run provides an aggregated ranking and identical-output groups. Every exact profile is compiled again in a fresh directory. Nonempty output directories are rejected to prevent destruction of past evidence. Eight diagnostic profiles are included; select a custom matrix for historical compilation. Compile failure and timeout are recorded instead of being counted as matches.

**Important:** the bundled Clang MIPS-I + LLD adapter is a modern diagnostic compiler, not the authenticated historical Sony cc1. Its linker script places the candidate at the requested guest address, but it does not reconstruct the original project's data layout or define external symbols. For non-leaf functions, use the historical project linker recipe with all original symbol addresses resolved; do not insert stubs or patch generated bytes to create false matches. The modern adapter is useful for experimentation, syntax checking and controlled matching tests, not historical promotion.

### Connect to the historical toolchain

R173 contains `tools/decomp_compiler_preflight.py`, which authenticates and smoke-tests the recovered cc1 given its path. The complete Pass 362 historical C tree and the cc1 executable are not present in the R173 PC source package. They must be recovered from the preserved matching-decompilation project/tools before real historical promotion work resumes.

The matrix tool accepts any **trusted local** command adapter as an argv array (no shell expansion). It substitutes `{python}`, `{tool_dir}`, `{config_dir}`, `{source}`, `{elf}`, `{symbol}`, `{address}`, `{workdir}` and the separate `{flags}` list. Use absolute paths or `{config_dir}` for your adapter. The adapter must run the authentic compiler, assembler and linker as required by the original project, place the function at the specified guest address with real global and callee addresses, and produce the linked ELF at `{elf}`. See `tools/clang_diagnostic_matrix.json` for the configuration format. For a historical matrix, replace its command with your verified build adapter and supply compiler options supported by the historical cc1. No generic historical flag set is asserted here.

Only run trusted C files, adapters and matrices. An adapter is executed locally with the user's permissions. Do not treat a successful adapter run as compiler provenance; verify the source, compiler hashes, flags and link map separately. The new toolkit does not alter the historical project or original executable. Maximum GPU acceleration and all existing PC runtime behavior remain untouched.

## Verification and baseline

Run the included integration suite from this toolkit folder:

```sh
python3 tests/verify_workbench.py --project /path/to/Hybrid_PC_R173 \
  --baserom "$JP" --european "$EU" --out work/verification.json
```

This suite pins its expected output counts to the R173 layout and tested modern Clang version. Other compiler versions can produce different instruction schedules and need a deliberate test expectation update. The suite performs 29 checks, including real MIPS compilation with six repeatable exact results on one existing eight-byte matched function, eight rejected modern outputs for a second known historical C function, and strict wrong-address and malformed-input tests. It checks reported cross-region occurrences by direct slices from the actual EU executable. No exact results were found for newly unmatched routines in this tool-only pass; those routines were not submitted to the compiler search.

| Measure | R173 / R174 tools-only |
|---|---:|
| Matching C bytes | 229,424 |
| Remaining ASM bytes | 229,364 |
| Total original code bytes | 458,788 |
| Matching C percentage | 50.0065389679% |
| Matching C intervals | 1,126 |
| ASM intervals | 256 |
| Staged semantic C ranges (not matched) | 26 / 34,324 bytes |
| New matching C promotions | 0 |

Start the next matching pass with `model_pipeline_p37_000` at `0x8002a0fc` (256 bytes, already staged semantically), then `gpu_emit_clipped_poly_ft4` at `0x8002fd7c` (608 bytes, already staged) and the unstaged leaves `auto_func_800448cc` and `auto_leaf_80057144`. These priorities are a suggested review order, not promises that any will match easily. Before promotion, require authentic historical compiler execution, independent candidate recompilation, strict linked-byte comparison, and a full matching executable rebuild in the historical PS1 project. The PC port is intentionally not rebuilt because no runtime source changed in this toolkit release.

# Hybrid R175 — Decompilation toolkit v2

Tools-only continuation of R174, retaining the v1 tools and reports. The authoritative game runtime remains R173; no matching C promotions, game binary changes, or original executables are included. Python 3.10+; GCC and Clang are optional for the native C and MIPS compiler controls. See README.md for the original compiler matrix and strict ELF comparison commands.

## Symbolic scalar leaf reconstruction and memory-field evidence

```sh
JP=/path/to/Japan/STARTUP/P69.EXE
EU=/path/to/Europe/STARTUP/P69.EXE
LAYOUT=/path/to/Hybrid_PC_R173/reference/jp_layout.csv
python3 tools/hybrid_symbolic.py --baserom "$JP" --layout "$LAYOUT" --out work/symbolic
```

Produces a ranked-status inventory of the remaining 256 ASM ranges, memory-access records (base register, displacement, access width, direction and extension), and grouped argument-relative fields. `--target NAME_OR_ADDRESS` inspects one range (including known C controls) and emits local control-transfer evidence with delay-slot markers. This is not complete CFG recovery: indirect jump destinations, paths from other ranges, and cross-block dataflow are not established. Inferred origins describe local instruction sequences, assuming the normal function entry and no unrecognized alternate entry. Address arithmetic is modulo 32 bits for absolute addresses. Register origins are conservatively cleared at known block boundaries and after unknown instructions; ordinary load-delay behavior is modeled. No struct type, object identity, alias relationship, or array stride is asserted. Unaligned partial-word and coprocessor memory instructions are not included in the memory access counts.

The candidate generator handles straight-line, side-effect-free, scalar 32-bit integer leaves with defined return value and terminal `jr ra` including the delay slot. It accepts nontrapping unsigned arithmetic, logic, signed/unsigned comparisons and masked shifts; rejects memory, calls, branches, special hardware, unknown inputs and non-supported register writes. It generates an inline-expression and explicit-temporary variant. It assumes normal MIPS ABI scalar return and valid encodings, not arbitrary code with alternate entries or unusual calling conventions. C sources are hypotheses, not historical matches. Use v1's strict compare/sweep tools on any generated candidate. The generated signature infers only required argument positions, not original source types. The generator does not handle loops, memory operations, stack frames, HI/LO, exceptions or complex control flow.

The full remaining-ASM scan produced **zero** complete scalar leaf candidates: those easy routines are already matched or require special handling. It nevertheless recorded 14,807 ordinary memory accesses, including 98 locally argument-relative accesses and 95 grouped argument/offset combinations. For example, generate C for an already-matched control (not a new promotion):

```sh
python3 tools/hybrid_symbolic.py --baserom "$JP" --layout "$LAYOUT" \
  --target auto_leaf_8004cdb8 --out work/control
python3 tools/hybrid_match.py --baserom "$JP" --layout "$LAYOUT" sweep \
  auto_leaf_8004cdb8 --symbol candidate_8004cdb8 \
  --source work/control/candidates/candidate_8004cdb8_inline.c \
  --source work/control/candidates/candidate_8004cdb8_ssa.c \
  --matrix tools/clang_diagnostic_matrix.json --out work/control_sweep
```

## Cross-version callee address recovery

```sh
python3 tools/hybrid_region_xrefs.py --baserom "$JP" --layout "$LAYOUT" \
  --european "$EU" --out work/region_xrefs
```

Both retail hashes are checked. Unlike v1's whole-range search of the unmatched set, v2 searches *all* C and ASM ranges of at least eight instructions for a unique complete normalized shape in the aligned European payload. It then pairs aligned direct JAL instructions and records their actual target addresses. Votes are deduplicated by distinct JP caller, not by number of calls. Only JP callees at known layout range starts and EU targets within the loaded payload are retained. Conflicts across multiple EU addresses, reverse conflicts, or disagreement with an available unique shape anchor are flagged, not resolved by majority. The EU image includes data; an aligned shape or call pair is evidence, not proof of a function boundary or semantic match. No EU layout is provided. The method does not recover indirect calls or changed call positions and may miss repeated/short caller shapes.

Results: 884 uniquely aligned caller ranges; 3,081 direct callsite pairs; 668 distinct Japanese callees; 467 agree with a whole-range anchor, 104 multi-caller leads without that anchor, 97 single-caller leads. No conflicts occurred on this dataset (synthetic conflict handling tested). Of the multi-caller leads, 38 are still ASM. `reports/region_xrefs/unmatched_priority_leads.csv` joins those 38 with R174's staged-draft and priority inventory to guide the next manual sweep. A missing unique shape anchor here does not necessarily mean there was no exact or ambiguous shape hit in v1, which uses different minimum lengths and uniqueness rules.

## Verification

```sh
python3 tests/verify_v2.py --baserom "$JP" --layout "$LAYOUT" \
  --european "$EU" --out work/verification_v2.json
```

25 checks passed, including 7,168 actual compiled-C arithmetic comparisons under GCC and Clang with UBSan trap instrumentation, delay-slot handling, load delay and join invalidation, rejected unsupported leaf operations, wrong EU image rejection, direct re-decoding of all 3,081 JAL target pairs, and synthetic conflicting-call votes. Two historical matched controls were compiled with eight modern Clang profiles each: a constant leaf produced six independently repeated exact matches, while getclut produced zero exact matches. The latter remains a known historical match, not a failure of the existing historical source. This modern compiler is not the authenticated Sony compiler. The v1 verification report is retained from R174; see the new v2 report for this revision's checks.

## Next direction

The highest-value next step is extending symbolic analysis to register/memory dataflow across blocks and integrating historical compiler/linker automation with the 26 staged drafts. The complete historical Pass 362 source tree and authenticated Sony cc1 were not available in the R173 package; no claims of historical recompilation or new matching percentages are made. Matching C remains 229,424 / 458,788 bytes (50.0065%).

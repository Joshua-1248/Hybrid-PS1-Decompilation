# Hybrid R176 — Decompilation automation toolkit v3

Tools-only continuation of R175. The R173 runtime remains unchanged. V1 and V2 tools, tests and reports are retained byte-for-byte. No original executable or game assets are included. Python 3.10+; no additional dependencies for these new tools. Graphviz is optional for graph rendering. See README.md and V2_README.md for the earlier compiler matrix, strict matching, symbolic leaf generator and cross-version tools.

## Control-flow and register/stack recovery

```sh
JP=/path/to/Japan/STARTUP/P69.EXE
LAYOUT=/path/to/Hybrid_PC_R173/reference/jp_layout.csv
python3 tools/hybrid_flow.py --baserom "$JP" --layout "$LAYOUT" --out work/flow
python3 tools/hybrid_flow.py --baserom "$JP" --layout "$LAYOUT" \
  --target ecd_update_by_type --expand-switches --out work/ecd_update
# Optional visualization:
dot -Tsvg work/ecd_update/flow.dot -o work/ecd_update/flow.svg
```

The Japanese executable is authenticated using the same SHA-256 as v1/v2. The supplied layout must cover the complete loaded payload. Output directories must not already exist. The analyzer builds an entry-rooted graph of each ASM interval, with distinct nodes for normal instruction entry and execution as a branch delay slot. It separates direct jump/branch destinations, ordinary call-return continuations, unresolved indirect exits, missing slots, traps and cross-interval exits. It compresses straight-line chains into blocks and identifies cyclic strongly connected components. A cyclic component is not necessarily a single source loop. Call edges are recorded, not followed interprocedurally. Both outcomes of nontrivial conditional branches are explored; conditions are not generally solved. Direct static code or data pointers into an interval's interior are flagged as potential alternate entries, not automatically treated as entry roots.

The worklist propagates register origins (absolute constants, original a0-a3 + signed displacement, entry SP + signed displacement) across blocks, retaining an origin at joins only if incoming states agree. It distinguishes visible registers from values after a pending load commits, models supported ordinary loads, conservatively drops evidence for consecutive same-destination pending loads, and tracks aligned word stack spills until an overlapping store, unknown alias, or call invalidates them. It uses a normal o32-style call summary (caller-saved GPRs clobbered; saved registers and SP retained; stack-memory evidence discarded). Normal non-trapping paths are assumed; no exception handlers, memory alias analysis, interprocedural effects, full HI/LO/coprocessor state, or dynamic values are simulated. Unaligned partial-word accesses and coprocessor memory operations are not counted as ordinary field accesses. Unknown instructions discard register and stack origins. Unresolved exits or alternate entry paths limit completeness. Results are evidence conditioned on these assumptions, not proof of types, source control structures, exact stack frame size, parameter count, or return signature.

Outputs:

- `flow_inventory.csv`: per-range counts, cycles, SP offsets, observed entry-argument reads and review flags.
- `flow_memory.csv`: memory accesses annotated with width, read/write kind, signedness, base register, displacement and inferred origin. A normal entry and a slot execution of the same address may produce separate records.
- `return_evidence.csv`: visible SP and v0/v1 values after return slots, plus a flag when pending-load commit would change register state. `null` is unknown, not zero.
- `callsite_arguments.csv`: visible a0-a3 and SP origins after call delay slots, before ABI call clobber, plus direct callee label when known. A known value in an argument register is not proof that the callee uses that argument.
- `summary.json`: exact report totals and input hashes.
- With `--target`, additionally `flow.json` (blocks, disassembly, edges, cyclic components, call/return and field evidence) and `flow.dot` (Graphviz graph).

## Guarded switch-table evidence

```sh
python3 tools/hybrid_switch.py --baserom "$JP" --layout "$LAYOUT" --out work/switches
python3 tools/hybrid_flow.py --baserom "$JP" --layout "$LAYOUT" \
  --expand-switches --out work/flow_expanded
```

The scanner reads only named jump/switch data intervals in the supplied layout and independently checks pointer destinations against known code intervals. It recognizes a narrow contiguous guarded dispatch sequence: `sltiu`, `beq` to default, safe delay slot, index shift by two and high-address load (either order), register add, word load, NOP load delay, `jr` and its delay slot. The bounds must fit the named table and the selected entries must point to known code. The analyzer rejects direct transfers into the middle of the sequence and excludes candidate expansions with known external direct/data entry evidence into the sequence. It does not infer arbitrary indirect jumps, prove table immutability or detect all possible entry paths. The five retail leads are therefore not definitive runtime control-flow proofs. Optional expansion adds distinct candidate target edges while preserving the original unresolved indirect-jump exit. All other graph analysis remains unchanged. It never silently treats unreachable instructions as data or changes the layout.

`tables.json` lists each named table and target counts; `dispatches.json` provides the exact guard, jump, table, index register, bounds, default and entry/target addresses for each lead. No original table bytes or executable are bundled.

## Results on R173's authenticated Japanese layout

| Measure | Entry-rooted graph | With optional switch leads |
|---|---:|---:|
| ASM ranges | 256 | 256 |
| Reachable instruction addresses | 46,448 | 50,189 |
| Unreached instruction addresses | 10,893 | 7,152 |
| Basic blocks | 8,135 | 9,040 |
| Cyclic components | 210 | 211 |
| Argument-relative memory access contexts | 890 | 1,241 |
| Stack-relative memory access contexts | 4,173 | 4,205 |
| Absolute memory access contexts | 3,142 | 3,412 |
| Call sites | 1,963 | 2,267 |
| Call sites with at least one known argument-register origin | 1,244 | 1,508 |
| Observed normal return sites | 195 | 195 |
| Normal returns with visible SP restored | 180 | 180 |
| Unresolved indirect jumps | 90 | 92 |
| Distinct candidate switch edges | 0 | 128 |

The difference of 3,741 addresses is candidate-path coverage, not new matching code. The number of unresolved jumps increases because newly explored paths contain additional jumps. R175 reported 98 argument-relative records using a separate local-only scan; its scope and record definitions differ from this entry-rooted analysis, so the counts are not a like-for-like precision or recall measurement.

The named-table scan found 35 tables, 1,119 entries pointing to code, and five strict guarded dispatch leads, all in ASM intervals. The bundled example of `ecd_update_by_type` grows from 31 reachable instruction addresses to 1,032 of the interval's 1,121 instructions using candidate table edges (206 blocks, 58 call sites). Other indirect paths remain unresolved.

## Verification

```sh
python3 tests/verify_v3.py --baserom "$JP" --layout "$LAYOUT" \
  --out work/verification_v3.json
```

46 checks passed: synthetic branch/delay-slot and load-delay cases, agreeing and conflicting joins, loop convergence, stack spill/reload and alias invalidation, call-clobber behavior, return evidence, strict switch pattern acceptance/rejection, authenticated full scans, independent decoding of named table pointers and guarded dispatch entries, output accounting, and wrong-ROM rejection. This is static-analysis verification, not execution of retail routines in an emulator. V1/v2 verification reports remain historical; their implementation files are unchanged. No new compiler matching, executable build, or matching-C promotion was attempted in this tools-only revision. Current last verified progress remains 229,424 / 458,788 bytes (50.0065%).

## Next steps

Extend dispatch recognition with independently validated alternative compiler patterns; add interprocedural argument-use and stack-slot evidence, dominators and natural-loop recovery; then generate structured C hypotheses from supported subsets and validate them with differential execution plus the strict compiler matrix. Recover the authenticated historical compiler and complete matching-C tree before promoting new exact matches. Prioritize the 26 existing staged drafts using the combined V1/V2 and V3 reports.

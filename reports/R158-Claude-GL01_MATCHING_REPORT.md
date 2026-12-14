# Workstream B: historical matching decompilation report (R158-Claude-GL01)

Base: JP 5.877 Pass 362, the exact Pass 362 tree from the earlier matching sessions. It was copied into an isolated working directory; the original was left unmodified.

## Result

| Metric | Pass 362 | After this sweep |
|---|---:|---:|
| Matching C bytes | 229,424 | 229,424 |
| Matching C % (of 458,788) | 50.0065389679% | unchanged |
| C sections | 1,126 | 1,126 |
| ASM sections | 256 | 256 |

**There are no new historical matching promotions.** Nothing here should be counted as matching C.

## What was done

1. **Toolchain blocker resolved.** R94 recorded the compiler preflight as failed with "Exec format error".
   - That compiler (SHA-256 `0359379289db8e3904b8ed3b25b422ca631c8d71ab2f543d533c39ed2967764f`) is the same file used for every Pass 362 promotion.
   - It is a statically linked 32-bit i386 ELF. It runs natively on an x86-64 Linux host that can execute i386 binaries.
   - The R94 failure was a property of that host (no i386 execution), not a different or broken compiler.
2. **Full rebuild and strict verification of Pass 362 succeeded today** (`make setup; make verify-strict CC1PSX=<that cc1>`).
   - Rebuilt SHA: `968f3ed561728c4212b44a3593fcf4d5331f9858a6a482e78ba8581bb5b32401`.
   - Every section category matches exactly:
     - align: 961/961
     - asm: 256/256
     - c: 1126/1126
     - data: 1627/1627
     - reserve: 4/4
   - Log: `pass362_verify_strict_rebuild.log`.
   - So the matching pipeline (cc1 with the historical ASPSX handling, `pass83_compile_candidate.py` linked-address comparison and the exact-match gate) is runnable for future passes.
3. **Reclassification evidence.** I scanned all 103 "ordinary_candidate" ASM sections for signs of hand-written assembly.
   - `rotmatrix` (0x8006E8A8, 656 bytes) and `rotmatrixyxz` (0x8006EB38, 656 bytes) both:
     - open with a `nop`;
     - have no stack frame;
     - use only `$t` registers (218 references, no `$s`);
     - use `multu` on sign-extended operands.
   - Compiler output does not look like this. These are Psy-Q libgte hand-written routines and should move to the special (genuine assembly) category, which would leave 101 ordinary candidates.
   - The byte totals do not change. The layout and coverage files are unchanged; this is a recommendation for the owner.
4. **Matching attempt: `auto_func_8001a514`** (0x8001A514, 596 bytes; memory-card write-and-verify with CRC, 7 prior attempts).
   - 96 structural variants were compiled at the linked address with the historical compiler. They covered:
     - post-decrement and pre-decrement loop forms for the write, read and outer retry loops;
     - where `second` is initialised;
     - signed and unsigned CRC;
     - three forms of the compare loop.
   - I reviewed the string at 0x80010B04 in the retail image and added it as an explicit alias.
   - Best result: 588 bytes against the retail 596, with 107 differing words. **No match.**
   - Remaining differences: reorg's compensating `addiu +1` after the read and outer loops, and the stack-spilled `second` flag.

## Not done

- No new semantic drafts.
- No runtime integration of ECD or room functions.
- No permuter run.
- No Ghidra pass.

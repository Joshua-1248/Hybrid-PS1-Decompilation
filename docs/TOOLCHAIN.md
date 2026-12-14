# Toolchain notes

## Current bootstrap

The initial exact-rebuild path intentionally requires no Sony SDK binaries.  Exact retail words for promoted assembly functions are assembled with Clang's MIPS little-endian target; LLD places them at their original virtual addresses, and `llvm-objcopy` emits the flat PS-X EXE payload.

This proves the executable layout and gives us a stable checksum gate before compiler archaeology is finished.

## Matching C — next stage

The original compiler/version for Hybrid has not yet been proven.  The intended next stage is the standard PS1 matching-decompilation approach:

- old PlayStation GCC/`CC1PSX` candidate compilers,
- `maspsx` for Psy-Q/ASPSX-compatible assembly behavior,
- GNU MIPS assembler/linker or equivalent,
- a per-function diff tool such as objdiff/asm-differ,
- optionally splat once the segmentation/symbol manifest is mature enough to benefit from it.

No copyrighted Psy-Q compiler or SDK binary should be committed to the repository.

## Historical compiler sweep helper

Pass 7 adds `config/compiler_candidates.csv`, `src/compiler_probes/stream_probe.c`
and `tools/compiler_sweep.py`. A clean checkout contains no historical compiler
binary. `make compiler-sweep` therefore reports candidates as skipped until the
user places local compilers at the configured paths.

Current Clang MIPS output is useful for syntax checking but is not a plausible
matching compiler for the stream-reader probes: it introduces different frame
and unaligned-load patterns. Exact-C credit remains zero until a historical
compiler pipeline reproduces retail bytes.

`tools/function_diff.py <symbol> <candidate>` compares a flat or ELF `.text`
candidate directly against the corresponding Japanese baserom bytes.

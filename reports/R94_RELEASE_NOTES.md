# R94 — Decompilation-first sweep (R93 runtime retained)

## Scope and proof

Baseline: `Hybrid_PC_R93_SKIP_INTRO_SOURCE_LINUX_GCC_CLANG.zip`.
No runtime source, original reference source, generated AOT logic, renderer,
config options or production dispatch changed in R94. Both included Linux
executables are the byte-identical R93 binaries; no claim of a new runtime
build, new hardware renderer or FPS improvement. The new C drafts and tests
were compiled against the existing R93 GCC and Clang build objects (whose
production executable hashes match those in the R93 release). This is a
staging/source research revision, not a release of native replacements.

The private Japanese retail executable (SLPS-01102, 5.877) SHA-256 is
`968f3ed561728c4212b44a3593fcf4d5331f9858a6a482e78ba8581bb5b32401`.
The original disc and executable are not distributed. Layout coverage is
validated against this executable, but the complete historical matched source
and link map are not present and no fresh historical PS1 rebuild was made.

## Manual reconstruction

Two complete functions: `ecd_render_geometry_8002c768` (1536 original bytes)
and `ecd_render_vertical_primitive` (920 original bytes).
The first subsumes the prior 308-byte tail (included as a helper, no double
counting). Net newly staged coverage: 2148 bytes; total 6468 unique original
ASM bytes in 13 complete routines. No partial range is counted separately.

Both host compilers passed 1024 cases for each new complete draft:
- Textured geometry: 624 emitted, 336 projection rejected, 32 missing texture,
  32 buffer full; blend selections 138 / 181 / 152 / 153.
- Vertical primitive: 368 emitted (46 zero height), 592 depth rejected,
  64 buffer full.

Test state comparisons: full RAM, GTE data/control/command counts, meaningful
projection metadata fields, HI/LO, stack pointer and observed v0. Synthetic
fixtures execute the original AOT routines and the new drafts separately.
This is not full game equivalence or timing/interrupt equivalence. The drafts
use guest memory/GTE APIs and the textured geometry caller still invokes
original translated Psy-Q matrix helpers. No production substitution made.
No live campaign, physical GPU or FPS tests performed in this sweep.

## Matching pipeline recovery

Recovered owner-supplied `gcc-2.7.2-psx.tar.gz` from Library storage:
- Archive SHA-256: `500a459b3485e885a8d302cac23c2a4632f3900e03a09153f6190699fd723571`
- `cc1` SHA-256: `0359379289db8e3904b8ed3b25b422ca631c8d71ab2f543d533c39ed2967764f`
- Static i386 ELF with Sony Playstation GCC 2.7.2 identification strings.
- Native execution fails with `Exec format error`; no compatible i386 user
  emulator available in this environment. This is an execution blocker, not
  a claim that the compiler or archive is corrupt. Historical flags, linker
  scripts and the complete Pass 362 source are still required.

Also recovered `maspsx-master(3)(1).zip`, SHA-256
`760c65e103a623a6e2d6f4d8e50fec65519d992121dc853b19b14f49e84888fc`.
Neither tool archive is bundled. The public repository README examined this
sweep documents Pass 36, not Pass 362:
https://github.com/Joshua-1248/Hybrid-PS1-Decompilation/blob/main/README.md
No changes were made to that repository.

On a Linux host that can execute the recovered compiler, use e.g.:

```
python3 tools/decomp_compiler_preflight.py --cc1 /path/to/cc1 --out /tmp/sony-probe.json
# Or, if native i386 execution is unavailable and qemu-i386 is installed:
python3 tools/decomp_compiler_preflight.py --cc1 /path/to/cc1 --runner qemu-i386 --out /tmp/sony-probe.json
```

This verifies execution and assembly output only. Do not count it as a matched
routine. Recover the full Pass 362 project before promoting any C; preserve
historical per-function flags, relocations and ASPSX compatibility handling.
Require exact retail range comparison and complete retail SHA-256 rebuild for
promotion. Do not substitute the older GitHub checkout for the later checkpoint.

## Inventory and next targets

All 3974 historical layout intervals cover 829440 payload bytes without gaps
or overlaps. C 229424, ASM 229364, data 366863, align 2394, reserve 1395.
Historical matching-C progress: 229424/458788 = 50.006538967889306 percent.
256 historical ASM sections (103 ordinary and 153 special per Pass 362
handoff, not newly classified). 13 now staged, 243 not staged; these counts
include special assembly and are not a count of ordinary C functions remaining.

`reports/R94_decomp_inventory/unmatched_asm.csv` lists all 256 historical ASM
sections with exact addresses, sizes, stage file if applicable, retail-range
hashes. `rendering_address_window.csv` is an address-window subset for focused
review, not a semantic classification of all rendering code.

Next substantive targets: subdivided ECD geometry 0x8002cd68 (1772 bytes),
ECD primitives 0x8002b32c (1788), 0x8002bae4 (1244), 0x8002bfc0 (1668), model
setup 0x8002dc44 (1128), model renderer 0x8002e0ac (1100), visible-room
geometry 0x80030224 (7768), and flat/textured subdivision 0x8003213c (1236)
and 0x80032610 (1988). These targets are still original ASM, not new drafts.

For eventual native renderer integration, separate original visibility and
submission semantics from host GPU batching. Retain the Software renderer
and original translated implementations as comparison oracles until verified.
No matching-C promotion or OpenGL architectural rewrite completed in R94.

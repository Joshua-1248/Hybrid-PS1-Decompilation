# Matching decompilation roadmap

## Target policy

Japanese 5.877 is the canonical retail matching target because it predates Europe/USA 6.03. Europe, unreleased USA, Alpha 2.1 and the earlier Virtuoso-derived prototype are evidence/reference builds and later comparison targets.

## Milestones

- [x] M0 — exact JP PS-X EXE rebuild from user-provided baserom
- [x] M1 — manifest-driven binary/assembly split with checksum gate
- [x] Promote `load_evt` and six stream readers to named matching assembly
- [ ] Identify the original C compiler version/options by code-generation fingerprinting
- [ ] Add old-GCC/CC1PSX + maspsx matching-C pipeline
- [ ] Add per-function/object diff workflow (objdiff/asm-differ style)
- [ ] Separate/name Psy-Q library objects using loader/main-executable and external Psy-Q evidence
- [ ] Convert EVT parser/event handlers to matching C
- [ ] Convert LEV/room/world loader to matching C
- [ ] Convert ECD/player/AI/action subsystem to matching C
- [ ] Convert MUF/POD/POB resource/model pipeline to matching C
- [ ] Reconstruct JP data/link layout beyond preserved binary slices
- [ ] Add EU 6.03 and unreleased US 6.03 as later-version build targets
- [ ] Add disc extraction/rebuild only after executable matching infrastructure is stable

## Compiler policy

Do not guess the compiler version from SDK/library dates.  The compiler will be selected only after its generated MIPS is compared against small, well-understood Japanese retail functions.

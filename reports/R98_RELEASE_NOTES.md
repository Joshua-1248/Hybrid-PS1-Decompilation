# R98 — Targeting overlay and ECD dispatch

Baseline R97. Two complete manually reconstructed guest-state-aware C drafts:

* [8002e88c,8002ef20), 1,684 original bytes / 421 retained sites. Target
  position and height offset, cached position, eight-frame counter and
  81-unit depth threshold, 320-wide screen clamp, fixed-point rectangle
  interpolation and four F2 edges per admitted step, sprite marker and
  draw-mode packets. Original ordering-table slot 31 and capacity admission
  preserved; no speculative per-packet capacity checks added.
* [8002ef20,8002f748), 2,088 original bytes / 522 retained sites. ECD dispatcher
  with sign-based temporary entity conversion, descriptor table, guest jump
  table, directional billboard selection and mirrored flags, model flags,
  optional wireframe and geometry calls, temporary scale and height changes,
  actual original SetSp calls, common cleanup and diagnostic path. Uses the
  guest selector table; unknown case targets are rejected explicitly in this
  draft. No assertion of the numeric retail type-to-case mapping.

## Verification

Both compilers: 1,024 overlay comparisons and 1,024 dispatcher comparisons
(4,096 new). Overlay: 32 full-buffer cases, 485 other no-packet cases,
6,092 line packets and 234 textured marker packets per compiler. Actual
retained 8004790c and SetDrawMode calls execute; full guest RAM, scratchpad,
GTE state/command count, projection tags, HI/LO, saved registers, SP and
observed v0 compared. Draw-mode packets are counted separately from markers
and lines in the fixtures.

Dispatcher: 64 fixtures per synthetic selector value 0..15, 512 temporary
entity conversions, 1,824 call boundaries per compiler. All 14 candidate
case-entry addresses plus two out-of-range selector values exercised using
an explicitly synthetic table. Real retained SetSp calls; angle, diagnostic
and renderer calls intercepted on both paths, with logged target, return
PC, SP, meaningful argument registers, entity scale/height and descriptor
flags. Full guest RAM, scratchpad, GTE registers, HI/LO and preserved
registers compared. No v0 comparison (original C prototype unknown), no
caller-saved equivalence, no actual renderer execution in dispatcher tests,
no authentication of retail jump-table contents. Tests are Linux x86-64
/glibc with hash-pinned retained R93 executables loaded from temporary ELF
copies. Synthetic data, not a retail disc or live gameplay test. No claims
of interruptibility, malformed input handling or arbitrary aliasing.

R97 three suites and R96 primitive suite rerun: 4,096 combined regression
comparisons pass. Total 8,192 comparisons, zero failures in final runs.

Reproduce from project root:
```
for cc in gcc clang; do
  python3 tools/test_retained_overlay_oracle.py --compiler "$cc"
  python3 tools/test_retained_dispatch_oracle.py --compiler "$cc"
  python3 tools/test_retained_rendering_oracle.py --compiler "$cc"
  python3 tools/test_retained_ecd_oracle.py --compiler "$cc"
done
python3 tools/audit_retained_rendering_coverage.py --inventory reports/R98_decomp_inventory/rendering_address_window.csv --out /tmp/coverage.json
```

## Remaining graphics window / inventory

Historical matching C: 229,424 / 458,788 bytes (50.0065389679%), unchanged.
21 staged sections / 18,940 original ASM bytes; 235 unstaged sections /
210,424 bytes. Focused rendering window 19/24 sections, 18,352/33,736 bytes.
Five ranges remain, 15,384 bytes total. Retained micro source coverage audit:
8002a0fc 0/64, 8002a304 362/1034, 80030224 1942/1942,
8003213c 0/309, 80032610 425/497. Missing instruction sites in micro source
are not necessarily absent from native AOT executables; no reconstruction
claim based on missing sites. Next complete available source target is
80030224 (room geometry). Recover private Japanese retail P69.EXE to
regenerate full AOT listings for other ranges and authenticate data tables.
Historical compiler/build tree required for any new matching-C promotion.
No production runtime integration or rebuild; bundled binaries remain R93.

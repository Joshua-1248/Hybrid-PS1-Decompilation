# R100 — Retail room subdivision and model-file loader

Three complete staged semantic C routines are reconstructed directly from the
hash-authenticated Japanese P69.EXE: model-file load/relocation coordinator
`0x8002a0fc` (256 bytes), flat room subdivision `0x8003213c` (1236 bytes),
and textured room subdivision `0x80032610` (1988 bytes). The former is a
loader, not a primitive renderer. Both subdivision routines share the same
in-place four-child vertex subdivision code, fixed-point interpolation and
flat fallback packet helper. They retain different depth thresholds, the
original UV halving/truncation and wrap, GTE lighting and flag checks, and
ordering-table writes. Original production dispatch is untouched.

A freshly generated JP instruction oracle executes the complete three target
ranges on synthetic fixtures, using hash-pinned R93 runtime services through
private temporary ELF copies. Model CD load and relocation callees are explicit
seams: file reading and actual record relocation are not tested. For the
geometry routines PC crack-fix clipping is disabled, while no-affine/no-warp
options are varied. Full guest RAM (including stack and rejected packet writes),
GTE registers and command count, scratchpad, preserved registers, observed
v0, HI/LO, and projection/tag metadata are compared. Tests do not establish
cycle/load-delay accuracy of the drafts, abnormal-input safety, interrupt
behavior, original Sony compiler byte matching, actual retail level gameplay,
or equivalence under the optional PC crack fix. A UV placement error during
initial development was corrected before the successful final runs.

New differential tests: 1024 flat + 1024 textured + 512 loader per compiler,
5120 total. Flat: 54 empty, 970 emitted (290 multiple), 3096 F4 per compiler.
Textured: 202 empty, 822 emitted (246 multiple), 428 F4 and 1808 GT4 per compiler.
Regression suite: 512 R96 + 1536 R97 + 1024 R98 overlay + 1024 R99 retail
selector per compiler, 8192 total. All final comparisons pass.

Historical matching C is unchanged (229424 / 458788). Total staged coverage
24 ranges / 22420 bytes, 232 unstaged ASM sections / 206944 bytes. Focused
window 22 / 24 sections, 21832 / 33736 bytes. Remaining: model renderer
`0x8002a304` (4136 bytes) and room renderer `0x80030224` (7768 bytes).
The static remaining-renderer audit catalogs direct calls, branches, jumps,
indirect transfers, and GTE commands; it does not claim reconstructed C.

Reproduce with privately extracted JP executable (path is an example):

```sh
for cc in gcc clang; do
  python3 tools/test_r100_fresh_oracle.py --compiler "$cc" --baserom /path/to/Japan/P69.EXE
  python3 tools/test_retained_ecd_oracle.py --compiler "$cc"
  python3 tools/test_retained_rendering_oracle.py --compiler "$cc"
  python3 tools/test_retained_overlay_oracle.py --compiler "$cc"
  python3 tools/test_retained_dispatch_oracle.py --compiler "$cc" --retail-exe /path/to/Japan/P69.EXE
done
python3 tools/decomp_inventory.py --baserom /path/to/Japan/P69.EXE --out reports/R100_decomp_inventory
python3 tools/audit_r100_remaining_renderers.py --baserom /path/to/Japan/P69.EXE --out reports/R100_decomp_inventory/remaining_renderers.json
```

No production build or new byte-matching promotions. Both packaged R93
executables are unchanged; private retail executables, disc assets, and
fresh generated instruction code under build/ are excluded. Historical Sony
compiler and full Pass 362 source/object tree still required to verify matching.

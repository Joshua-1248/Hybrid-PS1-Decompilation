# R99 — Retail reference recovery

The user supplied Hybrid (Japan).7z and Hybrid (Europe).7z. The JP P69.EXE and SLPS_011.02 match the existing main/startup AOT generator SHA-256 requirements. Both EU executables were fingerprinted from the supplied archive (not independently authenticated against an external catalog).

All 256 original ASM ranges (229,364 bytes) match the R98 inventory's range hashes. The JP AOT generator now produces 114,697 distinct instruction address sites across 458,788 known code bytes, with zero missing or extraneous sites. This is coverage of instruction address markers, not a proof of instruction semantics. Existing generator reports 188 trap emissions; startup lowering reports 16 trap, 3 op_0_28, 1 COP0 and 1 op_0_63 unsupported emissions. These are not newly resolved by the audit.

All 1,117 missing graphics instruction sites recovered. The exact JP ECD dispatcher jump table is now tested using the actual P69.EXE supplied at runtime; the old synthetic case table is retained for complementary coverage. 1,024 cases per compiler per table: 4,096 comparisons passed; retained R93 oracle and synthetic entity fixtures, intercepted downstream calls, no end-to-end rasterization claim. No changes to the staged dispatcher implementation or production runtime.

To reproduce (paths are examples, preserve each region's files separately):

```sh
python3 tools/audit_retail_recovery.py \
  --jp-main /path/to/Japan/STARTUP/P69.EXE \
  --jp-boot /path/to/Japan/SLPS_011.02 \
  --eu-main /path/to/Europe/STARTUP/P69.EXE \
  --eu-boot /path/to/Europe/SLES_035.31
for cc in gcc clang; do
  python3 tools/test_retained_dispatch_oracle.py --compiler "$cc" --retail-exe /path/to/Japan/STARTUP/P69.EXE
  python3 tools/test_retained_dispatch_oracle.py --compiler "$cc"
done
```

Generated main and startup source stays local under build/ and is deliberately excluded from the distribution, along with retail executable and disc assets. The R93 binaries are unchanged; no new production build. Historical compiler and complete Pass 362 source/object tree still required to promote matching C. R98 historical progress and staged functions remain unchanged (50.0065%; 21 staged sections, 18,940 original ASM bytes). EU behavior remains a separate reference for genuine regional differences within a shared engine.

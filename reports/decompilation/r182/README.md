# Hybrid R182 — Matching C / GTE

Two independently byte-exact routines: `gte_nclip_positive` (0x80029D6C, 56 bytes) and `xbuild_8005defc` (0x8005DEFC, 324 bytes). The first returns whether the signed GTE NCLIP result is positive. The second tests a packed point against four ordered edges of a quad, rejecting on positive signed NCLIP and accepting otherwise. The latter uses unsigned shifts for packing signed coordinate halves. Both use explicit GTE hardware inline assembly (MTC2, NCLIP, SWC2 and the required delay NOPs); ordinary C generates the loads, coordinate packing, comparisons, branches and return sequence. Empty register constraints guide historical register allocation. Neither is a pure portable-C replacement, and the hardware instructions are not claimed as compiler-generated. No ordinary instruction sequence is inserted via assembly, no binary is patched. Both match every retail byte at the original address using authenticated GCC 2.7.2 PSX -O2, MASPSX 2.86 G0, Clang MIPS-I assembler, and LLD.

Proposed combined count (including C with GTE intrinsics): 230,060/458,788 bytes = 50.1452%; 1,129 C ranges and 253 ASM ranges. If excluding these hardware-intrinsic functions, the R181 count remains 229,680 bytes (50.0623%). Full historical tree relink remains outstanding. No runtime changes or new game binaries. The next related routine `xbuild_80020128` is included only as an unmatched draft (468 vs 464 bytes in its initial build); it has no semantic or exact-match validation. It is not counted.

## Reproduce

Use R180's historical compiler and Unicorn environment setup, including `HYBRID_I386_RUNNER` where necessary, then run:

```sh
python3 build_matches.py --toolkit /path/to/Hybrid_R180_Compiler_Execution \
  --cc1 /path/to/gcc-2.7.2-psx/cc1 --baserom /path/to/P69.EXE --out r182_build
```

The R181 baseline layout is included. The proposed layout includes both new functions as C with hardware intrinsics; use the baseline instead if tracking exclusively non-intrinsic C. Reports provide source and function hashes and exact comparison results. No retail ROM or compiler binary is included.

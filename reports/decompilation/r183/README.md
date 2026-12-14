# Hybrid R183 — Matching C / GTE

Two additional independently reproduced exact-byte functions at their original Japanese retail addresses:

* `split_8003207c` (192 bytes): emits a black flat-shaded quadrilateral using RTPT/RTPS, advances the 24-byte packet allocation cursor, and links it into ordering table entry 32. C generates packet fields, pointer arithmetic and the 24-bit DMA link operations. GTE loads, operations, stores and their required delays are explicit hardware intrinsics. The conservative register clobbers on the final GTE store prevent hoisting the subsequent masks.
* `xbuild_80020128` (464 bytes): tests the four ordered quad edges against separately calculated thresholds (via `edge_limit`, at 0x8001ffb0). C performs coordinate packing with unsigned shifts, calls, comparisons and early returns. GTE operations use explicit hardware intrinsics and an explicit memory output. Moving the register constraints after the first call resolved the last prologue scheduling differences.

Both were reproduced exactly from C with hardware intrinsics and empty register constraints, using authenticated GCC 2.7.2 PSX, MASPSX 2.86 G0, Clang MIPS-I assembly and LLD. The room renderer uses compiler -O2 -G0; the collision routine uses -O2. No ordinary machine instructions were injected or binary patches applied. All 656 bytes match; not pure portable C. No full historical relink or runtime changes. The proposed CSV extends R182, counting these routines with GTE intrinsics; excluding the four GTE-intrinsic functions added in R182–R183 leaves the R181 figure of 229,680 bytes unchanged.

## Reproduce

Set up the R180 historical compiler runner as documented there, then run:

```sh
python3 build_matches.py --toolkit /path/to/Hybrid_R180_Compiler_Execution --cc1 /path/to/gcc-2.7.2-psx/cc1 --baserom /path/to/P69.EXE --out r183_build
```

The R182 baseline CSV, proposed R183 CSV, linked symbol declarations, source, comparison reports and reproduction script are included. No retail executable or compiler binary is included.

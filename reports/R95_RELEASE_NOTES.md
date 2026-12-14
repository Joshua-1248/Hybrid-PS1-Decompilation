# R95 — Original graphics renderer reconstruction (R93 runtime retained)

Baseline: `Hybrid_PC_R94_DECOMPILATION_SWEEP_SOURCE_R93_BINARIES.zip`.
The user's video priority is interpreted as original graphics/rendering code
in the context of the OpenGL migration. This sweep targets ECD graphics,
not the separate boot executable's FMV decoder.

## Complete manual semantic C drafts

- `ecd_billboard_8002bae4.c`, [0x8002bae4,0x8002bfc0), 1244 bytes.
  Two projected vertical endpoints, signed screen-space extent, reverse
  winding, three lighting branches, four blend selections, FT4 UVs, CLUT,
  texture page, original single capacity test, and ordering-table linking.
  This is a billboard construction, not four independently projected vertices.
- `ecd_radial_8002bfc0.c`, [0x8002bfc0,0x8002c644), 1668 bytes.
  Four Gouraud line packets, lighting, depth-dependent radius, angle/table
  sampling, FT4 billboard and three original draw-mode packets. The original
  0x8004790c and 0x8009d5b4 helpers are still called through AOT dispatch.
  The first draw-mode packet precedes the depth rejection; normal successful
  execution allocates 156 total bytes (3*12 + 4*20 + 40). Rejected execution
  allocates 12 bytes. Preserve the original single capacity check and the
  lack of a second RTPT flag check; do not change retail behavior here.

Both functions compare original AOT execution and C draft separately with
synthetic fixtures on the authenticated Japanese retail P69.EXE. Each passes
1024 cases per host compiler, 4096 comparisons total across GCC and Clang.
Both cover 752 emitted cases, 240 depth/projection rejections, 32 full-buffer
cases per compiler. Billboard includes 512 reversed-winding emissions and
all four blend selections (196/177/183/196). State comparison covers complete
RAM, GTE data/control/command counts, projected vertex and cache tag fields,
HI/LO, stack pointer and observed v0. The initial draft provenance failure
was resolved by preserving the original packet-link instruction sites.
The initial radial fixture accidentally overwrote the shared draw-mode/
polygon cursor; corrected fixtures assert the actual 0/12/156 increments.
Final reruns all pass; see r95_* logs. Exceptional division trap paths,
all possible guest register values, timing, interruptibility and complete
campaign equivalence are not verified. These drafts are not a production
substitution or a historical byte-matching claim.

## Inventory

15 complete staged functions / 9380 unique original ASM bytes, +2912 bytes
from R94. Pass 362 historical matching C remains 229424/458788 (50.0065389679%).
All 3974 historical ranges cover 829440 payload bytes. New inventory has 241
unstaged ASM sections / 219984 bytes, including special assembly. The focused
rendering-address window contains 24 historical ASM sections / 33736 bytes:
13 staged / 8792 bytes, 11 unstaged / 24944 bytes. This is an address-window
subset, not total graphics completeness. See R95_decomp_inventory.
Next: ECD 0x8002b32c, subdivided ECD 0x8002cd68, model 0x8002a304,
0x8002dc44 and 0x8002e0ac, room renderer 0x80030224 and subdivision
0x8003213c / 0x80032610. Also review overlay 0x8002e88c / 0x8002ef20.

## Reproduction

Existing R93 GCC and Clang build object sets used for host differential tests.
Their linked production executable SHA-256 hashes equal the bundled binaries.
To reproduce with a private retail executable and fresh generated AOT sources:

```
make generate BASEROM=/path/to/P69.EXE
make BUILD=build/gcc CC=gcc build/gcc/test_r95_billboard build/gcc/test_r95_radial
build/gcc/test_r95_billboard /path/to/P69.EXE
build/gcc/test_r95_radial /path/to/P69.EXE
make BUILD=build/clang CC=clang build/clang/test_r95_billboard build/clang/test_r95_radial
build/clang/test_r95_billboard /path/to/P69.EXE
build/clang/test_r95_radial /path/to/P69.EXE
python3 tools/decomp_inventory.py --baserom /path/to/P69.EXE --out /tmp/r95_inventory
```

The direct test link was run with `-std=c11 -fwrapv -fno-strict-aliasing -O2`,
excluding main.o and music.o, with libcrypto, libdl and pthread. The new
Makefile targets are supplied for reproduction, not a new clean build claim.
Sony GCC 2.7.2 execution and full Pass 362 tree recovery remain blockers.
Original reference, runtime, generators and both bundled R93 executables
are unchanged. No new runtime compilation, live campaign, physical GPU
benchmark, OpenGL redesign, FMV work or PS1 whole-image matching performed.
No original disc or historical compiler binaries included.

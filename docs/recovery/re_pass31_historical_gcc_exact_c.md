# Pass 31 — Historical GCC 2.7.2-PSX Exact-C Conversion

Pass 31 switches the matching-C effort from approximate modern-Clang code generation to the historical Sony PlayStation GCC family identified for the Japanese 5.877 executable.

## Historical compiler used

The compiler archive supplied for validation is `gcc-2.7.2-psx.tar.gz` from `decompals/old-gcc` release 0.17.

- archive SHA-256: `500a459b3485e885a8d302cac23c2a4632f3900e03a09153f6190699fd723571`
- archive size: 3,424,149 bytes
- compiler front end: GCC 2.7.2 Sony PlayStation target
- `cc1` self-identifies in generated assembly as `GNU C 2.7.2 [AL 1.1, MM 40] Sony Playstation compiled by GNU C`
- matching flags used: `-O2 -G0 -mips1 -mcpu=3000 -msoft-float`

The supplied compiler binary is a static 32-bit i386 Linux executable. The validation host cannot execute IA32 directly, so it was run through a user-supplied static `qemu-i386` binary. Neither compiler nor emulator binary is distributed in the source package.

## Build wrapper

`tools/cc1psx_compile.py` performs the narrow historical-compiler path used by the functions promoted in this pass:

1. preprocess C with the project Clang preprocessor (`-E -P -nostdinc`);
2. run GCC 2.7.2-PSX `cc1` with the flags above;
3. materialize GCC's `#nop` PSX load-delay markers;
4. expand the `move` pseudo-op as `addu dst,src,$zero`, matching the historical assembler behavior observed in retail;
5. assemble the generated MIPS source;
6. trim only zero tail-alignment padding from the standalone object to the catalogued retail span;
7. wrap the exact compiled bytes in the fixed linker section and preserve the public symbol.

The wrapper is intentionally conservative. It is not a general replacement for ASPSX/maspsx; branch-heavy or relocation-bearing functions should only be promoted after their assembler behavior is separately proven.

## Exact-C promotions

31 physical functions, 812 bytes total, were promoted from exact ASM to exact C.

### Stream readers — 328 bytes

- `stream_read_s8` — 28 bytes
- `stream_read_u8` — 28 bytes
- `stream_read_s16le` — 56 bytes
- `stream_read_u16le` — 48 bytes
- `stream_read_le32_0` — 84 bytes
- `stream_read_le32_1` — 84 bytes

The 16/32-bit readers required preserving the original statement order: the cursor is advanced/stored before each byte load. That source ordering causes GCC 2.7.2 to reproduce the retail register allocation and PS1 load-delay NOPs exactly.

### Small game/helpers — 144 bytes

- `crossbuild_static_8001fd9c` — 8 bytes
- `auto_leaf_8004cdc0` — 8 bytes
- `auto_leaf_8004cdc8` — 8 bytes
- `auto_leaf_80027db4` — 24 bytes
- `crossbuild_static_80049158` — 20 bytes
- `crossbuild_static_8004d770` — 20 bytes
- `auto_leaf_80054574` — 28 bytes
- `crossbuild_static_8001ff94` — 28 bytes

`crossbuild_static_8001ff94` requires a volatile state load to retain the retail ordering of mask construction and the load.

### LIBGPU primitive initializers — 340 bytes

17 functions at 20 bytes each:

- `SetPolyF3`, `SetPolyFT3`, `SetPolyG3`, `SetPolyGT3`
- `SetPolyF4`, `SetPolyFT4`, `SetPolyG4`, `SetPolyGT4`
- `SetSprt8`, `SetSprt16`, `SetSprt`
- `SetTile1`, `SetTile8`, `SetTile16`, `SetTile`
- `SetLineF2`, `SetLineG2`

Each is reconstructed as the natural two-field primitive initializer: packet length at byte +3 and command opcode at byte +7. GCC 2.7.2 generates the exact five retail instructions, including the final store in the return delay slot.

## Retail verification

After all 31 promotions, a clean linked `P69.EXE` rebuilt to the canonical Japanese retail SHA-256:

`968f3ed561728c4212b44a3593fcf4d5331f9858a6a482e78ba8581bb5b32401`

Result: **MATCH**.

The retail executable is not distributed with this package.

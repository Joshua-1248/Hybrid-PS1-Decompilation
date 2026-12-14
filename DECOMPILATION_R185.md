# Hybrid R185 — cumulative source

Internal root and all existing paths retained from R184. Original R173 runtime and binaries unchanged.

## New exact matches

| Function | Address | Bytes | Description |
|---|---|---:|---|
| xbuild_8006e6cc | 0x8006E6CC | 48 | Load packed rotation matrix into GTE control registers |
| xbuild_8006e6fc | 0x8006E6FC | 48 | Load packed colour matrix into GTE control registers |
| set_geom_offset | 0x8006E87C | 24 | Convert screen offset to 16.16 fixed point and load GTE |

All three compiled from C with explicit GTE hardware intrinsics using authenticated GCC 2.7.2 PSX, -O2 -G0, MASPSX 2.86 G8, Clang MIPS-I assembler and LLD. Exact retail comparison at linked addresses passed. CPU loads and arithmetic compiler generated.

Inventory including hardware intrinsics: 230,900/458,788 bytes (50.3283%), 1,136 C ranges, 246 ASM ranges, 227,888 unmatched bytes. +120 bytes across three new functions. The inherited 229,424-byte Pass 362 baseline is not fully source-backed in this archive. All ten post-baseline exact functions have source here. The split_8003abbc diagnostic candidate remains unmatched and unverified; excluded from progress.

No full historical relink or fresh PC runtime builds. No compiler binaries or original game executables added.

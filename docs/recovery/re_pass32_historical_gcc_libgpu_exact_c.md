# Pass 32 — Historical GCC 2.7.2 LIBGPU exact-C promotion

Pass 32 continues the historical Sony PlayStation GCC 2.7.2 path proven in Pass 31.
All promoted routines are ordinary C compiled with `-O2 -G0 -mips1 -mcpu=3000 -msoft-float` through `tools/cc1psx_compile.py`.
No inline assembly, naked functions, emitted instruction words, or binary substitution is used.

Promoted from exact ASM to exact C:

- `0x8006F158..0x8006F170` `GetClut` — 24 bytes
- `0x8006F210..0x8006F22C` `NextPrim` — 28 bytes
- `0x8006F22C..0x8006F248` `IsEndPrim` — 28 bytes
- `0x8006F2E4..0x8006F2FC` `TermPrim` — 24 bytes
- `0x8006F4A0..0x8006F4C0` `SetLineF3` — 32 bytes
- `0x8006F4C0..0x8006F4E0` `SetLineG3` — 32 bytes
- `0x8006F4E0..0x8006F500` `SetLineF4` — 32 bytes
- `0x8006F500..0x8006F520` `SetLineG4` — 32 bytes

Total: **232 bytes / 8 physical functions**.

The reconstructed source shapes are the canonical Psy-Q operations: CLUT bit packing,
24-bit ordering-table tag handling, and line primitive length/code initialization.

## Validation

A clean source-only link produced payload SHA-256:

`64526664d3ca70f9627eacf2bacdbfddb5b11706cffbe79c648fd8c91888cb77`

This is byte-identical to the previously retail-validated Pass 31 payload.

## Deferred candidates

`0x80044448` recompiles to the correct arithmetic but GCC's assembly places the
`li 0x1000` in a branch delay slot whereas retail contains an explicit nop. It
remains exact ASM until ASPSX/maspsx behavior is reproduced.

`player_add_ammo` and `weapon_unlock_slot` were re-tested with the real GCC 2.7.2
compiler. Their reconstructed C is structurally close but does not yet reproduce
retail instruction ordering/address formation exactly, so both remain exact ASM.

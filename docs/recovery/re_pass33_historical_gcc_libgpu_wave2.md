# Pass 33 — Historical GCC 2.7.2 LIBGPU exact-C wave 2

Pass 33 continues the verified Sony PlayStation GCC 2.7.2 path using
`-O2 -G0 -mips1 -mcpu=3000 -msoft-float` through `tools/cc1psx_compile.py`.

Promoted from exact ASM to ordinary matching C:

- `0x8006F0E0..0x8006F11C` `SetDefDispEnv` — 60 bytes
- `0x8006F11C..0x8006F158` `GetTPage` — 60 bytes
- `0x8006F2C0..0x8006F2E4` `CatPrim` — 36 bytes
- `0x8006F520..0x8006F54C` `SetDrawTPage` — 44 bytes

Total: **200 bytes / 4 physical functions**.

`SetDrawTPage` is sensitive to source evaluation order. Retail tests `dtd`
before `dfe`; preserving that natural expression order reproduces the retail
branches and immediates exactly.

## Validation

A clean source-only link is byte-identical to the previously retail-validated
Pass 32 payload:

`64526664d3ca70f9627eacf2bacdbfddb5b11706cffbe79c648fd8c91888cb77`

## Deferred nearby SDK candidates

`SetSemiTrans`, `SetShadeTex`, `SetPriority`, `AddPrim`, `AddPrims`, `MargePrim`,
and `TransMatrix` are semantically reconstructed but remain exact ASM because
historical assembler scheduling, control-flow shaping, or register allocation
does not yet reproduce retail bytes. No instruction-shaped C was accepted.

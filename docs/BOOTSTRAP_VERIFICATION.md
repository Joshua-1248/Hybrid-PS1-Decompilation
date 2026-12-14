# Bootstrap verification

Primary target: Hybrid Japan 5.877 (`SLPS-01102`), dated 1997-10-20.

Verified locally from the user-supplied retail `P69.EXE`:

- load address: `0x80010000`
- entry PC: `0x8006C8C0`
- payload size: `0xCA800`
- full executable size: 831,488 bytes
- expected/rebuilt SHA-256: `968f3ed561728c4212b44a3593fcf4d5331f9858a6a482e78ba8581bb5b32401`

The generated `build/jp/P69.EXE` matched the retail executable exactly.

Current manifest-driven split (Pass 7):

- matching assembly: 79,380 bytes (9.5703%)
- matching C: 0 bytes
- preserved baserom slices: 750,060 bytes (90.4297%)
- promoted exact-assembly symbols: 219

The exact promoted tree now includes the EVT module, ECD action/type/AI backbone, ECD pool lifecycle and room relinking, model relocation/loading, gun and level loaders, the gameplay PRNG, stream readers, the MainMan player-ECD initializer, and selected high-confidence Psy-Q routines.

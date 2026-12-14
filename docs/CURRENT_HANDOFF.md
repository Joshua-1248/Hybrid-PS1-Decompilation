# Hybrid PSX decompilation — Pass 36 handoff

Target: Japanese Hybrid / Psalm 69 5.877 (`SLPS-01102`).

## Exact state

- JP payload: 829,440 bytes
- Exact ASM: 456,680 bytes (55.0588%)
- Exact C: 2,108 bytes (0.2541%)
- Recovered data: 366,863 bytes (44.2302%)
- Semantic reconstructed: 825,651 bytes (99.5432%)
- Resolved pad/reserve: 3,789 bytes (0.4568%)
- Source represented: 829,440 bytes (100%)
- Opaque preserved: 0 bytes

Canonical linked payload SHA-256 remains:
`64526664d3ca70f9627eacf2bacdbfddb5b11706cffbe79c648fd8c91888cb77`

## Pass 35 -> 36 exact-C promotions

- `0x8003F664..0x8003F6E4 evt_var_threshold` — 128 bytes
- `0x8003F780..0x8003F820 evt_var_inc_threshold` — 160 bytes

Delta: +288 exact-C bytes / -288 exact-ASM bytes.

## ASPSX compatibility result

Sony GCC emits `lh $3,g_event_vars($2)` for `evt_var_threshold`. Sony ASPSX expands this symbolic indexed memory form through `$at`; LLVM's assembler reuses the destination register. `tools/cc1psx_compile.py` now has an opt-in `--aspsx-indexed-symbols` transform, enabled only for proven sections. The resulting full linked image is byte-identical.

## Prototype follow-up

`docs/re_pass36/prototype_xref_followup.md` records new Alpha 2.1 xrefs for the camera/debug status cluster, `ECD TEST OP`, and the `FAILED TO INIT MAINMAN ECD` diagnostic. These are historical semantic evidence and do not override the JP target.

## Rejected near-match

`evt_if_room_action_flags_lt_var` has reconstructed natural C and the correct size, but GCC evaluates/loads `g_rooms` and `g_event_vars` in a different order than retail. It remains exact ASM.

## Next work

1. Apply the ASPSX indexed-symbol rule to other historical-GCC near-matches where raw cc1 output proves the same pseudo-op discrepancy.
2. Continue prototype xref migration for camera/ECD globals and weapon/item tables.
3. Test additional EVT handlers with relocation-backed globals, keeping the complete payload hash as the hard gate.

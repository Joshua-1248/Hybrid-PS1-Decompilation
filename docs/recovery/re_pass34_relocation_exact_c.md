# Historical GCC relocation-preserving exact-C path

Pass 34 extends the Sony GCC 2.7.2 wrapper with an opt-in mode that preserves
relocations from the historical compiler object rather than flattening `.text`
to raw bytes and re-wrapping it.

The default remains the conservative raw-text path for already proven leaf
functions.  `GCC272_RELOC_SECTIONS` in the Makefile selects functions requiring
real linker symbol resolution.

Initial proof:

| JP range | Function | Bytes | External/global symbol |
| --- | --- | ---: | --- |
| 0x8003F618..0x8003F638 | evt_var_set | 32 | g_event_vars @ 0x80151548 |
| 0x8003F638..0x8003F664 | evt_var_add | 44 | g_event_vars @ 0x80151548 |

Final source-only payload SHA-256:
`64526664d3ca70f9627eacf2bacdbfddb5b11706cffbe79c648fd8c91888cb77`

Result: byte-identical to the canonical validated payload.

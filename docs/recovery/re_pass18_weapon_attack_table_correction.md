# Pass 18 correction: full attack-definition table

The canonical JP attack-definition family is **32 records x 0x2C bytes** at
`0x8008968C..0x80089C0C` (1,408 bytes).

- records 0..25 are also the 26 weapon-state slots used by ownership/selection code;
- records 26..31 are attack-only tail definitions;
- `0x80089C0C` is independently established as the seven-entry ammo-max table base.

This supersedes the temporary Pass 18 truncation at `0x80089B04`, which had
confused the end of the 26 weapon-slot subset with the end of the wider attack table.

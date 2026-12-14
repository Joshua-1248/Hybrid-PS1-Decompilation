# Pass 18 correction: static actor-animation table

The serialized Japanese retail actor-animation script-pointer table is:

- **base:** `0x8008B204`
- **end:** `0x8008B504`
- **shape:** 12 rows x 16 pointers
- **size:** 768 bytes

This supersedes the Pass 9 identification of `0x80089B04` as that table.
`0x80089B04` is a separate runtime/script-selection state region.

## Evidence

1. The 192 words at `0x8008B204..0x8008B504` are valid script pointers.
2. They match the twelve actor rows already recovered independently in
   `docs/re_pass9/actor_animation_rows_jp.csv`.
3. Recovered actor update/animation code addresses individual columns in these
   rows (for example the actor-family paths reference addresses in the
   `0x8008B204` range after selecting a type row and animation slot).
4. The Pass 18 script parser validates every seeded target under the known
   four-byte entity-script grammar.
5. The reconstructed table rebuilds byte-for-byte to the Japanese retail EXE.

The headers therefore expose `HYBRID_ACTOR_ANIM_TABLE_ADDR` for the serialized
static table and reserve `HYBRID_ECD_RUNTIME_ANIM_STATE_ADDR` for the distinct
`0x80089B04` runtime region.

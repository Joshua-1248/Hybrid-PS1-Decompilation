# Pass 14 — EU research cross-check: weapon/attack records

The user's newly supplied reverse-engineering notes are European retail research. They are used as
cross-build evidence only; Japanese 5.877 remains canonical.

## Byte identity

The 26 × `0x2C` weapon/attack table is at JP `0x8008968C` and EU 6.03 `0x8008FEF4`.
The complete 1,144-byte table is byte-identical between those builds. This makes EU gameplay
observations unusually useful for field semantics while still requiring Japanese code verification.

## Newly promoted fields

- `+0x00` = `impact_damage` / base direct-hit damage. Japanese `weapon_fire` and related hit paths
  load this signed halfword and pass it into the attack/hit routine. The EU observed weapon damage
  values align strongly with this field for melee, pistols, rifles, and flechette pellets.
- `+0x0E` = `projectile_type`. Projectile fire paths load this signed halfword and pass it to
  `ecd_alloc`, proving it is an ECD type ID.
- `+0x18` = `blast_radius` and `+0x1C` = maximum blast damage remain previously proven fields.

## Slots 0..7

Japanese player initialization sets ownership on `weapon_table[character_index]` and
`weapon_table[character_index + 4]`. The character-name order is George, Akiko, Alien, Brad.
Therefore slots 0..3 are character-specific innate/melee attacks and 4..7 are the corresponding
starting firearms. EU observations suggest the concrete names below, but those names are preserved
as cross-build research rather than surviving JP symbols:

| slot | role | EU research identity | +0x00 |
|---|---|---|---:|
| 0 | George innate/melee | George melee | 12 |
| 1 | Akiko innate/melee | Akiko melee | 20 base table value |
| 2 | Alien innate/melee | Alien Eye melee | 12 |
| 3 | Brad innate/melee | Brad melee | 12 |
| 4 | George starting firearm | Makenhoff AP1 | 12 |
| 5 | Akiko starting firearm | Arasako PP-12 | 5 |
| 6 | Alien starting firearm | Arasako ME12 | 16 |
| 7 | Brad starting firearm | Gleck MK-Z | 8 |

Do not equate observed total explosive damage with `+0x00`: projectile impact, blast falloff, and
other runtime effects can combine.

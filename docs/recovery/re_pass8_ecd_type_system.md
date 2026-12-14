# JP retail ECD type system — Pass 8

Japanese 5.877 uses a **210-entry entity-type definition table** at
`0x800878F4`. Each record is `0x24` bytes and is indexed directly by the first
argument to `ecd_alloc()`. `init_mainman_player_ecd()` calls `ecd_alloc(0, ...)`,
which proves type 0 is MainMan/the player.

`include/game/ecd_type_def.h` represents the fields copied by `ecd_alloc()`.
Unknown record members remain neutral rather than receiving speculative names.

## Retail object names: IDs 20..79

A developer/display-name pointer table maps ECD IDs 20 through 79 directly to
item/object names. The complete mapping is preserved in
`ecd_type_names_jp.csv` and `include/game/ecd_types.h`. It includes ammo,
keys, mission objects, consumables and all sixteen named weapons.

Almost all of these IDs use the large type switch's default/inert update path,
which is consistent with pickup/world-object behavior. Notable special cases
include Rope (45), unknown display-name type 46, and unknown display-name type
50; these have custom init/update logic and remain under investigation.

## Actor archetypes: IDs 92..103

Retail contains this original developer-facing archetype list:

1. Fast Flyer
2. Slow Flyer
3. Male
4. Female
5. Light Kop
6. Fujichima
7. Boss
8. MaleX
9. Gundam
10. FemaleX
11. Sphere
12. Generator

The 12-row developer-archetype animation evidence and the `default_anim_script` pointer in each 0x24-byte
ECD type definition independently map IDs 92..101 to rows 0..9. IDs 102/103
complete the same consecutive table as Sphere/Generator; this last pair is
identified by table order rather than an independently unique animation
pointer, and that distinction is retained in the CSV evidence.

The update switch then proves the runtime families:

- 92/93 -> `ecd_update_flyer`
- 94..101 -> `ecd_update_character`
- 102 -> `ecd_update_sphere`
- 103 -> a Generator-specific case in `ecd_update_by_type`

The matching assembly contains named internal case labels for these paths.

## Generated evidence

- `ecd_type_names_jp.csv`
- `ecd_type_defs_jp.csv`
- `ecd_actor_type_defs_jp.csv`
- `actor_archetype_animation_rows_jp.csv`
- `ecd_type_init_groups_named_jp.csv`
- `ecd_type_update_groups_named_jp.csv`


## Pass 9 correction

The per-type 16-slot actor animation-pointer matrix is at JP `0x80089B04`. The earlier generic `resource_table` field name is superseded by `default_anim_script`; `ecd_alloc()` copies that pointer into the ECD script state.

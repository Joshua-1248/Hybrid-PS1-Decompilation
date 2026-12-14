# Shared ECD/FX entity-script engine — JP 5.877

This pass promotes the script VM as an explicit source subsystem rather than
an animation-only detail.

## Runtime format

`HybridEntityScriptEntry` is four bytes (`s16 value`, `s16 param`). Positive
`value` entries are ordinary animation/frame values whose `param` is a timer.
The negative controls are `-1` loop, `-2` command, `-3` terminate/deactivate,
and `-4` rewind one entry.

The 45-way command interpreter begins at `0x80018018`. The compact FX pool uses
the same bytecode, but a 60-byte gate at `0x8008A424` allows only command IDs
0, 1, 2, 5, 6, 22, 28, 35 and 38 to execute on the shorter FX record.

`config/jp_entity_script_opcodes.csv` is the canonical opcode map and records
handler address, actor usage, FX-script usage, FX compatibility, current
behavior description and confidence.

## Explosion/attack command family

Commands 3, 4, 9, 10 and 26 set `ECD.var6` to 16, 22, 19, 20 and 23
respectively, then converge on JP `0x8003C638`, now descriptively named
`ecd_apply_explosion_attack`.

The selected `0x2c`-byte attack definition at `0x8008968C` supplies a blast
radius at `+0x18` and maximum blast damage at `+0x1c`. The helper applies
distance-falloff damage to nearby ECDs and creates explosion/effect entities.
This is therefore an explosion/blast application path, not a generic weapon
fire routine. The exact original MotiveTime name and weapon identities of the
five selected slots remain unknown.

## Generic FX-safe commands

Command 22 is a high-confidence random FX burst emitter. It creates one to
four FX records at randomized offsets around the entity.

Command 38 is deliberately recorded as `spawn_ecd_type_55`, not “spawn FX”.
Type 55 is named CHEMICAL SAMPLE by a separate pickup/object-name table, but
that name is not automatically assumed to describe every runtime use of ECD
ID 55.

## Effect-origin resolver

JP `0x80017E78..0x80018018` is promoted as `ecd_resolve_effect_origin`. It
creates a temporary type-11/type-12 FX attachment, resolves the resulting
world coordinates, applies selector-dependent scale adjustment, validates the
attachment relationship and tears the temporary FX down. Several attack
script paths use it before spawning their final effects/projectiles.

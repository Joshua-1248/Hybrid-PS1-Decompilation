# Entity animation/script VM and FX pool — JP retail

## Shared script entry

The JP engine uses a 4-byte script entry shared by normal ECD actor animation
and the compact FX pool:

```c
typedef struct HybridEntityScriptEntry {
    s16 value;
    s16 param;
} HybridEntityScriptEntry;
```

For ordinary animation entries, `value >= 0` is the current animation/frame
value and `param` is the duration/countdown. Four negative `value` controls are
handled by the update loops:

- `-1`: restart from the script start;
- `-2`: execute command opcode `param`;
- `-3`: terminate the scripted object (ECDs are marked for removal; FX slots
  are deactivated);
- `-4`: rewind one 4-byte entry.

This corrects the earlier provisional interpretation that both halfwords were
always a command argument/opcode pair.

## ECD actor animation

Common flyer/character updates index a 16-pointer row as
`gEcdAnimationScripts[ecd->type_id][ecd->next_anim]`. The table base is
**Historical Pass 9 address: JP 0x80089B04. Pass 18 correction:** the serialized 12 x 16 actor script-pointer table is actually **JP 0x8008B204..0x8008B504**. `0x80089B04` is a separate runtime/script-selection state region. The earlier Pass 9 address must not be used for the static table.
Rows 92..101 align exactly with the developer archetype names and their
`HybridECDTypeDef.default_anim_script` values.

JP `0x8003A148` (`ecd_set_anim_script`) stores the selected script as both the
script start and current cursor, then caches the first entry's `value` at
ECD+0x4c and its `param` countdown at ECD+0x10.

## Shared command interpreter

JP `0x80018018..0x800192D8` is one 45-opcode command interpreter. ECD animation
loops call it when a script entry's `value` is `-2`. The full target map and
current semantic evidence are in `entity_script_opcodes_jp.csv`.

The command set mixes actor and visual-effect operations. Proven examples
include scale changes, facing changes, ECD flag changes, conditional script
selection, random FX bursts, and spawning ECD types 200, 203 and 204.

## Compact FX pool

A second scripted runtime uses the same script format:

- pool base: `0x800EBD20`;
- entries: **140**;
- record size: **0x24**;
- FX type definition table: `0x800874F4`;
- type definitions: **64 x 0x10 bytes**.

The 64-entry FX type table ends exactly at `0x800878F4`, the beginning of the
210-entry ECD type-definition table. Types 59..63 are zero-filled in JP
retail; types 0..58 occupy the live definition region.

`fx_alloc` (`0x80033300`) scans for a free FX slot and falls back to a
pseudo-random replacement when all 140 are active. It initializes position,
room, parent ECD information, scale, script and callback state from the FX type
definition.

`fx_update_all` (`0x8003352C`) runs each active type callback and advances the
same `-1/-2/-3/-4` script controls. A 60-byte compatibility table at
`0x8008A424` prevents the compact 0x24-byte FX object from executing ECD-only
commands. In retail, FX-compatible command IDs among the 45 implemented
commands are:

`0, 1, 2, 5, 6, 22, 28, 35, 38`.

## Room render chains

JP `0x8003372C` rebuilds a second room-linked view used for rendering:

- `Room +0x60` = ECD ownership/update chain;
- `Room +0x64` = heterogeneous render chain;
- `ECD +0x00` and `FX +0x00` are the common next-render pointers.

The routine clears the render heads for a room list, walks the ECD ownership
chains, then walks all 140 active FX records and inserts both object classes
into the appropriate room render chains.

# Prototype semantic backports — supplied executable pass

Canonical target: Japanese retail Hybrid / Psalm 69 5.877.
Historical references:

- Early prototype `PSX (Prototype 1).EXE`: SHA-256 `45bf626eb35c69aa4c3cf5b061a3bcebf295138d5a09ac7c05b50d0610afd30d`, payload `0x52000`, entry `0x8003CCC8`.
- Alpha 2.1 `PSX (Prototype 2).EXE`: SHA-256 `57d7195d7df2bba01d06f8f5553f788bc2c195830a394f9a1124b1399ed41024`, payload `0xA3800`, entry `0x80051FD4`.

The supplied EXEs are evidence only; Japanese retail remains authoritative.

## Virtuoso residue rule

The early prototype retains `c:\\psx\\vir\\...` paths and Virtuoso resources including
`$boot/TitlesR/Sea.BIN`, `House.BIN`, `Mars.BIN`, and `Mars0..Mars8` level-resource families.
Alpha 2.1 has moved to `c:\\psx\\69\\...` and `P69_00..P69_08` but still retains `Mars8` residue.
Treat Sea/Marine, House/Haunted House, and Mars names as Virtuoso-lineage evidence unless surrounding code proves active Hybrid reuse.

## Player-start subsystem — strong semantic mapping

Alpha 2.1 preserves diagnostics and a complete implementation that maps cleanly to the retail player-start subsystem despite structural changes.

| Role | Alpha 2.1 | JP 5.877 | Evidence |
| --- | --- | --- | --- |
| reset count | `0x8003A328` | `0x80035738 player_starts_reset` | clears start count |
| mark all starts free | `0x8003A338` | `0x80035744 player_starts_mark_free` | iterates entries and writes availability field |
| choose random/free start | body begins `0x8003A3A8` | `0x8003579C player_start_choose_free` | random modulo count, skips unavailable entries, copies XYZ, resolves room/height, same `BAD PLAYER START` / `NO PLAYER STARTS FREE` diagnostics |
| choose auto/player-one start | `0x8003A510` | `0x800359A4 player_start_choose_auto` | searches `+0x08` flag, copies XYZ, resolves room/height, same `BAD AUTO PLAYER START` / `NO PLAYER ONE START` diagnostics |
| add start | `0x8003A644` | `0x80035AC0 player_start_add` | max 8, writes XYZ/availability/auto flag, same `TOO MANY PLAYER START OBJECTS` diagnostic |

### Structural evolution

Alpha 2.1 globals:

- count: `0x80080804`, accessed with `LH/SH` => signed/16-bit storage.
- start array: `0x80080808`.
- Alpha entry stride: **0x0A bytes**. Index math is `i*5*2`; fields used are `+0x00`, `+0x02`, `+0x04`, `+0x06`, `+0x08`.

JP 5.877 globals:

- `gPlayerStartCount`: `0x8009E5E4`, 32-bit `LW/SW` storage.
- player-start pool: `0x800A4884`.
- retail entry stride: **0x0C bytes**. Index math is `i*3*4`; the known fields remain at `+0x00..+0x08` and retail adds a halfword at `+0x0A` (`unk_0a` pending semantic identification).
- maximum remains **8 entries**.

Therefore the player-start subsystem is inherited source lineage but was actively revised between Alpha 2.1 and retail. This explains why exact/normalized binary fingerprinting does not match the Alpha implementations directly to retail.

## MainMan initialization evolution

Alpha `0x80051570` is the ancestor of retail `0x8006C5A4 init_mainman_player_ecd`.
Both reset/mark player starts, obtain a start position, allocate the player ECD, and use the diagnostic `FAILED TO INIT MAINMAN ECD` on allocation failure.

Alpha still has a branch that can obtain an explicit preconfigured player start from a per-player structure; otherwise it calls the automatic-start selector (`0x8003A510`). JP retail has simplified this path and directly calls `player_start_choose_auto` after marking starts free. This is a behavioral/source-structure evolution, not merely relocation.

## Backport policy

Prototype names/strings may establish source-era terminology and subsystem identity, but do not replace JP behavior. Promote a prototype-derived name into the retail catalog only when at least one of the following holds:

1. direct cross-build function-body/callgraph correspondence;
2. stable diagnostic/resource string xrefs around the corresponding routine;
3. stable data-layout/global-access pattern with compatible semantics;
4. corroboration from later EU/US sibling builds.

Exact-C status remains independent and still requires byte-identical Japanese retail output.

## POD/model loader evolution — strong semantic mapping

Alpha 2.1 `0x8002D774..0x8002DA78` is the direct ancestor of JP retail
`0x8002A000 load_model`.  The Alpha routine is 772 bytes because it still
contains the POD relocation/fixup work inline; retail refactors this path into
`0x80029DF4 model_relocate` (524 bytes) plus `0x8002A000 load_model` (240 bytes).
The split preserves the same fundamental POD header semantics.

Alpha diagnostic xrefs inside `0x8002D774` prove:

- `+0x00` byte = frame count (`Frames %d`)
- `+0x01` byte = vertex count (`Vertices %d`)
- `+0x02` byte = face count (`Faces %d`)
- `+0x04` halfword = material/texture descriptor index used during face UV/material fixup
- `+0x08` dword = draw offset (`Draw Offset %d`)
- `+0x0C`, `+0x10`, `+0x14` = relative offsets converted into runtime pointers

The Alpha loader also emits `Failed to load model '%s'` and
`Loaded model '%s', %d bytes long, %d bytes remaining.`.  Retail retains the
same loading role but changes the diagnostics and separates the relocation
routine.  This is source-lineage/refactoring evidence, not an exact-code match.

## Level loader continuity

The level-map loader is independently anchored in all known development/final
builds by the `Couldn't read level file` diagnostic:

- early prototype: `0x8001E124`
- Alpha 2.1: `0x8004D68C`
- JP 5.877: `0x800660B8 load_level_map`
- EU 6.03: `0x8006BF70`
- US 6.03: `0x8006BF60`

Alpha `load_level_map` is 1,648 bytes while JP is 1,212 bytes, demonstrating
another substantial implementation cleanup while preserving the same parser
role.  Alpha still emits development progress/validation strings including
`ERROR LOADING DRAW ORDER` and `Loading sector map`; retail keeps the same data
stages but strips most development chatter.

## Exact-C relocation proof in Pass 34

The historical-GCC build path now supports an opt-in relocation-preserving
mode.  Unlike the conservative raw `.text` wrapper, this path retains MIPS
`HI16/LO16` relocations and resolves them against `config/jp_link_symbols.csv`
at final link time.

Two game-side functions are byte-proven through this path:

- `0x8003F618..0x8003F638 evt_var_set` — 32 bytes
- `0x8003F638..0x8003F664 evt_var_add` — 44 bytes

Both reference `g_event_vars` at `0x80151548`; the final linked bytes and the
complete 829,440-byte payload remain canonical.  This proves global-symbol
recovery can feed directly into natural historical C rather than being limited
to comments or absolute-address macros.

## Level resource coordinator continuity

The prototype diagnostics also anchor the higher-level level/resource coordinator:

- early prototype: `0x8001B2B0`
- Alpha 2.1: `0x8002C9AC`
- JP 5.877: `0x80028E1C load_level_resources`

Early and Alpha print development progress strings including `Loaded map`, `Loaded event data`, and `Loaded textures`.  JP strips those progress prints but preserves the orchestration role: it calls `load_level_map`, `load_evt`, MUF reset/load, model-slot reset/POB loading, and the adjacent resource stages.  The retail name is therefore a high-confidence descriptive semantic backport; it is not claimed to be the exact original C identifier.

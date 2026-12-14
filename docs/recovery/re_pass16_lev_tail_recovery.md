# Pass 16 — LEV draw-order and trailing-section recovery

JP `load_level_map` now resolves the variable data after the fixed 0x41-byte
room array far enough that the earlier generic "neighbor list / opaque sparse
tail" description should no longer be used.

## Per-room draw-order lists

Immediately after the serialized room array, the file stores one signed-16 list
per room, terminated by `-1` (`0xFFFF`). The loader creates two runtime tables:

- `0x800A6088`: 1,024-entry `u16` start-offset table, one offset per room
- `0x800A6888`: flattened `s16` draw-order pool, hard capacity `0xDC00` / 56,320 entries

For each room the runtime pool contains the room's own ID first, followed by the
serialized list and its negative terminator. The retained retail diagnostic is
`DRAWORDER POOL OVERRUN`.

This is not just naming by string. Three independent consumers prove the role:

- `room_get_draw_order_list(0x8006595C)` returns the list pointer for a room.
- `room_draw_order_contains(0x800658FC)` tests whether another room occurs in
  that room's list (with same-room treated as true).
- `render_room_draw_order(0x80065980)` takes a room, walks the list in order,
  GTE-clips candidate room quads and drives visible-room rendering.

`trigger_refresh_runtime` also walks the current-room list when refreshing
room-visible entities/triggers, explaining why the list is useful beyond the
renderer itself.

The supplied retail LEVs support the interpretation: direct wall neighbors are
almost universally members of the corresponding draw-order list, while the
lists are much larger and therefore are not merely the four direct neighbors.

## `0xFFFE` delimiter and animation block

After all room draw-order lists, the loader requires a signed `-2` / `0xFFFE`
marker. It then reads:

```text
s16 animation_count      # must be <= 16
repeat animation_count times:
    s16 value_count      # must be <= 16
    s16 values[value_count]
```

Runtime animation records are 0x24 bytes:

```text
s16 runtime_00           # cleared by loader
s16 value_count
s16 values[16]
```

The supplied eleven LEVs parse with animation counts from 0 to 15 and no
leftover bytes under this interpretation.

## 128 x 128 sector grid and room-list pool

The final serialized section is a fixed 128 x 128 grid. Every cell is encoded:

```text
s16 room_count
s16 room_ids[room_count]
```

At runtime the loader converts non-empty cells into offsets in a shared signed
16-bit room-list pool and appends `-1` to each runtime list. The hard pool limit
is 30,720 room IDs (`OVERUN ON SECTOR POOL` in retail).

All eleven supplied retail LEVs reach exact EOF when decoded as:

1. 0x7001 header + fixed rooms
2. per-room `-1`-terminated draw-order lists
3. `-2` marker
4. animation block
5. 128 x 128 counted sector-room lists

`lev_tail_census.csv` records the validation counts. Every sector room ID in the
corpus is in range for its file.

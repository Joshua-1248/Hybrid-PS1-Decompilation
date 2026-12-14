# Trigger and player-start runtime — JP 5.877

The region `0x80034E1C..0x80035B34` is now promoted exactly as a coherent
runtime subsystem.

## Runtime trigger pool

`trigger_alloc_entry` uses a fixed pool at `0x800A0B94`. Each entry is 12
bytes, and the hard limit is `0x514` = **1,300 records**, matching the trigger
pool limit independently recovered from the EVT loader. Pool overflow reaches
the surviving debug string `Triglim`.

Each room owns a singly linked trigger list through `Room +0x4E`:

```
Room.trigger_head -> trigger[index]
                     +0x0A next -> trigger[index] -> ... -> -1
```

A runtime entry contains type, X/Z/Y, two flag fields and the next index. The
entity-matching path compares `trigger.type` with `ECD.type_id` and exact X/Z
coordinates. Runtime bits `0x0200` and `0x0400` are actively manipulated by
the apply/removal code; their final source names remain unresolved.

Promoted descriptive functions:

- `0x80034E1C trigger_alloc_entry`
- `0x80034EE8 trigger_mark_matching_entity`
- `0x80034FA0 trigger_remove_room_entities`
- `0x800350A8 trigger_apply_room`
- `0x800353F4 trigger_apply_adjacent_rooms`
- `0x800354C0 trigger_refresh_runtime`

`trigger_apply_adjacent_rooms` follows `Room.direct_neighbors[4]` at
`Room +0x30..+0x36` to a maximum depth of four/five steps and applies the
runtime trigger state to connected rooms. The larger refresh path is called
after MainMan/player setup and during level runtime reconstruction.

## Player starts

A second fixed table at `0x800A4884` holds at most **8** 12-byte player-start
records. The binary retains the following diagnostics:

- `BAD PLAYER START`
- `NO PLAYER STARTS FREE`
- `BAD AUTO PLAYER START`
- `NO PLAYER ONE START`
- `TOO MANY PLAYER START OBJECTS`

Promoted functions:

- `0x80035738 player_starts_reset`
- `0x80035744 player_starts_mark_free`
- `0x8003579C player_start_choose_free`
- `0x800359A4 player_start_choose_auto`
- `0x80035AC0 player_start_add`

`init_mainman_player_ecd` calls `player_starts_mark_free` and then
`player_start_choose_auto` before allocating ECD type 0, directly tying this
subsystem to initial player placement.

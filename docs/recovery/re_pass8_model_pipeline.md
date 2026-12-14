# JP retail model pipeline — Pass 8

Pass 8 promotes the contiguous retail model pipeline and keeps the Japanese
5.877 executable byte-identical.

## Exact matching functions

| Address | Descriptive name | Evidence |
|---|---|---|
| `0x80029D6C` | `gte_nclip_positive` | loads three SXY values into GTE, executes NCLIP, returns `MAC0 > 0` |
| `0x80029DA4` | `model_reset_slots` | resets 95 model slots and model-loader globals |
| `0x80029DF4` | `model_relocate` | relocates POD internal offsets and material UVs |
| `0x8002A000` | `load_model` | direct POD loader |
| `0x8002A0F0` | `model_get_remaining_bytes` | loader-buffer remaining-byte getter |
| `0x8002A0FC` | `load_pob_bundle_current` | thin current-buffer entry into POB loader |
| `0x8002A104` | `load_pob_bundle` | count/size/slot tables + concatenated POD blobs |
| `0x8002A1FC` | `model_set_material` | runtime face UV/material remap |
| `0x8002A304` | `model_render` | full POD/GTE renderer |

`load_pob_bundle` is an exact normalized JP/EU structural match.

## Geometry records

The renderer confirms:

```c
HybridPodVertex: 0x0c bytes
    s16 x, y, z;
    s16 nx, ny, nz;

HybridPodFace: 0x1c bytes
    u8 vertex[4];
    u8 uv[8];
    u32 color_ctrl[4];
```

The face size is independently confirmed by `model_set_material`, which walks
contiguous faces in 0x1c-byte steps while adjusting all four UV pairs.

## Material descriptor correction

The MUF descriptor remains 0x14 bytes. The runtime material-swap code reads the
fields at `+0x0A` and `+0x0C` with `lhu`, so they are represented as 16-bit
material U/V offsets. Initial POD relocation only consumes their low bytes when
adding them to byte-sized serialized UV coordinates.

## Model registry

`model_reset_slots` proves a **95-entry model-slot table**. It clears slots
0..94, resets the loaded-model counter, restores the model-buffer cursor and
sets the available model-buffer byte count to `0x7F000`.

Source-oriented, non-matching C candidates now exist for `model_relocate`,
`model_set_material`, and `model_reset_slots`.

## MUF load path

Pass 8 also promotes:

- `0x80046E7C` `muf_postprocess`
- `0x800471B8` `muf_reset`
- `0x80047238` `load_muf`

The larger stream parser is identified at `0x80055F20` as `parse_muf` but is
not yet promoted because its complete endpoint is still being bounded.
`muf_reset` explicitly clears 416 CLUT/type bytes and the first word of each of
750 0x14-byte material records. `load_muf` then performs the retail
reset/load/parse/postprocess sequence.

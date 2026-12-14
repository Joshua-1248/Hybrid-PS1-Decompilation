# Pass 16 — retail MUF parser/material recovery

The Japanese 5.877 executable is the authority for this pass.  The supplied
retail MUF tools/resources were used only as validation data.

## Newly promoted exact functions

| JP address | size | descriptive name | evidence |
|---|---:|---|---|
| `0x80047D7C` | `0x24C` / 588 | `material_compute_tpage` | constructs the PS1 tpage/ABR word from MUF pixel mode, VRAM X/Y and special material-ID ranges |
| `0x80055D30` | `0x1F0` / 496 | `parse_muf_fragment` | complete inner MUF image-fragment reader |
| `0x800490D4` | `0x84` / 132 | `gpu_upload_image_aligned` | existing exact ASM renamed after proving it aligns/copies pixels, calls `LoadImage`, then `DrawSync(0)` |

The first two were previously inside preserved-binary gaps. Their promotion adds
1,084 exact ASM bytes. `gpu_upload_image_aligned` was already explicit exact
assembly, so its semantic rename changes symbol quality but not coverage.

## File-level syntax proven by JP `parse_muf`

The stream begins with:

```text
u8  version_or_format_byte   # read and ignored by retail parser
u16 entry_count
```

Each entry starts with:

```text
u8  marker
u16 destination_slot
```

`marker & 3` selects the entry family:

- low bits `1`: 256-colour CLUT (256 x `u16`)
- low bits `2`: 16-colour CLUT (16 x `u16`)
- low bits `0`: image/material entry

For an image/material entry the outer header is:

```text
u16 width
u16 height
u16 fragment_count
```

The retail diagnostic `MULTI FRAG FOUND` is reached when `fragment_count != 1`.
All 7,422 image entries in the supplied 29-file retail corpus use exactly one
fragment.

## Image fragment syntax

`parse_muf_fragment` reads:

```text
u8  pixel_mode        # 0=4bpp, 1=8bpp, 2=16bpp
u16 clut_slot
u16 reserved_08
u16 reserved_0A
u16 reserved_0C
u16 reserved_0E
u16 width
u16 height
u16 u_offset
u16 v_offset
byte pixel_data[]
```

The four reserved fields are zero in all 7,422 observed retail image entries.
The fragment dimensions equal the outer image dimensions in all 7,422 entries.

Pixel payload consumption exactly follows the JP code:

- 4bpp: width is padded to a multiple of 4 pixels, then `padded_width * height / 2` bytes
- 8bpp: width is padded to an even pixel count, then `padded_width * height` bytes
- 16bpp: `width * height * 2` bytes
- other modes return `-2`; a null source pointer returns `-1`

## Runtime `HybridMaterial` — 0x14 bytes

The combined parser/postprocessor/POD-relocator evidence now proves:

```text
+0x00 u32 pixel_data
+0x04 u8  pixel_mode
+0x05 u8  fragment_count
+0x06 u16 clut          # serialized CLUT slot, later GetClut handle
+0x08 u16 tpage         # computed PS1 texture-page/ABR word
+0x0A u16 u_offset
+0x0C u16 v_offset
+0x0E u16 width
+0x10 u16 height
+0x12 u16 unknown       # parser does not write it; remains deliberately unnamed
```

`model_relocate`/`model_set_material` copy the resolved `tpage` and `clut` into
POD header `+0x04/+0x06` and apply U/V offsets to face UVs.

## Corpus validation

`muf_retail_census.csv` records the 29 supplied retail MUFs. Across them:

- 7,422 image entries
- 3,155 16-colour CLUT entries
- 64 256-colour CLUT entries
- 7,217 4bpp images
- 205 8bpp images
- no observed 16bpp images (the parser nonetheless explicitly supports mode 2)
- zero missing CLUT references for paletted images
- zero CLUT-depth mismatches
- maximum material slot observed: 744, fitting the retail 750-slot table
- maximum CLUT slot observed: 307, fitting the retail 416-slot table

The corpus is validation evidence only and is not redistributed.

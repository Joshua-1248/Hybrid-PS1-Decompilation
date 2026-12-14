# POD model relocation — JP retail

`model_relocate` is `0x80029DF4..0x8002A000`, immediately before
`load_model`.

The serialized POD header contains base-relative offsets at `+0x0C`, `+0x10`
and `+0x14`. Retail converts all three to live pointers in-place, then:

- relocates `frames` entries from the `+0x0C` pointer table;
- relocates `faces` entries from the `+0x10` pointer table;
- relocates `frames * 8` entries from the `+0x14` table;
- visits every face and adjusts four U/V pairs at face offsets `+0x04..+0x0B`
  using U/V offsets from the current MUF material descriptor;
- initializes runtime material fields `+0x18/+0x1C` from the serialized
  material ID at `+0x04`;
- copies material runtime values back into header halfwords `+0x06/+0x04`.

Alpha 2.1 debug text independently supplies the names `Frames`, `Vertices`,
`Faces`, and `Draw Offset` for header offsets `+0x00`, `+0x01`, `+0x02`, and
`+0x08` respectively.

Face record stride is exactly `0x1C` bytes.

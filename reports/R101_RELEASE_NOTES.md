# R101 — Shared model renderer and partial room renderer

The Japanese retail executable is hash-authenticated by generate.py and the
inventory. The entire model-renderer section [0x8002a304,0x8002b32c)
(4136 bytes / 1034 original instruction sites) is staged semantic C in
`decomp_drafts/model_renderer_8002a304.c`. Model transformation, batched
projection, frame-specific primitive list, detail cutoffs, visibility/backface
checks, eight retail packet formats, original ordering-table link and list
iteration are retained. Common packet emission uses a single helper rather
than eight separate implementations. No production dispatch is modified.

`room_renderer_entry_80030224.c` reconstructs the entry and per-room lighting,
entity enumeration and stable ascending signed squared-distance sort through
[0x80030224,0x800305c4) (928 bytes / 232 instruction sites). The actual
existing lighting helper at 0x8002ffdc runs on the tested simple lighting
paths. Room tests stop before the original entity renderer at 0x8002f748,
room geometry continuation at 0x800305c4, or epilogue at 0x80032018.
This is a partial function; it is NOT counted as a complete staged section.
Remaining room range: 6840 bytes including polygon assembly and traversal.

Validation: 512 model-entry boundary, 512 full-model, and 512 room-entry
boundary comparisons per compiler, 3072 combined. Fresh JP instruction
blocks use the hash-pinned R93 runtime services. The exact retail model
jump table is read privately by the test script. All eight primitive types
emit packets; per compiler 1872 total (381/381/185/185/185/185/185/185),
278 empty cases, 234 multi-packet cases. Room: 128 early exits, 307 entity
render boundaries, 77 geometry continuations, nine 128-entry capped lists.
Full-model comparisons cover return state (v0, preserved registers, GP/SP/FP/RA),
RAM, scratchpad, GTE registers and count, HI/LO and projection metadata.
Entry comparisons additionally check all nonzero general-purpose registers
at the continuation. Fixtures are synthetic, use ordinary nonaliasing model
buffers, and do not verify arbitrary malformed data, timing, actual retail
levels or all dynamic room-light variants. PC options explicitly set to zero.
Historical compiler matching is not established. The model renderer remains
staged, not used by the bundled R93 binaries. The native OpenGL backend is not
implemented by this change.

User-reported outstanding bug: Geometry Holes enhancement causes jagged,
diamond-shaped protrusions on models. Intentionally unchanged in R101 at the
user's direction. Do not claim it is corrected; reproduce and investigate
separately after the two original graphics functions are completed.

Reproduce with a privately extracted Japanese retail P69.EXE:

```sh
for cc in gcc clang; do
  python3 tools/test_r101_renderer_entry.py --compiler "$cc" --baserom /path/to/Japan/P69.EXE
done
python3 tools/decomp_inventory.py --baserom /path/to/Japan/P69.EXE --out reports/R101_decomp_inventory
```

Historical matched C: 229424/458788 (50.0065%). Complete staged coverage:
25 sections / 26556 bytes. Unstaged ASM: 231 sections / 202808 bytes.
Focused graphics window: 23/24 complete sections, 25968/33736 bytes.
Partial room progress (928 bytes) is reported separately. The only remaining
complete focused-window section is the 7768-byte visible room renderer.
Private retail executable, disc assets, and generated build directory are
excluded. Original R93 GCC/Clang binaries are retained unchanged.

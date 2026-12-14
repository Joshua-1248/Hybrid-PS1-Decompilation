# R113 native GPU transactions

Private development checkpoint. Default Hardware retains the proven R112 enhanced GPU surface and native CPU mirror with minor exact span/shading improvements. Optional `HYBRID_GL_NATIVE_RUN=2` defers native GPU polygon transactions across DMA lists; `=1` restricts them to DMA scope. Hardware + Window-Resolution 3D + True Color required. `HYBRID_GL_AUDIT=1` logs native triangle, transaction, byte and replay counts. No change to Geometry Holes policy. Both normal Linux executables relinked with retained unchanged AOT objects.

## Validation
- GCC and Clang each: 48 native run comparisons (816 triangles), malformed gather CPU replay, quicksave/load, explicit guest VRAM read, synchronized renderer shutdown, full-fill supersession.
- Each compiler: 28 resident scenes, 16 DMA state comparisons, 24 texture scope comparisons.
- Retail checkpoint: 24 frames per compiler, crack mode, and native run setting (0/1/2): 288 resident frames. All displayed pixels and guest RAM matched Software per frame; native VRAM matched per frame for settings 0/1, at final explicit sync for setting 2. No ordinary enhanced framebuffer downloads. Display verification itself reads back the backbuffer outside measured execution; not a production requirement.
- Native run 2: 4244 triangles (cracks off), 4272 (on), zero native and enhanced CPU triangle loops, 49 native reads per replay, 14,986,144 / 15,081,248 bytes, no recovery replays in retail. Native run 1: 74 reads per replay. Default: zero reads but CPU native mirror. See `R113_video/*_final_*.log`.
- llvmpipe average processing ms/frame (not physical GPU or full host presentation benchmark): GCC default 29.136/31.969, deferred 33.669/37.604; Clang default 27.082/29.932, deferred 33.208/37.865 (off/on). Timings variable. No speedup claim; opt-in only.

## Limitations
Native nonpolygon operations, texture dependencies and explicit CPU-visible reads still require coherence boundaries. Native polygon transactions are not complete GPU VRAM ownership. Driver portability, gameplay beyond the checkpoint and physical GPU timings remain unverified. Native C model and room integration remains pending. No new external source imported. Existing rights and historical SPU table provenance review remains open. Raw retail assets, checkpoints, generated build tree and reference archives excluded.

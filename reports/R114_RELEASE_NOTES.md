# R114 — GPU-native 2D transactions

Private development checkpoint. R113 mode 2 now includes native and enhanced rectangle, sprite and line drawing in a common GPU dispatch. Conservative full-page/CLUT source checks preserve feedback semantics; self-texturing and unsupported commands drain to the original CPU path. Integer line rounding, texture flips, clipping, foreground color, mask and blend rules use the existing project equations. The native replay descriptor list records triangles and 2D primitives in order; native staging is validated before committing. No change to Geometry Holes policy.

## Activation
- Normal Hardware retains R113 default enhanced GPU rendering with CPU native mirror. No settings changes required.
- `HYBRID_GL_NATIVE_RUN=2 ./hybrid_pc_gcc` enables deferred native polygons and new 2D path (Hardware, Window-Resolution 3D, True Color).
- `HYBRID_GL_NATIVE_RUN=2 HYBRID_GL_NATIVE_2D=0 ./hybrid_pc_gcc` restores the R113 experimental polygon-only path for comparison.
- `HYBRID_GL_AUDIT=1` includes native GPU triangle, blit, sync, byte and replay counts.

## Validation
- Each compiler: 48 mixed 2D comparisons, 720 GPU 2D commands plus three texture-write-then-sample comparisons (4/8/15-bit); all blend/mask combinations, wrapped texture pages and CLUTs, flip combinations, line signs/zero length/clipping, block and linked DMA, source-overlap fallback. Native VRAM, native True Color display and enhanced pixels matched Software. Malformed native gather replay and mixed quicksave restoration passed.
- Each compiler: 48 R113 native run, 28 resident, 24 texture scope and 16 DMA state comparisons passed.
- Retail JP checkpoint: 24 frames per compiler, geometry crack mode and configuration (normal, old native mode 2, new native mode 2), 288 GPU-resident frames. Display pixels and guest RAM matched Software every frame; native VRAM matched at final explicit synchronization. No routine enhanced readbacks. Test display verification itself reads back the backbuffer, outside measured execution.
- R114 new native mode 2: 4244 triangles (cracks off), 4272 (on); 192 GPU 2D commands; zero native/enhanced CPU triangle loops, zero CPU-generated enhanced pixel blocks, 2 native readbacks / 1,884,160 bytes including final explicit verification sync; no recovery replay. Old mode 2: 49 native readbacks, 14,986,144 (off) / 15,081,248 (on) bytes and 47,986 CPU-generated enhanced pixel blocks. Default still CPU native mirror.
- llvmpipe average processing ms/frame (off/on): GCC normal 26.993/29.059, old native 38.563/43.112, new native 41.000/45.025; Clang normal 29.893/32.185, old native 34.226/38.939, new native 36.687/37.696. Measurements include shader startup and are variable; not physical GPU benchmarks. No physical GPU speedup claim. Keep optional.

## Limitations
Native CPU uploads, VRAM copies, fills, polyline packets, self-texturing, and explicit CPU visibility still require synchronization or fallback; full GPU-authoritative native VRAM not finished. Native transaction cap remains 4096 descriptors. This does not establish correctness for arbitrary GL driver faults after a combined native/enhanced dispatch; malformed native gather recovery tested, not every device-loss/partial-dispatch case. Further retail levels, real GPU performance, and driver portability require validation. Both binaries freshly relinked with unchanged retained AOT objects. No external code imported. Prior public distribution rights and historical SPU table review remain open. Original assets, private checkpoint, third-party archives and build tree excluded.

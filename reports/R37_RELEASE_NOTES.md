# R37 — Window-Resolution 3D / True Color compute foundation; 16-triangle DMA transactions

## Implementation

- F12 > Video > Renderer remains Software by default. Hardware (OpenGL) uses the same existing SDL context and driver detection; compute requires desktop OpenGL 4.3+. New high-resolution program lazily initializes only for eligible high-resolution polygons. Existing 15-bit native CPU VRAM remains authoritative; the high-resolution shader reads native textures and CLUTs without modifying guest VRAM. The native draw still executes in its original order, with the existing high-surface suppression. No guest timing, guest code, save format or original PS1 reference changes.
- Compute coverage follows the CPU high-resolution pixel-center/top-left rule, using bounded integer edge arithmetic on the doubled sample grid. Flat/Gouraud and affine UVs, 4/8-bit palettes, direct 15-bit textures, texture windows, zero-texel transparency, modulation, dithering, mask setting, and optional 24-bit True Color shadow are handled. Exact CPU reciprocal is transferred as bits; FP32 interpolation is used only where the value is conservatively more than 1/256 away from either integer tie. Near ties use the original FP64 expression with precise arithmetic. The normal CPU high-resolution shader is untouched.
- Destination-dependent blending and mask checking, subpixel/perspective/seam repair, small or oversized/unsafe bounding rectangles and non-polygon operations remain CPU. Eligibility is 32,768 to 2,097,152 bounding pixels, within the existing 1–8x raster scale and safe signed edge bounds. Native True Color without Window-Resolution 3D remains CPU. This is partial enhanced GPU support, not a complete hardware renderer.
- Packed readback: three 17-bit native pixel values (16 bits + no-write sentinel) in two uints; two native/True Color samples in three uints, with a coverage flag in each RGB word. Odd tails are padded and never written into the destination. CPU commits only after validating the complete payload. First use of each flags/texture-mode/mask-setting/scale combination executes the original CPU draw, then compares the entire bounding rectangle, including untouched pixels, before subsequent GPU commits. Invalid packed data or first-use mismatch disables enhanced compute; native compute can remain available. GL errors disable compute. All buffers are context-owned, and all writes are completed before the next draw. No asynchronous GPU surface or deferred high-resolution readback yet.
- Native DMA transaction capacity increases 8 -> 16 triangles, with the same 1,048,576-pixel cap and exact CPU replay on failure. Merged-region shader plan array increases to 80 ints; compile-time consistency check. Existing synchronization/visibility boundaries unchanged.
- `HYBRID_GL_ENHANCED=0` disables only the new enhanced shader (native compute remains available). `HYBRID_GL_AUDIT=1` prints committed native/enhanced counts, first-use checks, errors and transfer volumes when a compute context is stopped. Both are optional process environment overrides, not new game settings. The production renderer still rejects known software GL drivers, including llvmpipe. Test fixtures deliberately exercise GLSL through llvmpipe.

## Native synthetic FPS audit — R36 rerun vs R37

Same R36 test workload: three measured 60-frame runs, 8 warmup frames/run, 12 quads per 320x240 synthetic DMA frame; no guest execution, presentation, pacing or audio. Sequential runs on Mesa llvmpipe with `LP_NUM_THREADS=2` and Xvfb. Fresh rerun of R36 test binaries, not historical FPS. Median FPS (ms/frame):

| Mode | R36 | R37 |
|---|---:|---:|
| GCC Software | 468.642 (2.134) | 488.027 (2.049) |
| Clang Software | 405.017 (2.469) | 427.481 (2.339) |
| GCC OpenGL/llvmpipe | 289.306 (3.457) | 287.903 (3.473) |
| Clang OpenGL/llvmpipe | 239.290 (4.179) | 299.673 (3.337) |

Every benchmark hash `007552b6a995290f`. No software speedup claimed; noticeable run-to-run machine variation, especially Clang. GCC GL essentially unchanged; Clang GL improved in this run. Transfer counters independent of timing: 4,896 submitted native triangles per benchmark, 633 -> 430 readback calls (-32.07%), 31,494,744 -> 30,853,264 readback bytes (-2.04%), 201,588,736 uploaded bytes unchanged. 405 committed multi-triangle batches plus one first-use gathered replay; 4,868 subsequent commits and 12 single-triangle checks. The injected error occurs after 16 triangle dispatches and gather (17 dispatches); exact CPU replay succeeds. Deliberate first-gather corruption falls back correctly. See r37_*_dma_r36.txt and r37_*_dma_r37.txt.

## Enhanced synthetic FPS audit — 960x720

Three 20-frame measured runs, three warmups per run, mixed sequence of 12 GP0 triangles plus clear and full 960x720 frame extraction; some semitransparent/mask cases deliberately use CPU. Includes CPU native rasterization; excludes guest execution, presentation and audio. `HYBRID_RASTER_THREADS=2 LP_NUM_THREADS=2 LIBGL_ALWAYS_SOFTWARE=1` on Xvfb. R36's enhanced path was CPU-only; R37 Software is the unchanged CPU raster algorithm. Final R37 medians:

| Mode | GCC FPS (ms/frame) | Clang FPS (ms/frame) |
|---|---:|---:|
| Software Window-Resolution 3D | 77.580 (12.890) | 101.948 (9.809) |
| OpenGL Window-Resolution 3D | 57.214 (17.478) | 61.630 (16.226) |
| Software Window-Resolution 3D + True Color | 91.710 (10.904) | 84.663 (11.812) |
| OpenGL Window-Resolution 3D + True Color | 54.396 (18.384) | 53.879 (18.560) |

All final display hashes `8433b2cfd37339bc` (native-color) or `47cf080f5a299c41` (True Color), native VRAM hash `2519bd3279950fe3`. 1,092 subsequent enhanced commits and 12 first-use checks across both color workloads; zero unexpected failures. Compared with the initial unpacked R37 shader trial's identical benchmark: 912,840,192 -> 659,273,472 high readback bytes (-27.78%). The packed path is still synchronous; llvmpipe is a CPU implementation and the enhanced shader is slower than CPU in these measurements. Mixed precision and grouping reduce transfer/FP64 work but actual hardware performance is not established; intermediate trials retained for transparency. Timing varies, do not infer a software regression from a single noisy result.

## Startup FPS (not gameplay)

Authenticated JP P69.EXE SHA-256 `968f3ed561728c4212b44a3593fcf4d5331f9858a6a482e78ba8581bb5b32401`, 120 frames, SDL dummy audio, Xvfb. Software: GCC 58.08 FPS (17.22 ms), Clang 57.25 FPS (17.47 ms). Hardware requested but llvmpipe rejected: GCC 58.14 FPS (17.20 ms), Clang 57.99 FPS (17.24 ms). Each exits 0 with 120 guest VBlanks and 88,187 audio samples. Full disc assets including FONT.MUF are absent. No real gameplay or physical-GPU FPS measured.

## Verification

Both compilers: 112 enhanced GP0 sequence display/native VRAM hash comparisons with varied viewport scales, 100 complete first-use rectangle comparisons and 124 subsequent commits; 5 additional 1920x1440 frame comparisons (including True Color and tagged subpixel/perspective/seam fallback with zero enhanced dispatches for tagged cases). Mixed full display and native VRAM byte comparison, corrupted first enhanced result, malformed verified enhanced payload fallback, compute override, active enhanced True Color quicksave/restore and next-frame replay, enhanced-to-native compute transition, exact half-step interpolation ties/clipped/reversed gradients all pass. All final enhanced benchmark hashes match across both compilers. R36 native tests rerun: 1,000 plans, 16 boundary cases, 6 exact VRAM comparisons, active GL save replay, deliberate error/corruption. R33/R34 140 sequences and 10 cache cases; R35 560 quad comparisons pass. 22 additional non-retail regression invocations per compiler pass, including original CPU raster/GTE tests, 2,560 differential C/AOT cases, controller/audio/menu, 16 enhanced configurations and 80 damage-indicator cases. GCC retail quicksave test again stops at display-size assertion after missing FONT.MUF; R36 reproduced this on R35. Clang retail-specific quicksave was not rerun (disc missing). Complete retail gameplay, physical GPU, and full disc-dependent suites not verified.

Both Linux port executables incrementally rebuilt from the verified R36 build tree with changed host modules and dependencies recompiled, relinked and SHA-256 checked. Existing reference, generated AOT/micro source, generator and original CPU algorithms retained; minimal host bridge in src/gpu.c, new logic under new/. No new third-party code or library distribution. No retail EXE/disc/music, build objects, generated AOT source or saves in ZIP. All previous attributions and rights caveats preserved.

To reproduce after local generation from owner-supplied executable:

```
make BUILD=build/gcc CC=gcc build/gcc/test_r36_dma build/gcc/test_r37_high
LIBGL_ALWAYS_SOFTWARE=1 LP_NUM_THREADS=2 xvfb-run -a build/gcc/test_r36_dma
LIBGL_ALWAYS_SOFTWARE=1 LP_NUM_THREADS=2 HYBRID_RASTER_THREADS=2 xvfb-run -a build/gcc/test_r37_high
```

Repeat with Clang. On physical GPU, don't force software GL. To audit actual game startup/gameplay on a GPU, select Hardware in F12 and launch `HYBRID_GL_AUDIT=1 ./bin/hybrid_pc_gcc`; the title shows current FPS and exit prints presentation FPS plus compute counters. Keep existing `bin/game`, `bin/music`, config and saves. If enhanced compute is slower on your machine, use `HYBRID_GL_ENHANCED=0` to keep native OpenGL while routing enhanced geometry to CPU.

Next: persistent enhanced GPU surfaces and ordered batching with exact CPU visibility/fallback, hardware blended/masked and corrected geometry, then native-only True Color; real GPU and complete disc validation.

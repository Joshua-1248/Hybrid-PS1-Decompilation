# Hybrid PC R45 — bounded exact subpixel OpenGL geometry

## Implementation and limitations
Opt-in `HYBRID_GL_HIGH_WARP=1` enables eligible fully tagged corrected geometry with PSX geometry warping (experimental) Off and Window-Resolution 3D on. The largest common power-of-two divisor of exact CPU 1/256-pixel vertices represents pixel centers without quantizing geometry. The CPU reciprocal is multiplied by the square of the divisor; signed 32-bit edge products and subtraction are checked before dispatch. Fine grids exceeding safe arithmetic bounds and partial seam correction retain CPU rasterization. Warped draws have independent first-use/compact parity classes and are excluded from replay. Ordinary shader retains constant integer grid with option off. Both paths use incremental scanline edge calculations. CPU surfaces remain authoritative; persistent enhanced framebuffer, batching and asynchronous enhanced readback are NOT implemented. Software remains default. Existing licensing, reference and generator preserved; no new dependencies or commercial game assets included. Keep local game/music/configuration and saves.

## FPS audit
Mesa llvmpipe (CPU-based OpenGL), Xvfb, LP_NUM_THREADS=2 and HYBRID_RASTER_THREADS=2. Synthetic 960x720 tagged geometry, 12 frames/run, median of three, display and native VRAM hashes compared every frame. Mode 0 Software; mode 1 OpenGL with corrected draws CPU (R44-equivalent route); mode 2 new subpixel OpenGL. These are all R45 runs, not a separately benchmarked R44 executable. The new GPU path is slower on llvmpipe and remains opt-in. Physical GPU and campaign FPS unverified.

| Renderer/configuration | GCC FPS (ms) | Clang FPS (ms) |
|---|---:|---:|
| Software — native color + affine | 67.454 (14.825) | 72.168 (13.857) |
| OpenGL / CPU warp — native color + affine | 70.987 (14.087) | 74.771 (13.374) |
| OpenGL subpixel — native color + affine | 43.467 (23.006) | 49.299 (20.284) |
| Software — native color + perspective | 61.865 (16.164) | 59.517 (16.802) |
| OpenGL / CPU warp — native color + perspective | 60.176 (16.618) | 55.366 (18.062) |
| OpenGL subpixel — native color + perspective | 37.449 (26.703) | 39.575 (25.268) |
| Software — True Color + affine | 65.086 (15.364) | 62.152 (16.089) |
| OpenGL / CPU warp — True Color + affine | 53.416 (18.721) | 62.905 (15.897) |
| OpenGL subpixel — True Color + affine | 37.458 (26.697) | 39.712 (25.181) |
| Software — True Color + perspective | 53.410 (18.723) | 49.468 (20.215) |
| OpenGL / CPU warp — True Color + perspective | 44.668 (22.387) | 48.910 (20.446) |
| OpenGL subpixel — True Color + perspective | 29.974 (33.362) | 31.711 (31.534) |

### Existing R44 moving-geometry workload, warp path off
Same 24-frame synthetic workload and per-frame hash verification, median of three.

| Renderer | GCC FPS (ms) | Clang FPS (ms) |
|---|---:|---:|
| Software | 77.954 (12.828) | 82.763 (12.083) |
| Software + True Color | 75.406 (13.262) | 65.296 (15.315) |
| OpenGL | 51.476 (19.427) | 54.351 (18.399) |
| OpenGL + True Color | 46.762 (21.385) | 45.395 (22.029) |
| OpenGL scheduled | 51.852 (19.286) | 54.399 (18.383) |
| OpenGL scheduled + True Color | 53.284 (18.767) | 52.724 (18.967) |

### Isolated CPU planner (12800 plans/run, median of five, exact R44 output comparison)
- gcc: R44 0.102882 s R45 0.044754 s, 12800 plans per run, median of five, checksum=3275063100, speed ratio 2.299
- clang: R44 0.080814 s R45 0.041209 s, 12800 plans per run, median of five, checksum=3275063100, speed ratio 1.961

This measures planning time, not game FPS. Native and retail startup timings in `r45_*_native.txt` and `r45_*_startup_*.txt`.

## Verification
Both compilers: 3,832,320 exact randomized subpixel coverage samples, 120 tagged GP0 sequences, 112 direct GPU commits and 240 first-use checks, zero unexpected failures; benchmark 832 direct commits and 24 checks. 1920x1440 parity, full fine-grid overflow CPU fallback, malformed output CPU fallback; 19,394 normal span layouts (45,583,046 pixel checks), 112 enhanced sequences, 240 perspective sequences, 504 blend/mask sequences, native DMA boundary/replay and gather corruption, 1,000 scheduling layouts and 288 moving GPU frame comparisons, 560 native quad comparisons, retail quicksave restore and replay, both 120-frame startup requests. Hardware requested fell back to Software on llvmpipe. The initial harness 1920x1440 snapshot used a 960x720 array and crashed; fixed test-only allocation and reran final tests successfully. Initial log retained. Changed host objects freshly compiled and linked using unchanged generated objects. No full clean rebuild or complete regression suite. Separate CD-audio tracks, physical GPU and campaign gameplay unverified. Japanese disc assets used locally only; not bundled.

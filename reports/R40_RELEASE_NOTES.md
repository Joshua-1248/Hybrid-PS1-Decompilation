# R40 — enhanced OpenGL blend and destination-mask support

## Implementation

- Bounded affine enhanced triangles now support all four original semi-transparency modes with texture STP gating, native 15-bit and True Color blending, destination mask checks and mask setting. The original enhanced CPU rasterizer and guest native VRAM remain authoritative. Destination snapshots are immutable per draw and only used when required. Opaque draws do not upload destination pixels. The mask-only input contains one bit per padded pixel lane; its storage and addressing are independent of full blend snapshots. Reusable GL destination storage; compact spans omit redundant edge tests and constant attributes avoid interpolation. The verified layout gate is independently keyed by color mode and opaque/mask-only/blended layout; shader mode gate includes blend mode, mask bits, texture mode and scale. First use compares the CPU result; invalid output retains CPU result. Unsupported perspective, warped/subpixel, seam-repaired, small, and unsafe primitives stay on CPU. No persistent enhanced surface, enhanced batching or asynchronous readback yet.
- Software remains default. Hardware on supported desktop GL 4.3+ uses the new enhanced blend path; `HYBRID_GL_ENHANCED_BLEND=0` restores the previous CPU fallback for those draws while keeping opaque enhanced and native compute. `HYBRID_GL_AUDIT=1` adds dependent draw/check/upload counters. Actual hardware performance is not verified.

## Verification

Both GCC and Clang: 504 destination-dependent sequences (two color modes, four blend modes, texture types/raw/modulated, Gouraud/flat, mask bits; both dither states exercised), three draws each, display and native VRAM hashes equal to CPU; 1,112 dependent hot commits and 400 oracle checks per compiler; four compact layout gates; deliberate corrupt result recovered, blend override preserves opaque compute. Exact mask-only payload 20,592 bytes versus 439,296 native color and 988,416 True Color full blend snapshots (95.31% and 97.92% smaller). Existing 112 enhanced sequences, 1920x1440 cases, exact rounding, enhanced quicksave/restore, native transition, corrupted results, native 140 sequences, ten VRAM cache cases, 560 quad comparisons, 16 DMA boundary cases, six extended DMA comparisons, 1,000 merged readback plans, 19,394 span layouts, R39's 96 movement comparisons plus aim/crosshair tests, and 448 menu layouts passed. See raw logs. Full regression suite not rerun. Four 120-frame startup tests use authenticated JP executable but lack full retail disc assets (FONT.MUF); no full gameplay FPS or physical GPU results.

## FPS audit (median three synthetic runs, llvmpipe with two worker threads)

Identical 960x720 workload, R39 freshly remeasured. Entries are FPS (ms/frame). Default Software remains unchanged; run-to-run variation is not proof of software speedup.

| Mode | R39 GCC | R40 GCC | R39 Clang | R40 Clang |
|---|---:|---:|---:|---:|
| Software | 119.165 (8.392) | 136.773 (7.311) | 113.730 (8.793) | 129.156 (7.743) |
| Software True Color | 115.626 (8.649) | 112.823 (8.863) | 97.424 (10.264) | 103.647 (9.648) |
| OpenGL | 86.760 (11.526) | 66.262 (15.092) | 90.173 (11.090) | 66.654 (15.003) |
| OpenGL True Color | 78.313 (12.769) | 60.772 (16.455) | 75.812 (13.190) | 58.791 (17.009) |
| OpenGL blend override off | n/a | 86.955 (11.500) | n/a | 83.403 (11.990) |
| OpenGL True Color blend override off | n/a | 71.726 (13.942) | n/a | 72.680 (13.759) |

Native DMA R40 Software GCC 581.406 (1.720 ms), Clang 483.557 (2.068 ms); native GL GCC 477.656 (2.094 ms), Clang 464.413 (2.153 ms). Native draw algorithm unchanged. Startup Software GCC 58.24 FPS and Clang 58.06; Hardware request rejected software GL and fell back to Software GCC 57.81 and Clang 57.80 FPS. Startup measurements do not represent actual gameplay.

Enhanced workload: R39 1,090 hot GL commits, 12 first-use mode checks, 290,760,600 readback bytes. R40 1,630 hot GL commits including 540 destination-dependent commits, 20 mode checks, six compact checks, 436,815,832 readback bytes, 75,135,704 destination upload bytes (additional to ordinary native texture uploads); zero unexpected failures. Disabling the new blend path restores the R39 workload's 1,090 commits and readback bytes. More GPU coverage does NOT establish a speedup: measured llvmpipe FPS is lower with enhanced blending enabled, and the new destination upload and synchronous readback are major optimization targets. Use blend override for comparison. Real hardware may perform differently.

## Distribution

Changed GL and dependent host units compiled and relinked with both compilers using matching R39 generated objects; not a full clean regeneration. All original source, reference and generator files and R39 preferences unchanged. Previous notices retained and new attribution addendum. No new third-party code, commercial executable/disc assets, generated AOT source, or build objects included. See checksums and integrity report.

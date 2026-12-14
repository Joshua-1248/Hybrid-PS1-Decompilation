# R38 — Compact enhanced-resolution OpenGL scanline readback

## Implementation

- Based on the exact R37 archive; Software remains the default. No change to the original CPU renderer, guest instruction execution, game timing, save format, native DMA batching or licensing.
- Compute a clipped row's exact inclusive triangle coverage by solving its three integer top-left edge inequalities on the doubled pixel-center grid. Store first covered pixel, span length and packed output word offset per row. Use this layout only after the existing mode-specific R37 full rectangle check, and only when saved readback exceeds plan upload overhead by a meaningful margin. Otherwise use R37's full rectangle output. Both 17-bit native packed groups and native + True Color packed groups supported. Transparent samples still carry no-write sentinels; odd tails remain bounded at commit. Small or unsupported draws still use the CPU renderer.
- A separate first-use CPU comparison of the entire rectangle, including omitted pixels, gates the compact path once per color mode per GL context. Malformed data or parity mismatch leaves CPU authoritative and disables enhanced compute. Context shutdown releases the added GL buffer and resets trust. Native compute remains available after enhanced-only parity failure. No asynchronous readback or persistent enhanced GPU framebuffer is implemented in this revision.
- `HYBRID_GL_COMPACT=0` restores the full-rectangle enhanced transfer path, without disabling native or enhanced GL compute. `HYBRID_GL_AUDIT=1` includes compact committed triangle count, separate compact oracle check count and bytes saved on compact commits. These saved-byte counters exclude the two first-use compact oracle draws, whereas total readback includes all attempted draws.
- Original code under `src/`, `reference/` and `tools/`, and THIRD_PARTY_NOTICES.md are unchanged. New code is original host math and GLSL, no additional third-party dependency. Existing notices are retained. The authenticated user-supplied JP P69.EXE was used for generation and smoke tests only, not included in the ZIP. Fresh native GCC and Clang executables generated, compiled and linked from this source tree.

## FPS: identical 960x720 synthetic workloads

R37 baseline test rebuilt from original sources (GCC/Clang) and R38 run sequentially with Xvfb, `LIBGL_ALWAYS_SOFTWARE=1 LP_NUM_THREADS=2 HYBRID_RASTER_THREADS=2`. Three measured 20-frame runs per mode, three warmup frames per run. Includes native CPU raster, high raster and full-frame extraction; excludes guest execution, display presentation and audio. Median FPS (ms/frame):

| Mode | R37 | R38 |
|---|---:|---:|
| GCC Software | 116.475 (8.586) | 133.626 (7.484) |
| GCC Software True Color | 106.009 (9.433) | 100.597 (9.941) |
| GCC OpenGL llvmpipe | 80.402 (12.437) | 83.911 (11.917) |
| GCC OpenGL llvmpipe True Color | 68.435 (14.612) | 71.350 (14.015) |
| Clang Software | 128.210 (7.800) | 132.603 (7.541) |
| Clang Software True Color | 100.860 (9.915) | 89.861 (11.128) |
| Clang OpenGL llvmpipe | 81.556 (12.261) | 85.336 (11.718) |
| Clang OpenGL llvmpipe True Color | 69.927 (14.301) | 68.380 (14.624) |

Normal hash 8433b2cfd37339bc; True Color hash 47cf080f5a299c41; native hash 2519bd3279950fe3 across benchmark modes. R38 normal OpenGL improved approximately 4.4% GCC and 4.6% Clang, True Color +4.3% GCC and -2.2% Clang. Timing varies; no Software performance change claimed. Compact-off control: GCC GL normal 78.089 FPS, TC 70.605 FPS; Clang GL normal 72.192 FPS, TC 67.722 FPS. Same hashes. Native DMA synthetic R38: GCC CPU 533.579 FPS (1.874 ms), GL 413.394 FPS (2.419 ms); Clang CPU 510.805 FPS (1.958 ms), GL 457.249 FPS (2.187 ms). All native DMA frame hashes 007552b6a995290f and 430 readbacks, 30,853,264 readback bytes as in R37. These measurements are not representative of physical GPU or gameplay.

Enhanced readback total: 659,273,472 bytes (628.73 MiB) R37 vs 290,760,600 bytes (277.29 MiB) R38 per identical benchmark, -55.90%. 1,090 compact committed draws, 2 compact CPU-oracle draws plus 12 original first-use checks, zero unexpected failures. Compact-off control restores 659,273,472 bytes. Plan upload overhead is additional; no claim that overall GPU transfer cost decreased by the same proportion.

## Startup smoke FPS

120 presented frames, original executable only (disc assets missing), SDL dummy audio, Xvfb. GCC Software 58.18 FPS, Hardware requested / Software fallback 57.96 FPS. Clang Software 58.04 FPS, Hardware requested / Software fallback 58.21 FPS. All exit 0. Real hardware path not tested; production correctly rejects llvmpipe. No gameplay FPS is available.

## Verification

- Both fresh GCC/Clang builds; executable SHA-256 manifest refreshed.
- Both compilers: 19,394 randomized span plans / 45,583,046 exact coverage checks, 112 enhanced GP0 sequence comparisons, full mixed frame/native VRAM equality, deliberate first-use corruption, malformed readback, deliberate first compact corruption, five 1920x1440 frame hashes including CPU fallback modes, exact rounding ties, enhanced-to-native transition and active enhanced quicksave/load replay. Compact disabled control also passes.
- Both compilers: 1,000 native merged-region plans, 16 DMA boundary cases, 6 extended exact DMA comparisons, active native quicksave/load and injected DMA/gather failure recovery, 140 native GL sequences, 560 quad comparisons, persistent cache regressions, 14 software raster groups, 426 menu layouts, renderer policy and SDL pixel-readback tests.
- See individual r38_* logs. The full disc-dependent retail test suite and physical GPU execution were not performed. Missing FONT.MUF prevents retail startup beyond the initial boot loop. No commercial assets or generated build caches distributed.

Next: ordered enhanced batching and persistent enhanced GPU surfaces while preserving native texture feedback, draw ordering and CPU-visible save/restore; then expand to destination-dependent blend, perspective correction and geometry crack repair.

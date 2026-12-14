# Hybrid PC R42 — guarded perspective-correct enhanced OpenGL

## What changed
- Eligible fully depth-tagged textured triangles on the integer enhanced grid can now use OpenGL perspective-correct UVs when Window-Resolution 3D is on and Affine texture mapping (experimental) is off. Native VRAM and guest execution remain CPU-authoritative; subpixel/warped and seam-corrected geometry remains on CPU.
- Use the actual CPU reciprocal-depth values, not inferred depth. Validate positive bounded depth and integer edge arithmetic. Separate affine and perspective shader programs keep perspective division out of the affine hot path. The perspective program compiles lazily and its failure does not remove the affine program.
- Guarded FP32 UV interpolation (1/64 distance from rounding boundary), with precise FP64 recomputation near ties. At even a near-FP64 tie (1e-9), an explicit packed result sentinel causes the whole triangle to be rendered by the CPU, with no partial surface write. First-use keys and compact-layout verification distinguish perspective from affine. Runtime checks are representative, not exhaustive hardware conformance proof.
- `HYBRID_GL_HIGH_PERSPECTIVE=0` disables only this path. `HYBRID_GL_AUDIT=1` includes perspective commits, oracle checks and rounding-ambiguity fallbacks. Software stays the default. No whole enhanced framebuffer persistence, batching or async readback is claimed.

## Verification
- Changed host objects compiled and both Linux executables relinked using unchanged R41 generated and other object files. Binary checksums in `r42_binary_sha256.txt`.
- Each compiler: 240 tagged DMA GP0 sequences, 720 perspective draws (354 commits, 366 first-use/compact oracle comparisons, 0 unexpected failures); both color modes, 4/8/15-bit texture formats, raw/modulated shading, masks, blend modes, varied depth, clipped and reversed winding. Exact whole-display and native-VRAM hash comparisons to Software. Separate byte comparisons for malformed readback, UV tie fallback, partial tags, extreme accepted depth, perspective-specific quicksave and next draw replay. 1920x1440 enhanced regression also passed.
- Each compiler: existing 112 enhanced sequences, 504 blend/mask sequences, 72 cache comparisons, 16 DMA boundary cases, six additional exact DMA cases, deliberate DMA failure replay, 14 CPU raster groups, 448 menu layouts and R39 gameplay-option tests passed. Test suite is focused, not exhaustive.
- Initial R39 test invocation lacked its required executable argument and aborted before testing; retained initial log, corrected invocation passed both compilers. Test-source indentation cleanup after audit was recompiled on both compilers without changing logic.
- Recovered owner-supplied `Hybrid (Japan).7z` locally: JP 5.877 P69.EXE SHA-256 `968f3ed561728c4212b44a3593fcf4d5331f9858a6a482e78ba8581bb5b32401`. Original FONT.MUF and game data now available for retail tests. Separate CD-audio tracks absent (disc synthesis includes data files, not CD-DA). Retail quicksave test previously blocked by missing assets now PASS both compilers: restored RAM, VRAM, display and audio replay, stopped-state restore and corrupt-state rejection. The 600-frame Software frontend test reached the Japanese intro and presented 59.51 FPS both compilers. This is retail intro, not measured gameplay. No original assets included in ZIP.

## FPS audit
Mesa llvmpipe (CPU software OpenGL), Xvfb, 2 raster threads and 2 llvmpipe threads. Sequential tests, median of three runs, synthetic native DMA (60 frames/run) and enhanced 960x720 (20 frames/run). Software is CPU rasterizer; GL harness deliberately invokes OpenGL even though normal game Hardware selection rejects llvmpipe. No physical GPU speedup or actual campaign gameplay FPS claimed.

| Configuration | GCC R41 FPS | GCC R42 FPS (ms) | Clang R41 FPS | Clang R42 FPS (ms) |
|---|---:|---:|---:|---:|
| Software enhanced | 133.224 | 140.186 (7.133) | 133.752 | 134.794 (7.419) |
| Software enhanced True Color | 110.023 | 105.097 (9.515) | 99.624 | 104.237 (9.594) |
| GL enhanced | 73.449 | 70.360 (14.213) | 71.701 | 73.412 (13.622) |
| GL enhanced True Color | 60.588 | 60.669 (16.483) | 61.084 | 62.690 (15.952) |
| Software native DMA | -- | 543.232 (1.841) | -- | 489.103 (2.045) |
| GL native DMA | -- | 449.626 (2.224) | -- | 457.539 (2.186) |

New perspective workload: six tagged triangles/frame, 960x720, 20 frames per run, median of three. Not comparable to affine or native workload. GCC Software 81.781 FPS (12.228 ms), GL 50.848 (19.666 ms); GCC True Color Software 68.250 (14.652 ms), GL 43.209 (23.143 ms). Clang Software 84.783 (11.795 ms), GL 51.074 (19.579 ms); True Color Software 65.936 (15.166 ms), GL 44.905 (22.269 ms). 814 GPU commits and 14 oracle checks per compiler, no unexpected failures in perspective benchmark. GL remains slower than Software on llvmpipe. The initial FP64-only prototype log is included for context; timing fluctuation prevents a confident speedup claim for guarded mixed precision. Existing affine workload shows mixed small changes, not a proven speedup.

Retail 120-frame startup Software GCC 57.99 FPS and Clang 58.23 FPS; Hardware request with automatic Software fallback GCC 58.00 and Clang 58.24 FPS. Retail 600-frame intro test Software both 59.51 FPS. Actual GPU and retail gameplay are unverified; the whole-frame GPU ownership / per-triangle readback bottleneck remains outstanding.

## Distribution / integrity
All original R41 source files under src/, reference/, tools/ remain unchanged; R42 adds host logic under new/ and tests. Prior licenses and notices retained, new addendum documents original shader. No third-party code, game data, commercial original executable, screenshot, BIOS, music, generated AOT source or save states redistributed. Both compilers' executables included. Build inputs remain the owner's locally supplied JP 5.877 executable and disc files. Full details in logs; archive whitelist derived from R41 plus explicit R42 report and test files.

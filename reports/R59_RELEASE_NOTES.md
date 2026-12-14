# Hybrid PC — R59

Baseline: exact R58 release. Both Linux GCC and Clang game binaries rebuilt incrementally from source; the generated retail-derived objects remain unchanged. No commercial assets or raw game executable included. Existing licenses and notices retained.

## Quickload
Host keyboard event edges and sampled joystick/mouse edges are independent of modern gameplay scope and the input release gate. F5/F9 are default; custom modern slots 19/20 are retained in both control types. Short taps are latched, save is deferred until a safe boundary (bounded retry), load cancels an outstanding save, and restored display is presented before guest resumes. The original save-state layout is retained. Added clearer open/validation diagnostics. Actual SDL/X11 input tests cover both control types, F12 release gate and repeated loads; an R58 save loaded in R59. Final binary retail save/restore tests and GCC→Clang restore pass. The tested Japanese disc has no separate CD-DA WAVs.

## Automap and damage modifier
Modern automap toggle is edge-triggered; separate rebindable zoom actions, keyboard defaults M, equals and minus. The map's native 16-bit visible flag and bounded scale shift are reused. Native long-hold/short-tap handler is suppressed in the modern gameplay scope only, Classic unchanged. New persistent, default-off modifier "No damage pushback when invincible" guards only the two horizontal damage impulse accumulators (80156ee0/80156ee4) while native invincibility flag is set. Eight actual AOT displacement combinations tested on each compiler. Configuration and 480 menu layouts tested. Live retail campaign map appearance and damage response still need validation.

## Player voice investigation
Native request at 80069e04 dispatches into 8001dd84; the original routine selects XA file 1/channel and native playback duration. Separate SFX/CHAR0..3.VH/VB banks exist; each header-declared total size matches VH+VB file sizes. This does not prove SPU sound playback accuracy. The extracted retail voice XA files have 2048-byte sectors, only 16 of 18 sound groups. Header-copy consistency scan (a format heuristic, not proof of audio authenticity):

| File | Sectors | Consistent group headers | Other sectors |
|---|---:|---:|---:|
| AKIKO | 688 | 171 | 517 |
| ALIEN | 496 | 171 | 325 |
| BRAD | 448 | 179 | 269 |
| GEORGE | 656 | 151 | 505 |
| MISC | 560 | 191 | 369 |

Missing 256 bytes per valid sector cannot be recovered from these files. Continue to pad unavailable groups with silence, never fabricate original audio. The synthetic provider now recognizes 2304 and 2324 payloads for the known named voice banks, retains all 18 groups, and preserves sector indexing; inferred file/channel and coding remain the same known 16-channel mono layout. Existing raw 2336/2352 handling and BIN/CUE precedence unchanged. Startup warns about stripped voice files. XA decoder now rounds the predictor, maps reserved shifts to 9, and supports 8-bit XA. Independent implementation based on PSX-SPX (https://psx-spx.consoledev.net/cdromformat/#cdrom-xa-audio-adpcm-compression); no external implementation copied. Linear resampling is still approximate. 100000 randomized decoder samples, 48 synthetic sector checks, and original CD filter isolation tests (8364 selected, zero other-channel/file samples) passed per compiler. No physical retail listening test, original raw image, or individual SFX auditory validation; not a complete sound-fidelity fix.

## OpenGL
R59 removes repeated checks for already admitted enhanced DMA jobs; full final batch preflight/CPU fallback remains. 17,244 redundant prior-job checks avoided versus 3,438 new-job checks in the 44-case sweep per compiler; no pixel mismatches. Same maximum 16-triangle policy as R58. GPU-resident enhanced framebuffer and direct presentation still pending. Synthetic llvmpipe benchmarks do not establish RTX 3060 speedup. See timed logs. No fresh physical GPU or complete campaign benchmark. No full regression suite or all-64 visual matrix rerun.

## Test caveats
An interrupted build was resumed; both compilers successfully relinked. Initial R26 test invocation used a Japanese ENC instead of English ENC and then attempted optional localization aliases missing from this asset set; reran the required text/ray/XA isolation test successfully without the unrelated optional alias suite. Earlier first GL run lost its X display during teardown; clean reruns passed. Final frontend/retail startup and save tests ran against final rebuilt game binaries. Prior R59 GL sweeps were conducted before the final audio/map changes; the final relinked GL tests are separately logged if completed. 

## Final FPS measurements (960x720 synthetic moving DMA workload)
Final rebuilt-object tests, 36 timed frames per configuration, median of three runs, Mesa llvmpipe. Both compilers passed all 44 exact cases, 300 long runs (3113 triangles), malformed GPU readback CPU recovery and active True Color quicksave/replay.

| Renderer | GCC FPS / ms | Clang FPS / ms |
|---|---:|---:|
| Software | 57.552 / 17.376 | 73.775 / 13.555 |
| Software True Color | 68.195 / 14.664 | 66.237 / 15.097 |
| OpenGL 2-job policy | 44.394 / 22.525 | 43.873 / 22.793 |
| OpenGL 16-job policy | 41.846 / 23.897 | 36.231 / 27.601 |
| OpenGL 2-job True Color | 41.206 / 24.268 | 36.465 / 27.424 |
| OpenGL 16-job True Color | 39.596 / 25.255 | 38.812 / 25.765 |

Startup with the final binaries (120 frames): GCC Software 58.23 FPS, Hardware requested/fallback 57.91; Clang 57.78, 58.05. Actual NVIDIA or retail in-campaign FPS not measured. 216 versus 36 blocking reads reflects the already-existing R58 batch capacity, not a new R59 transfer reduction. The final timings do not show a universal FPS improvement.

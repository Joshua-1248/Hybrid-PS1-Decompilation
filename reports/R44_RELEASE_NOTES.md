# Hybrid PC R44 — experimental compact scanline workgroup scheduling

## Implementation
R43 already transfers covered scanline spans but dispatches a rectangle sized to the widest span. R44's opt-in `HYBRID_GL_HIGH_SCHEDULE=1` adds a compact dispatch table of (row, first packed group) entries. Each 64-lane workgroup owns a contiguous row chunk and uses the same packed output offsets, destination snapshots, texture lookup and blending. Selection requires at least 20% fewer workgroups than the rectangular layout, bounded table capacity and the OpenGL guaranteed X group limit. The ordinary shader is compiled without the scheduling branch when the option is off. A separate first-use whole-rectangle CPU oracle for each color/dependency/perspective class protects the new layout; invalid/ambiguous results follow existing fallback policy. Context teardown resets stats and verification. `HYBRID_GL_AUDIT=1` logs scheduled draws, avoided workgroups and equivalent rectangular workgroups. No persistent enhanced framebuffer, asynchronous readback, or new GPU batching is claimed. Software remains default. R43 replay cache remains independent and opt-in.

## FPS audit
Xvfb/Mesa llvmpipe (CPU-based OpenGL), LP_NUM_THREADS=2, HYBRID_RASTER_THREADS=2. New 960x720 synthetic moving-geometry benchmark, 24 frames per run, three runs per configuration; changes GP0 draw offset and hashes display and native VRAM every frame. Replay is disabled. Both GPU modes match each frame hash from CPU; this includes native VRAM, not just final display. Ordinary vs scheduled comparisons run on R44, not a separate R43 executable. Because this benchmark hashes native VRAM on every frame it is not directly comparable to R43's repeated-geometry benchmark. No physical GPU, full retail campaign FPS, or CD-audio track playback tested.

| Moving mode | GCC FPS (ms) | Clang FPS (ms) |
|---|---:|---:|
| Software | 76.787 (13.023) | 78.357 (12.762) |
| Software True Color | 67.800 (14.749) | 65.768 (15.205) |
| OpenGL ordinary | 52.766 (18.952) | 50.581 (19.770) |
| OpenGL scheduled | 51.867 (19.280) | 55.871 (17.898) |
| OpenGL True Color ordinary | 45.835 (21.817) | 47.345 (21.121) |
| OpenGL True Color scheduled | 48.092 (20.794) | 49.450 (20.223) |

Both compilers: 1,281 scheduled draws, 387,395 avoided out of 1,442,622 equivalent rectangular workgroups (26.85%), 1,055,227 launched, zero unexpected failures. This counts workgroups, not GPU cycles or memory traffic; readback size is unchanged and an extra schedule table is uploaded. Mixed timing results justify keeping the option off by default. The original R37 repeated benchmark and R42 perspective benchmark were also rerun with scheduling on; raw logs include timing and hashes.

## Verification
Both compilers: 1,000 randomized schedule layouts, 106,865,019 active packed lanes accounted for; 288 moving GPU frame comparisons plus 24 deliberate first-scheduled-readback fault fallback frame comparisons; 112 enhanced sequences, 1920x1440, True Color, rounding, malformed data and quicksave/restore; 504 blend/mask sequences; 240 tagged perspective sequences including UV ties and save/restore. The initial blend run reached an old counter-only assertion (expected exactly four compact checks); new scheduling adds two independent checks. The adjusted assertion retains the old exact count when scheduling is off and bounds it to 4–8 when on. All original pixel comparisons remain unchanged. Initial failure log retained. Both compilers freshly compile changed host units and relink using unchanged generated objects (not clean full rebuild). All src/reference/tools and THIRD_PARTY_NOTICES.md preserved; no additional third-party code, driver or SDK redistributed. Existing licensing/attribution and game rights caveats remain in force. Archive uses R43 whitelist plus explicit R44 sources/tests/reports; no disc data, original executable, BIOS, audio, save states or generated AOT sources bundled. See source integrity and executable SHA-256 reports.

Additional regression runs after the main sweep: both compilers pass R43 replay with the new schedule enabled, native DMA boundaries/failure recovery, retail quicksave/quickload with locally recovered Japanese disc assets, and 120-frame retail startup in both requested renderer modes. Hardware request falls back to Software on llvmpipe. Complete regression suite not rerun. The per-compiler native FPS and startup results are in the logs below.

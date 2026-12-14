# R41 — exact enhanced OpenGL input reuse

R40 is the verified source baseline. R41 retains the packed destination and scanline-plan input buffers with exact CPU byte shadows. Unchanged prefixes need no transfer; changed bytes use a single bounded enclosing range. Tail bytes remain valid after shorter uploads, allocations invalidate validity, and cache memory is freed on renderer shutdown. Allocation failure reverts to full uploads. The shader, native VRAM synchronization, CPU-visible enhanced surfaces, reference code, game modifiers and preferences are unchanged. This is not a persistent full enhanced-resolution framebuffer, deferred readback, asynchronous readback or enhanced batching. CPU pixels remain authoritative, and per-triangle readback is unchanged.

Software remains default. `HYBRID_GL_HIGH_UPLOAD_CACHE=0` independently restores full enhanced input uploads (retained buffer allocation may differ from R40). `HYBRID_GL_AUDIT=1` reports bytes avoided and complete upload hits. Existing blend and enhanced overrides remain available. No new third-party dependencies or source were introduced.

## Transfer audit (both compilers)
- 504 blend/mask sequences: destination uploads 518,727,368 -> 388,556,488 bytes (130,170,880 bytes saved; 25.09%). Scanline plan uploads saved 1,070,032 bytes. 1,112 dependent commits, 400 oracle checks, 4 compact checks, zero unexpected failures.
- 960x720 mixed timing workload: destination uploads 75,135,704 -> 74,143,448 bytes (992,256 bytes saved; 1.32%); plan uploads saved 1,357,568 bytes, 128 full plan hits. Readbacks unchanged at 436,815,832 bytes, 1,630 commits. No unexpected failures. The mixed workload does not exhibit a timing improvement; caching has CPU comparison/copy overhead.
- Targeted repeat/mutation/resize tests: 24 exact display and VRAM hashes per session, two fresh backend sessions, plus 24 comparisons with the cache disabled, per compiler. Each enabled session avoided 98,172 destination bytes and 60,392 plan bytes with 10 destination and 12 plan complete upload hits. Zero failures; counters reset at teardown. This tests backend restart in the same GL context, not destruction/recreation of a physical GPU context.

## FPS audit — measured sequentially, Mesa llvmpipe
Synthetic 960x720, median of three 20-frame runs; R40 binaries freshly rerun. FPS (ms/frame):

| Mode | R40 GCC | R41 GCC | R40 Clang | R41 Clang |
|---|---:|---:|---:|---:|
| Software | 116.728 (8.567) | 120.565 (8.294) | 136.340 (7.335) | 136.863 (7.307) |
| Software True Color | 107.067 (9.340) | 96.799 (10.331) | 102.719 (9.735) | 98.217 (10.182) |
| OpenGL | 74.462 (13.430) | 69.488 (14.391) | 72.976 (13.703) | 72.017 (13.886) |
| OpenGL True Color | 63.307 (15.796) | 62.366 (16.034) | 63.159 (15.833) | 59.144 (16.908) |

Native DMA R41 Software GCC 596.795 (1.676 ms), Clang 473.161 (2.113 ms); OpenGL GCC 413.772 (2.417 ms), Clang 437.317 (2.287 ms). Native draw algorithm unchanged. Startup 120 frames: Software GCC 58.10 FPS, Clang 57.94; Hardware request fell back to Software GCC 58.20, Clang 57.99. Original executable is available, but disc assets including FONT.MUF are missing. No actual retail gameplay or physical GPU FPS measured. Differences in unchanged Software paths indicate timing noise; no speedup claimed.

## Verification
Both compilers: 20,000 exact upload range tests, 72 targeted cache comparisons (two enabled sessions and disabled), 504 blend/mask sequences, 112 enhanced sequences, 1920x1440 hashes, exact rounding, enhanced quicksave/restore, native transition, corruption fallback, 16 DMA boundary cases and injected readback failure. GCC ASan/UBSan range planner passed. Changed GL and dependent units compiled and relinked with existing matching R40 generated objects; not a clean regeneration. Full regression suite not rerun. All source outside the new host implementation, Makefile, notices, and tests remains unchanged. No commercial assets added.

Next: persistent enhanced destination surfaces and ordered batching across primitives with explicit CPU/GPU coherence boundaries. Avoid per-triangle readback; verify whole-frame correctness before relying on GPU ownership.

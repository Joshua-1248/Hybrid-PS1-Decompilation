# Hybrid PC R62 — SPU command latching and capture RAM

Baseline: R61. This revision addresses device playback state, not audio quality. Original guest voice priority/cooldown logic, assets, XA decoding, OpenGL renderer, reference and generators remain unchanged. Independently implemented using behavioral reference to the supplied DuckStation SPU and hardware documentation at https://psx.wiki/hardware/spu/registers/ and https://psx-spx.consoledev.net/soundprocessingunitspu/. No external source code incorporated; existing attribution and rights notices retained.

## Changes
- Key-On/Key-Off register writes synchronize elapsed audio first, then latch 24 voice bits. Each halfword replaces its corresponding pending bits. Apply pending commands at every second generated enabled SPU sample, release before restart, with restart winning on overlap. Last-written guest register readback retained (hardware docs). The pair cadence is modeled, not hardware-cycle verified; Gaussian interpolation and exact startup pipeline delay are unchanged/not implemented. Disabled-SPU behavior remains limited: no command commits or capture advancement while disabled.
- Implement four 512-sample sound-RAM capture channels (CD left/right, voice 1/3 post-envelope), gated by configured RAM size bits. Writes are little-endian, wrap within each 1 KiB buffer, and match programmed IRQ9. SPUSTAT bit 11 tracks which half is being filled. No claim of cycle-accurate hardware IRQ prediction; reverb and inactive voice IRQs remain missing.
- Extend audio snapshot section with pending commands, pair phase and capture cursor. Accept old section length and initialize new fields to zero on legacy load, since old writes were applied immediately. Old saves load, but previously unmodeled capture position cannot be recovered exactly; R61 cannot read the enlarged R62 section. New fields validated in preflight. Host pointers remain excluded.

## Verification
Both GCC and Clang host audio objects rebuilt and both executables relinked using preserved generated objects. New tests exercise real register writes, command boundaries, order, 24-bit masks, same-half replacement, current start-address sampling, all four capture channels, wrap, IRQ, status and RAM configuration gating, pending-command/cursor restore, and legacy audio migration. Old R60/R61 tests updated to advance the clock to the new command boundary; original release/IRQ assertions retained at the correct timing. A public-register capture test against unchanged R61 fails (exit 134). All test entries in r62_results.txt returned 0, including nine device groups, R60 audio, R61 IRQ/queue, reverb, XA/channel tests, Japanese retail replay equivalence, GCC-to-Clang restore and loading an actual R61 save. An initial test-only helper name collided with runtime tick(); renamed and rebuilt successfully. Full regression suite not run.

## FPS audit
120 presented retail startup frames (SDL dummy audio, llvmpipe fallback; no physical GPU):
| Renderer requested | GCC FPS | Clang FPS |
|---|---:|---:|
| Software | 58.11 | 58.10 |
| Hardware (Software fallback) | 57.52 | 56.99 |
All four runs queued 88064 host frames, zero latency drops and queue errors. All contained zero native character requests and no SPU voice activations. Audible campaign playback and intermittent character sound failure not reproduced/verified in this pass. No renderer changes or live physical GPU FPS. Remaining: actual campaign voice traces, complete SPU transfer/FIFO timing, reverb and inactive-voice IRQs, accurate voice startup and remaining envelope/volume behavior. Preserve native intentional rejection rules.

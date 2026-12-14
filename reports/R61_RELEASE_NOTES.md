# Hybrid PC R61 — SPU address-match IRQ and audio output reliability

Baseline: R60. This release targets missing playback, not asset fidelity or forced voice requests. Original guest instructions, cooldown/priority logic, XA decoding, OpenGL rasterizer and original reference/generator code unchanged. Independent implementation based on PSX-SPX hardware documentation (https://psx-spx.consoledev.net/soundprocessingunitspu/) and behavior comparison with the supplied DuckStation SPU source. No third-party code or assets copied; existing notices retained.

## Changes
- IRQ9 address matching now raises CPU I_STAT bit 9 and latches SPUSTAT bit 6 on modeled active ADPCM block fetches (both 8-byte halves), manual transfers, DMA4 reads/writes and matching transfer addresses. Enabling IRQs or changing IRQA checks existing active blocks and the transfer pointer. Disabling IRQ9 clears the SPU latch, without independently acknowledging CPU I_STAT. CPU acknowledgement alone does not rearm the SPU latch. IRQ assertions are counted in the audio exit audit. This is a partial address-match model, not cycle-accurate IRQ9; capture, reverb, inactive voice accesses and asynchronous FIFO timing are not implemented here.
- Clear the ADSR register when a nonlooping ADPCM voice ends. Existing saved SPU struct layout is unchanged.
- Ordinary SDL playback waits for a draining queue to make room instead of immediately dropping a complete 1024-frame block. Existing ~150 ms high-water threshold and fast-forward drop policy retained; at most 32 one-millisecond wait requests per block. A stalled device can still drop a block, and OS scheduling may extend actual wait time. This is not a guarantee of lossless playback with a broken or persistently overloaded audio backend.

## Verification
Both GCC and Clang incrementally rebuilt and linked using existing original-executable-authenticated AOT objects. New IRQ tests cover enable/rearm, independent CPU acknowledgement, second half of block, late enable, manual transfer wrap, DMA read/write. Queue tests cover drain, full/stalled device, fast-forward and threshold. Negative control with R60 audio implementation fails the SPUSTAT IRQ assertion (exit 134). Existing R60 timing, native voice gate, SPU reverb, device tests and XA isolation pass. Retail quicksave/restore passes, including GCC-to-Clang and an R60 save. Test logs included. Compiler emitted preexisting XA formatting and test-path truncation warnings; no build errors. Full suite not rerun.

## Startup performance (SDL dummy audio, 120 frames)
| Renderer requested | GCC FPS | Clang FPS |
|---|---:|---:|
| Software | 57.78 | 58.07 |
| Hardware (Software fallback) | 57.73 | 57.97 |
All four runs queued 88064 host frames and dropped zero; R60 archived startup logs dropped 4096/3072 GCC and 4096/0 Clang. Startup contained no native character sound requests or SPU IRQ assertions, so this comparison cannot establish a fix for the intermittent campaign sound problem. No physical GPU, audible playback or campaign FPS measured. Audio backend timing may affect FPS under sustained overload. No renderer change or new shader benchmark in R61.

## Remaining
Sample-boundary KON/KOFF latching, capture/reverb/inactive voice IRQs, complete SPU transfer timing and tracing actual missing sound events in retail gameplay. Do not force original rejected voice requests to play. Existing licensing and rights caveats apply.

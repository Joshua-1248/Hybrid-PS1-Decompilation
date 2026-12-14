# Hybrid PC R60 — audio playback reliability

Baseline: exact R59 source archive. The focus is intermittent missing sound playback, not audio quality. No XA decoder or asset replacement, no arbitrary forced playback and no renderer changes. Both native Linux compiler builds relinked using the unchanged generated AOT objects authenticated against the original Japanese 5.877 executable (SHA-256 968f3ed561728c4212b44a3593fcf4d5331f9858a6a482e78ba8581bb5b32401).

## Corrected ordering and state
- Synchronize elapsed SPU samples before CD control commands/sector events/volume changes mutate audio input, and before DMA4 reads or writes sound RAM. R59 could flush or overwrite the source of already-due audio. This is still the existing approximate device clock, not a cycle-accurate CD/SPU scheduler.
- Aligned SPU start/repeat addresses; cleared stale output/envelope readback on retrigger; preserve existing release progress on repeated KOFF. A completed one-shot in the current bounded model no longer decodes a spurious extra block. Real hardware inactive-voice address progression and IRQ9 still need a fuller implementation; this change is not proof of hardware-complete SPU behavior.
- Native voice request 0x80069e04 includes native time/priority branches; playback dispatch 0x8001dd84 includes original CD control. Instrument both, preserving original instructions and the existing player-voice mute preference. A test executes the actual generated native gate for a suppressed request, forced dispatch and intentional PC mute. It does not force new sounds into gameplay.
- Automatic exit summary counts native requests and dispatches, KON/KOFF/ENDX, DMA4, XA accepted/filtered/muted, CD response overflow, queued/consumed/flushed CD frames and host output queue results. Counts are cumulative across a session including reloads, not serialized state. The host queue still drops blocks above its existing latency bound; the audit exposes that instead of changing latency policy without real-session evidence. Filtered sectors are often normal interleave behavior, not necessarily an error. Optional `HYBRID_TRACE_AUDIO=1` prints event details and CD control command parameters.

## Reference and licensing
Consulted the supplied DuckStation `src/core/spu.cpp` (sample/voice state ordering and aligned addresses) and PSXRecomp `runtime/src/spu.c` (register model), plus PSX-SPX public hardware documentation: https://psx-spx.consoledev.net/soundprocessingunitspu/ and https://psx-spx.consoledev.net/cdromdrive/. The supplied DuckStation license is CC BY-NC-ND 4.0 and PSXRecomp is PolyForm Noncommercial 1.0.0. No source, tables, assets or binaries from either project copied or distributed. Changes are independent implementations in existing host files. Existing notices and original reference/generator files unchanged.

## Verification and limitations
New timing test fails against unchanged R59 at the Pause assertion (expected negative control); R60 preserves 1024 audible frames before flush, preserves over 1000 audible frames before DMA4 replacement, tests aligned voice start/repeat, release/retrigger and ENDX, and tests native request/dispatch/mute distinctions. Both GCC and Clang pass. Existing CD/device nine-group test, XA channel isolation (8364 selected, zero other-channel/file samples), reverb and retail save/replay tested; see attached logs. Existing R59 save restored. No raw game or original audio data included. Separate CD-DA tracks were absent in the local retail startup/save tests; complete audible campaign validation and reproduction of the user's specific intermittent failure remain outstanding. Key-on/off sample-boundary latching, SPU IRQ9, full transfer timing, exact envelope/loop behavior, and CD command queue saturation still require further investigation. No full regression or renderer benchmark rerun; no physical GPU or campaign FPS measured.

### FPS audit (120 presented frames, 0 physical GPU frames)

| Renderer | GCC FPS | Clang FPS |
|---|---:|---:|
| Software | 57.29 | 57.93 |
| Hardware requested, Software fallback | 50.45 | 57.89 |

Mesa llvmpipe was rejected by the production hardware detector. SDL dummy audio output; no listening validation. GCC fallback startup dropped 3072 host frames at the existing latency threshold (startup contained no character requests). Do not treat this as the cause of campaign audio loss.

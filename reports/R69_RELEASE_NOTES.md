# Hybrid PC R69 — SPU arithmetic and noise playback

Baseline: packaged R68. Changes are restricted to the host SPU model and revision label, tests and documentation. Original Japanese 5.877 reference code, AOT generators, CD controller, timing constants, game asset handling and save-state layout unchanged.

## Corrected behavior
- SPU ADPCM filter selector is a full four-bit value. Reserved 5–15 use no predictor feedback, rather than aliasing to other filters or filter 4. Existing valid predictor arithmetic and reserved shift=9 handling left intact.
- Pitch modulation uses the original signed 16-bit pitch, multiplies by the previous voice's signed output plus 32768, truncates to 16 bits and then clamps unsigned to 0x3fff. Unmodulated pitch also clamps to 0x3fff. R68 pre-clamped to 0x4000 and let modulation exceed the hardware limit.
- Noise-enabled voices still follow block/loop addresses and set ENDX, but end-without-repeat does not force the voice off. Ordinary ADPCM end-without-repeat unchanged.
- CD volume matrix sums individually shifted products, saturating before SPU CD gain; the CD capture channels record the matrix output even with CD mix disabled. Final SPU mix is saturated before main volume, not only after it. This also removes potential signed multiplication overflow in the final mix path.

Independent implementation; behavior compared with user-supplied DuckStation `src/core/spu.cpp` (DecodeBlock, SampleVoice, sample mixing) and `src/core/cdrom.cpp` (GetAudioFrame). No upstream code imported. The reference is corroboration, not a physical PlayStation measurement. Existing linear interpolation, approximated reverb, fixed volume sweeps, key-on pipeline, transfer FIFO timing and valid-filter rounding remain outside this pass.

## Verification
- GCC and Clang: changed audio/main compilation and fresh executable links; reused unchanged generated and other object files from recovered R68 build. Compared surviving source inputs against the R68 archive. Existing GCC misleading-indentation warning in xa_decode.h (unchanged). Both binary help invocations identify R69.
- New test_r69_spu: 176 reserved ADPCM filter/shift pairs (4928 decoded sample checks); 524288 modulated plus 524288 unmodulated pitch arithmetic vectors; end-of-block noise/ADPCM behavior; signed CD matrix clipping, rounding and capture; overloaded positive/negative voice mix with half master volume. PASS each compiler.
- R60, R61, R62, R63, R67 audio tests, R68 CD stream continuity, R65 MDEC and reverb tests PASS each compiler. Initial CD stream test invocation used the packaged placeholder game directory and failed fixture discovery; repeated with private retail tree and marker tracks, passed.
- Direct P69.EXE retail intro: first marker sample 330167 (7.486780 guest audio seconds), unchanged from R68; 88200 marker samples over the following two seconds on both compilers. Synthetic marker tracks, not original Red Book soundtrack.
- R65 actual retail FMV checkpoint: deterministic RAM/VRAM/MDEC and audio sample count replay, cross-phase Quickload, repeated restore PASS each compiler. Snapshot structure unchanged; no fresh test loading an actual R68 save file.

## Limits
Does not establish the cause of intermittent player character sounds, nor repair music onset relative to real hardware. Original Red Book audio is absent from recovered assets; original disc extraction omits two XA sound groups per sector. No fresh full uninterrupted bootstrap, SDL window, active campaign, physical GPU or physical audio comparison in this revision. Variable CD seek/response timing not changed. No game files, marker WAVs, generated build output, saves or proprietary references distributed anew.

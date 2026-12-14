# R116 — Native C geometry integration

Five structured C block replacements derived from the authenticated Japanese retail instructions and existing staged renderer drafts. Production native_dispatch selects only the exact entry addresses; original AOT remains fallback for invalid pointers, pending loads, IRQ/boot context or insufficient instruction budget. Each replacement returns at its original scheduling boundary and charges the original guest instruction count plus GTE latency. No new shader or GPU architecture changes. Existing Hardware mode and experimental native paired GPU modes remain available.

Default: native geometry enabled. Set HYBRID_NATIVE_GEOMETRY=0 to restore R115 geometry dispatch. HYBRID_GL_AUDIT=1 reports five native block counters. Existing R115 GPU toggles unchanged.

## Verification
- GCC and Clang: 10,240 AOT state comparisons each; additional 10,240 micro/AOT state comparisons each, including all 8 combinations of crack repair, perspective and subpixel options. Entire H state compared. Budget, pending load, and IRQ guards checked. Timing measurements are small fixture measurements and vary; no consistent end-to-end FPS gain established.
- GCC and Clang: 4,096 full model fixtures each, with new model transform and projection blocks plus original emitter; complete H equality, all 8 primitive kinds, 20,480 packet headers and 71,680 metadata vertices per compiler. These are synthetic models, not retail gameplay model verification.
- Private Japanese retail checkpoint: 24 frames x 3 renderer passes x 5 runs x 2 compilers = 720 replayed frames, including native C enabled/disabled, cracks on/off, and paired native GPU with cracks on. Within each run RAM, synchronized VRAM and displayed pixels agree across renderers; reference hashes also match across the native-C enable/disable switch. Same final guest steps, VBlank and IRQ counts. No model-loop invocations in this particular checkpoint. Each enabled pass uses 576 room corners, 5834 GT4 initial projections, 4590 GT4 shading blocks (631658 original instructions, 803706 steps including GTE cost). Normal Hardware remains free of routine enhanced readbacks; native paired experiment shows zero native/ enhanced CPU rasterization and one final sync in paired tests.
- Measured llvmpipe timings mixed; native C does not yet establish improved physical GPU performance. Entire model and room functions are not yet substituted in production. No historical C matching promotion.
- Both x86-64 Linux executables relinked with new native, frontend and main objects; other generated and runtime objects retained unchanged from R115. Private game files and checkpoints excluded.
- No external source code or assets imported. Preserve all prior notices and rights review gates; this is a private development checkpoint, not a public-release clearance.

Logs: reports/R116_video/.

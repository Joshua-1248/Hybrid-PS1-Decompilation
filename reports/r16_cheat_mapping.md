# R16 – European cheat code correspondence (Japanese executable)

Japanese SHA256: 968f3ed561728c4212b44a3593fcf4d5331f9858a6a482e78ba8581bb5b32401.
European SHA256: 1ed9da06062c19fdc9decfc1915542b428ae865125c273219c323eaea381188d.
The source collection is the user's European GameShark file, plus codes supplied in the conversation. The matching process compares 25-instruction windows, masking J/JAL targets and relocatable immediates, then examines the original register and memory flow. No original game instruction bytes or matching reference files changed. All AOT alternatives are disabled by default. The generator asserts original instruction words before emitting alternatives.

| Feature | EU | JP | Implementation |
|---|---|---|---|
| Cannot die | 8002C08C | 800266F4 | 24020001 -> 0 result, native health-zero store remains; one death-state path, not proven all death types |
| Panting | 8002B5F8 | 80025C60 | 2C42001D -> 2C42000A; compares unsigned health minus 1, accepts health 1..10 |
| High pain sound | 8003D4C4 | 800379B8 | 2842001E -> 2842000D; signed comparison <13 (exact supplied patch, not a verified inclusive audio cutoff) |
| Auto-lookahead | 8002C328/348/364/3A4/3C4/3D8 | 80026990/9A8/9C4/A04/A24/A40 | suppress six stores; JP control flow differs, existing offsets may persist; EU guard not ported |
| Rapid fire | 8014F418, 8014F50C | 80156D70, 80156E64 | clear low bytes before each guest frame, matching EU code; native countdown accesses at 80026B3C and 80026B24 |
| Enemies/items | 800F45F8 | 800ED0E0 | candidate native debug flag; both EU on/off addresses refer to same 32-bit word; gameplay map effect unverified |
| FPS mode | 800A5C88 | 8009E774 | paired read override 1 at identified gameplay sites |
| FPS interval | 800A5E58 | 8009E944 | paired read override 0 at 80019384; original RAM values and initializer retained; no timing validation yet |
| No reload | original magazine decrement | 80026D38, 80026CC0 | suppress magazine and direct reserve decrement, respectively; empty weapon may still require reload; native infinite ammo flag remains separate |
| Dithering | native GPU E1 mode | host gpu.c | optional suppression, no change to PSX register state |

Deferred: kill-all enemy lifecycle and safe map reveal; full-map EU code 8002BCF8 2400 targets the immediate halfword of a LUI (JP 80026360), unsafe as written. EU 'weapons don't use up ammo' at 8002EC1C maps to a frame-processing call, not used. Moon jump candidate ceiling-jump code 8002CD7C maps to 800273E4 (86430018) but not equivalent to a verified continuous ascent mechanic. Give Everything, full noclip, direct debug menu entry, true modern action bindings, analog look/movement, window-resolution 3D, affine correction, geometry precision, separate auto-aim, turn acceleration, auto-center remain unfinished. All newly added host flags are session-only, and no gameplay, actual FPS/timing or physical controller validation is claimed.

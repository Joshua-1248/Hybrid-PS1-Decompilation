# R39 — 2026-11-29 — movement and aiming preferences

## New options

- F12 > Modifiers: Strafe speed = backpedal speed; Strafe speed = forward speed. Mutually exclusive, Off by default. Original JP character presets, acceleration and steady-state speed; digital and analog supported. Tests execute the native movement function from rest for 150 ticks, and compare speed magnitudes across all four character presets, three native movement modes, both directions, baseline and micro dispatch. Analog uses the original speed caps for matching axes. Diagonal traversal, dynamic transitions and live gameplay not independently verified.
- F12 > Preferences > Crosshair: Off by default, RGB 0–255 each, transparency 0–100%, size 50–300%, preview. Centered adaptation of the original Smart Sight four-line target marker; not a call to the original actor-projected marker, which remains untouched. Host display overlay, independent of renderer and native VRAM. Persistence in host controls configuration, not guest save state. Gate uses recent native HUD entry, suppresses in F12, map/demo; actual retail HUD/pause appearance not verified.
- F12 > Preferences > Vertical Auto-Aim (shots): Off by default. Distinct from the former Vertical auto-aim camera preference, now labeled Vertical camera tracking. For eligible player hitscan calls, narrows native target acquisition to firing direction and reuses slope from native LOS-validated actor, then traces original forward ray with the original collision routine. No direct damage or forced hit. Follow-up pellets retain original spread; no target uses level or manual pitch; extreme slope outside native signed product range retains native target endpoint. In this checkpoint shot auto-aim takes precedence over manual projectile/melee aim; those attacks keep native targeting, not a new Doom-style vertical projectile implementation. Native target selection and actual enemy-hit behavior in retail levels are unverified. Default disabled behavior retains previous options.

## Verification on development host

Both GCC and Clang host code recompiled and relinked against unchanged generated objects. 96 actual native digital movement terminal-speed comparisons and 12 analog cap checks per compiler; sliders/clamps, menu exclusivity, config roundtrip, alpha/size checks, hit-slope/miss/NPC/pellet hook tests, four native upward/downward collision-ray argument setups (not actual map hits). 448 menu layouts, controls/options regression, 80 damage indicator cases, R29 manual projectile/melee tests, 1M-step startup with micro on/off and both compilers identical hashes. Native and enhanced synthetic GL tests pass including exact pixel hashes, failure recovery and save/restore. Complete retail disc missing FONT.MUF, so no end-to-end gameplay or physical GPU measurements. Existing R31 test source has misleading-indentation warnings on GCC; no production compilation errors. Full regression suite not rerun.

## FPS / frame time (median synthetic tests)

| Mode | GCC FPS (ms) | Clang FPS (ms) |
|---|---:|---:|
| Native software | 553.600 (1.806) | 469.735 (2.129) |
| Native GL | 410.986 (2.433) | 453.692 (2.204) |
| 960x720 software | 131.604 (7.599) | 129.691 (7.711) |
| 960x720 GL | 91.094 (10.978) | 82.757 (12.084) |
| 960x720 software True Color | 105.569 (9.473) | 101.293 (9.872) |
| 960x720 GL True Color | 73.024 (13.694) | 71.180 (14.049) |

Software startup 120 frames: GCC 57.81 FPS, Clang 58.02 FPS. Hardware requested with Software fallback: GCC 57.90 FPS, Clang 58.18 FPS. OpenGL benchmark driver Mesa llvmpipe, not physical GPU. Variation is not a verified improvement; R38 rasterizer unchanged. No actual retail gameplay FPS.

## Preservation

Original reference, generator, OpenGL renderer implementation and existing third-party notices retained. Host integration changes in runtime, frontend, controls and menu; helper headers under new/. No commercial executable/disc assets included. Separate SHA-256 manifest for R39 executables. See raw logs and integrity report.

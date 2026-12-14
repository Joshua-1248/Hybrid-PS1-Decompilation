# R66 — Retail intro TIM presentation audit (R65 runtime)

## Disposition
No production code changed and no new executable was built. The supplied R65 binaries already display the original Japanese startup TIM images. The reported missing images could not be reproduced on the supplied JP disc tree in this environment. R66 adds repeatable validation and documents the remaining gap rather than substituting a host slideshow or inserting speculative guest changes. The executables are byte-for-byte copies of R65. This is not a newly compiled R66 runtime.

## Retail inputs and ordering
Authenticated Japanese SLPS-01102 5.877:
- SLPS_011.02 SHA256 b909e1b1edf50800a5d0f7e117d85f44f34a2be6b45fc8aebec41e3d672fa6a6
- STARTUP/P69.EXE SHA256 968f3ed561728c4212b44a3593fcf4d5331f9858a6a482e78ba8581bb5b32401
- Retail tree synthesized as ISO9660: 493 files, 29 directories; extracted media, zero CDDA tracks.

Original startup trace: WARNING.TIM -> SPS.TIM -> COPYRITE.TIM -> MOTIVE.VID -> ELITE_N.AV -> P69NTSC.AV -> LOADING.TIM -> P69.EXE. The first three TIMs are direct 15-bit 320x240 uploads; LOADING is a 15-bit 640x240 image. P69 contains the LOGO640.TIM reference and the early text-crawl code. LANGUAGE.TIM is a separate language selection asset; DEMOLOGO.TIM and DEMOCONT.TIM are present as files, but neither has a filename string in either JP executable; not forced into retail startup. No conclusion about indirect references from string search alone.

## Native verification
GCC bootstrap headless, native 320x240 PPM, exact bit-replicated BGR555 comparison:
- 150,000,000 guest instruction steps, WARNING.TIM: 76,800 / 76,800 pixels.
- 220,000,000 steps, SPS.TIM: 76,800 / 76,800 pixels.
- 270,000,000; 280,000,000; 290,000,000; 300,000,000 steps, COPYRITE.TIM: 76,800 / 76,800 pixels at each checkpoint.
- At 260M COPYRITE was requested but the framebuffer was black (loading/transition). A file read alone is not proof of display.
- Both GCC and Clang direct-main boot, 150,000,000 steps: LOGO640 background visible underneath early Japanese text overlay. 99.604167% of all 153,600 pixels exact; 99.945764% of nonblack original image pixels exact. Remaining pixels include crawl text. This is not certification of all text, effects or timing.

## Real SDL verification
Xvfb, X11 24-bit visual, 320x240 scale-1 actual SDL window, Software renderer, dummy audio, 100% guest clock. XGetImage captures the actual window rather than native VRAM. For LOADING, compare to even and odd nearest-neighbor samples of the 640-wide TIM, require complete equality to one of them. For all others, compare full 320x240 original converted pixels. Start button via genuine XTest keyboard events skips each movie so the test can reach the loading image promptly. No artificial injection of images, PC writes, or BIOS bypass. Results:
- GCC standard: all four exact, in order.
- GCC True Color + Window Resolution: all four exact, in order.
- Clang standard: all four exact, in order.
- Clang True Color + Window Resolution: all four exact, in order.
- GCC standard + Quickload: all four exact, Quicksave created during WARNING.TIM; pressing F9 when LOADING.TIM displayed restored the earlier warning frame with exact pixel equality and unchanged save bytes. Original startup code resumes. Does not prove in-game level loading interruption.
- A concurrent GCC enhanced run encountered X11 BadWindow while looking for a window. The test now ignores only the transient BadWindow discovery error; rerun on separate display passed. This was a harness issue, not an observed guest crash.

There is an initial black interval of roughly six seconds before the first TIM on the tested startup at normal pace. Original hardware timing is not measured. Do not remove it speculatively. Physical GPU and audio listening not tested. Movies skipped by player input in this sweep; R65 movie decoder unchanged. No new whole-game performance measurement; parallel test wall times are not benchmark results.

## User installation diagnostic
Use a fresh invocation of bin/hybrid_pc_gcc or bin/hybrid_pc_clang in the R65/R66 package. Keep the full original disc tree under bin/game/, including the original startup executable SLPS_011.02 at the root (not inside STARTUP), and all STARTUP/*.TIM and movie files. Unset HYBRID_SKIP_STARTUP and HYBRID_BOOTSTRAP_EXE unless intentionally supplying the authenticated bootstrap. R65 automatically falls back to direct P69.EXE when the root startup file is absent; this bypasses the warning, SPS, copyright and bootstrap loading images. This is a possible configuration cause, not proof of the owner's reported issue. Raw CUE still requires separate executable files per R65 documentation.

## Reproduce
Requires original disc files and NumPy for the tests, Xvfb/X11/libXtst for SDL tests. Run from package root:
```
xvfb-run -a -s '-screen 0 800x600x24' python3 tests/test_r66_intro_tims.py bin/hybrid_pc_gcc bin/game
xvfb-run -a -s '-screen 0 800x600x24' python3 tests/test_r66_intro_tims.py bin/hybrid_pc_gcc bin/game --enhanced
xvfb-run -a -s '-screen 0 800x600x24' python3 tests/test_r66_intro_tims.py bin/hybrid_pc_clang bin/game
xvfb-run -a -s '-screen 0 800x600x24' python3 tests/test_r66_intro_tims.py bin/hybrid_pc_clang bin/game --enhanced
xvfb-run -a -s '-screen 0 800x600x24' python3 tests/test_r66_intro_tims.py bin/hybrid_pc_gcc bin/game --quickload
python3 tests/test_r66_logo.py bin/hybrid_pc_gcc bin/game
python3 tests/test_r66_logo.py bin/hybrid_pc_clang bin/game
```
No retail files, captured frames, original disc images, or quicksaves redistributed. Tests use the owner's private files.

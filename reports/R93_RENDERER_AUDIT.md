# R93: Skip Intro release and OpenGL architecture audit

## Implemented and verified
Miscellaneous > Skip Intro defaults Off, persists in configuration, and selects the authenticated direct P69.EXE startup on the next launch. Both GCC and Clang incremental release builds pass the control, menu layout (554 layouts), title and new setting tests. Both SDL integration tests passed the legacy default, F12 toggle, restart with crawl retained, F12 toggle off and original startup restored. See r93_* logs. No matching-C promotions.

## OpenGL performance limitations (source inspection)
- `new/renderer_sdl.h:renderer_create` selects an SDL OpenGL/OpenGL ES presentation context. This does not prove GPU primitive execution. `src/frontend.c:frontend_play` still selects Hardware when `glp_start` fails and logs CPU primitive fallback.
- `new/gl_primitives.c:glp_start` requires desktop GL >=4.3. The native triangle path rejects bounding rectangles smaller than 4096 pixels (`glp_eligible`) and excludes other unsafe cases. `new/gl_gpu_bridge.h:native_gl_prepare` excludes high/full enhanced surfaces from native compute; they have separate conditional compute paths.
- `new/gl_primitives.c:submit` synchronizes input VRAM, dispatches compute, uses a blocking `glGetBufferSubData` through `glp_readback`, then copies results to authoritative CPU VRAM. First-use parity requires CPU rasterization too. `new/gl_high.inc` has similar blocking readback for enhanced surfaces.
- `src/frontend.c` extracts the display into CPU `frame` via `gpu_window_frame` and uploads it via `SDL_UpdateTexture` every displayed frame. Thus compute acceleration is not an end-to-end GPU-resident renderer. There is also explicit frontend pacing, but no assertion that this explains the user's observation.
- Physical GPU not exposed in this environment (/dev/dri absent). No user-hardware profile or GPU utilization measurement was performed. These are confirmed architectural limitations, not a measured attribution of all performance loss.

## Required next renderer architecture
Maintain GPU-resident VRAM and enhanced render surfaces; submit ordered GP0 primitive batches on the device with texture/CLUT, mask, blending, copy and feedback semantics; synchronize CPU-visible guest reads, save-state boundaries and genuine CPU fallback dependencies; present from device textures without an ordinary per-frame CPU round trip. Track executed CPU and GPU primitive counts, transfers, fallback reasons and GPU timing. Validate native and enhanced pixels against the Software oracle and measure in an active campaign on a physical GPU. Do not remove frame pacing or lower fidelity as a substitute. This is outstanding development, not implemented in R93.

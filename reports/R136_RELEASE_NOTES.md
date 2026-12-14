# R136 — Extreme-pitch camera-space room submission

Optional path, only when True 3D, Full Vertical Look and Window-Resolution 3D are active and the original camera pitch is outside +/-340. Defaults remain Off for True 3D and Full Vertical Look. Hardware acceleration defaults are unchanged.

- Six original yaw-space tile rejection sites are bypassed in this mode. Original room traversal, wall selection, ceiling/sky material decisions, texture selection and original ordering-table chain remain in use.
- Guarded direct submission at the original flat and textured room entry points uses the original GTE Q12 rotation and translation, original room vertices, UV endpoints and fog colors. Homogeneous coordinates are carried in authenticated packet metadata. Camera-space near-plane and four viewport-plane clipping occurs before perspective division, avoiding saturated PS1 screen coordinates and the original minimum positive depth threshold. Room triangles use subpixel and perspective-correct rasterization even if those individual enhancements are off.
- Both native and enhanced surfaces receive the optional room geometry. Opaque tagged geometry can use the existing depth renderer; semitransparent texture packets retain the original ordered STP blending path. Native VRAM is not claimed to match retail at extended pitches. Packet budget/metadata/range failures retain the original path. No changes to retail targeting or physics.
- GCC and Clang incremental game builds succeeded using the retained generated bootstrap and authenticated source tree. Actual runtime-entry/OT/DMA test: +/-90-degree synthetic camera, near depth 64 with focal 256, all-negative yaw depth, crossing camera plane and entirely behind camera. Eight scene pairs per compiler, full 960x720 framebuffer and full native VRAM comparison between software and Mesa llvmpipe OpenGL paths. Disabled and +/-340 boundary gating tested. Existing R135 depth and Full Vertical Look tests passed under both compilers. No physical GPU or complete in-game extreme-pitch verification; flat path and individual branch bypasses were not separately exercised by the scene test.
- Not a complete room visibility rewrite. Upstream room discovery/grid bounds, original face selection, sky, models, sprites, clipping outside these room calls and depth ordering of semi-enabled surfaces may still need work. Room replacement uses approximate guest instruction charging, not a cycle-equivalent execution path. No claim of new matching C or FPS improvement. Private development checkpoint; existing rights/provenance notices apply.

Reproduce (replace gcc with clang for second compiler):
```
make -o build/bootstrap/boot_aot.c CC=gcc BUILD=build/gcc binary build/gcc/test_r136_full_room build/gcc/test_r135_true3d build/gcc/test_r135_full_look
xvfb-run -a env LIBGL_ALWAYS_SOFTWARE=1 build/gcc/test_r136_full_room
xvfb-run -a env LIBGL_ALWAYS_SOFTWARE=1 build/gcc/test_r135_true3d
build/gcc/test_r135_full_look
```

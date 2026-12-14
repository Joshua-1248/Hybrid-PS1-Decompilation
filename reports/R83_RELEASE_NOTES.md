# Hybrid PC R83 — Textured room near-plane recovery

Baseline: R82. The original JP 5.877 textured-room leaf (0x80032610)
reserves a GT4 packet then tests GTE FLAG bit 18 (depth saturation) at
0x80032bd4 and 0x80032d50. The common rejection at 0x80032d58 rewinds the
primitive allocator instead of linking the packet. The previous host
rasterizer recovery cannot see those rejected polygons.

With Geometry Crack Fix enabled, an explicitly scoped host recovery at this
branch validates the original packet reservation and RAM addresses, then
reconstructs camera-space coordinates using the current GTE transform.
It requires at least one vertex behind the camera and at least one in
front of the chosen near plane (floor(H/2)+1), bounds transformed coordinates,
and reuses the already reserved 52-byte GT4 packet. Homogeneous vertex
metadata accompanies four degenerate zero screen coordinates, ensuring
missing/stale metadata or an option toggle does not draw the recovered
geometry. It does not alter GTE registers or change the original AOT sources.
Each original GT4 triangle is clipped at the positive near plane and bounded
screen guard, with interpolated UV and color before projection; it is then
rasterized via the existing crack-fix paths, recovering opaque texels only.
All-behind, ordinary all-front and unrelated rejection paths remain original.
No increase in guest packet allocation, machine-state structure or snapshot
format. Clipped geometry, UV interpolation and depth-cue reconstruction are
optional host enhancements, not claims of byte-identical original rendering.

79 controlled original-emitter cases per compiler cover first-three and
fourth-vertex rejection, one/two/three behind-camera vertices, all-front and
all-behind controls, ordinary/micro AOT, native/640x480 True Color surfaces,
opaque, fully blended and zero texels, mixed opaque/blended textures, bounded
visible samples, missing header or vertex tag, and disabling the option
between emission and DMA. GCC and Clang logs are identical. A representative
crossing fixture produces 0/0 pixels with fix OFF and 9,839 native / 39,126
high-resolution nonzero pixels with fix ON. This is an original guest routine
with controlled inputs, not a direct rerun of R82's executable or the exact
campaign room. Actual campaign camera, physical GPU, model near-plane
rejection, other primitive emitters and full Quickload replay remain untested.

Parallel decompilation: original projected flat-marker function 0x8002fa1c
(364 bytes) is staged separately. 1,024 original-AOT comparisons per compiler
pass (289 emitted, 735 rejected), including full RAM, GTE and v0 checks.
Staged semantic C now 1,808 bytes; historical verified matching-C progress
unchanged at 229,424/458,788 bytes. The historical compiler/source matching
workflow has not been recovered, so this draft is not promoted or linked.

All 15 selected prior rendering and semantic C regression suites pass on
both compilers. Both executables freshly relinked after compiling changed
runtime/GPU source and dependencies, using the retained original generated
AOT objects. This is an incremental build, not a clean full regeneration.
Inherited nonfatal test-formatting warnings are retained in logs. The private
Japanese executable's SHA-256 was verified against the project authority;
no retail game files, build caches or historical compiler binaries included.

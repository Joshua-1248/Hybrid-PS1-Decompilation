# R137 — World-space room-grid preservation

## Root cause and changes

- Retail camera setup 8002f7f4 creates full view matrix 801014c8 and yaw-only matrix 80101838. Room grid setup 80030670 loads the full matrix, and the corner loop at 800306c0 applies MVMVA to camera-relative X/0/Z, retaining X and Z but discarding Y. At +/-90-degree pitch this removes an entire horizontal axis. The original later setup at 800307a0 loads the pitch-only matrix. R136's clipping occurred after the grid had already collapsed.
- Guarded R137 runtime route at 80030670 loads the existing retail yaw-only matrix instead. The remaining original corner loop, pitch setup, room grid subdivision, surface selection and materials stay in place. The hook works regardless of native/AOT execution choice. Both True 3D and Full Vertical Look plus Window-Resolution 3D, pitch outside +/-340, and the existing execution guards are required. Original mode and pitch inside +/-340 retain the original grid and selection. A visible transition at the threshold is possible.
- Room-list entry 80065bfc: replaces the horizontal wedge with conservative full-view bounds testing; preserves current-room exception, input PVS and distance classification. Invalid/uninitialized view does not cause a rejection. This is not an independent room traversal engine.
- Enhanced GPU room depth: semi-enabled textured room packets participate in depth testing. Only opaque texels write depth; actually blended texels retain ordered blending and do not write depth. State-only GP0 E1-E5 updates preserve the depth epoch in the combined optional mode. No claim of order-independent transparency or depth coverage for all models/sprites. CPU fallback does not implement full enhanced depth parity.
- Defaults unchanged: True 3D Off; Full Vertical Look Off; normal hardware acceleration and GPU resident operations On.

## Verification

Clean GCC and Clang builds from locally authenticated Japanese retail inputs, then rebuild/relink final changes. Input main EXE SHA-256: 968f3ed561728c4212b44a3593fcf4d5331f9858a6a482e78ba8581bb5b32401. No raw input or generated build directory in this release.

Both compilers passed `test_r137_room_visibility`: 32 grid cases (pitch +/-512 and +/-1024, yaw 0 and quarter-turn, enhanced path on/off, AOT and native dispatch); disabled path reproduces zero horizontal depth at +/-90; enabled path retains both horizontal axes and restores the original pitch matrix. The 16 active cases also pass actual grid output to the R136 room packet, OT/DMA and renderer, checking the center pixel. The matrix fixtures are synthetic Q12 matrices, based on the authenticated original matrix construction, not a full retail room load. 20 room-list route cases and 24 GPU depth scenes per compiler cover visibility, draw ordering, transparent/opaque/blended texels, and state commands.

Both compilers also passed R136 full-room CPU/GL comparisons, R135 True 3D and pitch controls/settings, R132 default paired dispatch and opt-out, and R134 full VRAM copy matrix plus existing mixed 2D tests (`test_r131_resident_2d`). The latter isolated test shim now declares the optional modifier global to link against production GPU code.

Test commands (repeat with CC=clang and BUILD=build/clang):
```
make -o build/bootstrap/boot_aot.c CC=gcc BUILD=build/gcc binary build/gcc/test_r137_room_visibility build/gcc/test_r136_full_room build/gcc/test_r135_true3d build/gcc/test_r135_full_look build/gcc/test_r132_pair_defaults test-r131-video
SDL_VIDEODRIVER=offscreen LIBGL_ALWAYS_SOFTWARE=1 build/gcc/test_r137_room_visibility
```
Run other listed tests with the same SDL/GL environment. Logs in `reports/R137_video/`.

## Limits

Controlled actual original-block and GPU packet tests, not a live reproduction of the user's screenshot. Physical GPU, gameplay FPS, original room discovery and real level geometry at all pitches remain unverified. Other original wall/height/sky/model/sprite visibility limits may remain. No new byte-matching C progress claimed. Compiler warnings from existing source remain. Private checkpoint; existing rights notices apply.

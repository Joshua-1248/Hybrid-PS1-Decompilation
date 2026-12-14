# Source provenance — R111 development checkpoint

This document supplements, rather than replaces, existing THIRD_PARTY_NOTICES.md, source notices, historical reports, and original game credits.

| Material | Origin | R105 action |
| --- | --- | --- |
| Native DMA final-region planner, longer-run admission, CPU audit counters and tests | Independently written host changes in `new/gl_resident_plan.h`, `new/raster_audit.h`, `new/gl_dma_batch.h`, `new/gl_primitives.*`, `src/gpu.c`, `src/frontend.c`, `tests/test_r105_resident_dma.c` | New; uses the existing Hybrid compute shader and host interfaces. No DuckStation source copied. |
| DuckStation hardware renderer | User-provided `duckstation-master.zip`, top-level LICENSE identifies CC BY-NC-ND 4.0; upstream https://github.com/stenzek/duckstation | Architectural reference only for R105. No archive, source files, adapted implementation or assets imported. Existing R65 and R71 notices are preserved. |
| SPU Gaussian table | Prior R71 `new/spu_gaussian.h`; 512 hardware interpolation coefficients transcribed from DuckStation per prior notice | Unchanged; explicitly flagged for independent provenance and rights review before public distribution. Consider independently validating against hardware data or a suitably licensed source. |
| SPU envelope/volume and MDEC | Prior project code, cross-checked against DuckStation and published PSX-SPX hardware documentation per source comments and notices | Unchanged; historical provenance should be reviewed rather than presumed cleared. |
| Original Hybrid executable, layout, matching/reconstructed game code, generated native AOT and bootstrap | Original commercial PlayStation game and project reconstruction; authenticated user-supplied Japanese retail executables used locally | No raw retail executable or private generated AOT build tree bundled; compiled development executables contain translated game logic. Rights for distributing those binaries and game-derived C require review. |
| SDL2, libcrypto, OpenGL | Existing runtime system dependencies and ABI declarations | Unchanged; no new runtime library or vendor drivers included. Prior notices apply. |

See https://creativecommons.org/licenses/by-nc-nd/4.0/ for the referenced DuckStation license. Upstream dependency licenses may differ; review actual files if any component is proposed for reuse. Attribution is not a grant of rights and this checkpoint does not establish legal clearance.

## R106 additions

The corrected-batch gates, ordered GPU working-region overlay shader and validation, optional clear API declaration, diagnostics and integration fixtures were independently implemented using the existing Hybrid compute shaders and OpenGL interfaces. Changed files: `new/gl_high.inc`, `new/gl_high_pair.inc`, `new/gl_high_dma_pair.h`, `new/gl_high_pair_bridge.h`, `new/gl_primitives.c`, `new/gl_primitives.h`, `src/main.c`, `Makefile`, and `tests/test_r106_corrected_batch.c`. No DuckStation renderer source, assets, SDK or additional library copied or incorporated. The R105 attribution and unresolved historical licensing obligations above remain in effect. The Khronos OpenGL API specification is the relevant technical reference for buffer clearing, SSBO visibility and compute dispatch. No rights to original game material are asserted.

## R107 additions

Independently written experimental native-mirror batch routing in `new/gl_gpu_bridge.h` and `new/gl_high_dma_pair.h`, audit counters in `new/raster_audit.h` and `src/frontend.c`, revision/build changes in `src/main.c` and `Makefile`, and local fixture changes in `tests/test_r106_corrected_batch.c` and `tests/test_r107_native_mirror.c`. Reuses the project's own native and enhanced compute implementations and existing GP0 fixtures. No external renderer source, shader, assets or new dependencies imported. Historical rights questions remain unresolved.

## R108 additions

Independently authored persistent enhanced GL surfaces, dirty-band coherency, GPU block/copy/fill, exact wider edges, existing geometry repair policy translation and direct presentation in `new/gl_surface.*`, with integration in `new/gl_primitives.c`, `new/gl_high.inc`, `new/gl_high_bridge.h`, `new/qs_gpu.h`, `src/gpu.c`, `src/frontend.c`, `src/main.c`, `src/gpu_window.h`, `Makefile` and the R108 test fixtures. Reuses the project's existing color and texture shader arithmetic and original host interfaces. The supplied DuckStation, PSXRecomp, PsyCross, PsyZ, PsyDoom and REDRIVER2 archives are architectural references only; no code or assets from them were imported in R108. Their individual licenses and component provenance must be checked before any future code reuse. Original game executable and disc assets are private testing inputs only, excluded from this package along with captured screenshots, quicksaves and generated build files. Prior unresolved legal/provenance gates remain open.

## R109 additions
Independently authored exact native texture-word comparison and ordered tile submission using the existing Hybrid shader arithmetic in `new/gl_surface.inc`, `new/gl_surface.h`, `new/gl_primitives.c`. Shared integer row coverage solver in `new/raster_span.h` consolidates the project's existing scanline inequality calculation, used by `src/gpu.c`. Test fixtures `tests/test_r109_span.c`, `tests/test_r109_texture_cache.c` and updated retail test instrumentation are original host test code. No third-party source or assets were imported; credits and previous unresolved licensing gates remain in force.

## R110 additions
Independently authored DMA-scoped OpenGL state reuse and resident shader destination-read/interpolation optimization in `new/gl_surface.inc`, `new/gl_surface.h`, integrated in `src/gpu.c`, with diagnostics in `src/frontend.c`, revision strings in `src/main.c`, and original `tests/test_r110_dma_scope.c` fixtures and Makefile target. Uses the project's own shaders and existing OpenGL ABI. No third-party renderer or shader source imported. All earlier acknowledgments and rights review requirements remain in effect.

## R111 additions
Independently authored DMA-local tile equality proofs in `new/gl_surface.inc` and `new/gl_surface.h`, conservative native write invalidation hooks in `src/gpu.c`, diagnostic output in `src/frontend.c`, tests in `tests/test_r111_texture_scope.c` and retail test instrumentation, build target and revision strings. Uses existing Hybrid native VRAM and shader interfaces. No additional external source, libraries or assets incorporated. Prior credits and unresolved distribution and SPU table rights gates remain in effect.

## R112 additions
Independently authored rectangle hazard checks, private-program uniform value caching and optional disjoint-Z compute consolidation in `new/gl_surface.inc` and `new/gl_surface.h`; native precision mirror specialization in `src/gpu.c`; existing retail fixture instrumentation in `tests/test_r108_retail_surface.c`; diagnostics in `src/frontend.c` and revision strings in `src/main.c`. Uses existing Hybrid shader/color arithmetic and documented OpenGL SSBO interfaces. No newly incorporated third-party renderer code, shaders, dependencies or original retail assets. All prior credits and unresolved rights gates retained.

## R113 additions
Independently authored exact native-grid GPU polygon transactions and bounded gather/validated readback in `new/gl_surface.inc` and `new/gl_surface.h`, native transaction and ordered CPU recovery logic in `src/gpu.c`, explicit synchronization in `src/gpu_window.h`, `src/frontend.c`, `src/main.c`, `src/machine.c`, `new/quicksave.c`, and shared color optimizations in `new/visual_shading.h`. Original host fixtures `tests/test_r113_native_run.c` and retail instrumentation in `tests/test_r108_retail_surface.c`. Reuses the project's own existing shader arithmetic and GPU interfaces. No third-party renderer code, assets or dependencies newly incorporated; prior notices, credits and unresolved rights gates retained.

## R114 additions

Independently authored native/enhanced 2D dispatch in `new/gl_surface.inc`, new declarations in `new/gl_surface.h`, common CPU replay and packet routing in `src/gpu.c`, test instrumentation and new mixed fixtures in `tests/test_r108_retail_surface.c` and `tests/test_r114_native_2d.c`, Makefile target and revision strings. Uses existing project texture, blend and mask equations and OpenGL SSBO interfaces. No external renderer or shader source imported. Existing credits and unresolved rights review remain in effect.

## R115 additions
Independently authored paired dispatch, packed workgroup scheduler, contiguous native-band uploads, bounded replay capacity and capacity regression fixture. The paired program assembles the project's existing native and enhanced shaders with isolated names and independent sample coordinates; no external renderer code imported. See R115 release notes and validation logs.

### R116
Independently authored native geometry block adapters in `new/native_geometry_blocks.c` and `.h`, based on this project's staged renderer reconstructions and authenticated Japanese retail instruction semantics. Shared runtime memory/GTE services and projection metadata retained. Tests derive fixtures from the project's own prior test suite. No external source or assets imported. Prior rights and credits requirements remain in force.

### R117
Independently authored structured textured room child-quad adapters in `new/native_geometry_blocks.c` and `.h`, based on authenticated Japanese instruction semantics and this project's `decomp_drafts/room_subdivision_shared.h`. Existing memory hooks, guest scheduling and vertex metadata retained; fixtures derived from project-owned prior test harness. No new third-party code, assets or dependencies incorporated. Prior rights and credits requirements remain in force.

### R118
Independently authored flat room child construction and flat-lit model packet adapters in `new/native_geometry_blocks.c` and `.h`, using authenticated Japanese retail instruction semantics and the existing staged flat subdivision/model renderer. Reuses the R117 aligned copy and signed midpoint helpers and the shared GTE/guest memory services. Exact original write sites preserve model packet provenance and vertex tags. New fixture code is adapted from the project's existing tests; no third-party renderer code, original retail files or dependencies added. Existing credits and unresolved distribution rights review remain in force.

### R119
Independently authored structured Gouraud packet adapter and shared per-vertex normal staging/GTE lighting in `new/native_geometry_blocks.c` and `.h`, based on the project's own staged model reconstruction and authenticated Japanese original instructions. Packet store site tables preserve original metadata hooks, not imported renderer code. Dispatcher integration, diagnostics and tests derive from the existing project. No external renderer source, original retail assets or third-party dependencies newly incorporated. Prior credits, notices and outstanding rights review remain in force.

### R120
Independently authored guarded native model traversal adapters and fixture extensions derived from the project’s existing staged model renderer, authenticated Japanese retail instruction semantics and retained generated reference. No external renderer code, dependencies or raw retail assets added. Retain existing copyright notices, credits and unresolved rights review.

### R121
Independently authored guarded native model setup and epilogue blocks derived from the project's staged model renderer and authenticated Japanese retail instruction semantics. Matrix, depth/detail, frame-list, and stack operations share original runtime services; original PC-specific distance and fog hooks retained. Existing transform/projection/Gouraud adapters extended to valid scratchpad stacks, with disjoint-range guards. Tests adapted from earlier project harnesses. No external renderer source, original retail files or new dependencies imported. Existing credits and unresolved rights review remain in force.

### R122
Independently authored guarded room tile/strip and traversal adapters in `new/native_room_blocks.inc`, derived from the project’s staged R103 room renderer and authenticated Japanese original instructions. Original guest memory services and scheduler boundaries retained. New fixtures derive from existing test conventions. No external renderer code, raw retail assets or dependencies added. Existing credits, notices and rights review remain in force.

### R123
Independently authored guarded room texture-selection and fixed-point geometry-grid setup adapters in `new/native_room_grid.inc`, based on this project’s staged R103 room reconstruction and retained generated Japanese instruction reference. The retail replay established the GP-relative texture-pointer alias; both aliased and non-aliased descriptors are tested. Shared runtime memory/GTE services and original branch/store sites retained. No external renderer code, new dependencies, or raw retail assets incorporated. Existing credits and rights review remain in force.

### R124
Independently authored guarded room lighting, visibility, stable entity distance sorting, previously visited surface and room completion adapters in `new/native_room_lighting.inc`, based on the project's staged R101/R103 room reconstruction and retained generated Japanese instruction semantics. Original store sites, GTE operations, scheduling boundaries, delayed-load behavior and ordering-table updates are preserved. Tests derive from existing project harnesses. The runtime dispatcher permits only the two explicitly verified delayed-load register/PC pairs; all others retain the original path. No external renderer code, new dependencies, or raw retail assets incorporated. Existing credits and rights review remain in force.

### R125
Independently authored guarded surface and wall-grid adapters in `new/native_room_surfaces.inc` and `new/native_room_wall_grid.inc`, derived from the project’s R103 reconstruction and retained generated Japanese instruction semantics. Original store sites, guest timing and memory services retained. Regression fixtures adapted from project test harnesses. No external renderer code, new dependency, or raw retail asset incorporated. Existing notices, credits and unresolved rights review retained.

### R126
Independently authored remaining ordinary wall-rendering adapters in `new/native_room_finish.inc`, based on the project’s retained authenticated Japanese instruction semantics. The two explicitly supported delayed-load handoffs retain original register behavior. Arithmetic traps deliberately remain on the original path. GTE optimizations in `src/gte.c` modify existing project code, retaining its PSX-SPX acknowledgment and original integer behavior; `tests/reference/gte_r125.c` is a verbatim test-only copy of the prior project implementation, compiled with renamed symbols and never linked into production. No external renderer code, retail assets or new dependency incorporated. Existing provenance and unresolved rights review retained.

### R127
Independently authored constant-row GTE projection, zero-translation lighting and interpolation changes in `src/gte.c`, retaining the existing PSX-SPX acknowledgment and original integer/flag behavior. Indexed room routing in `new/native_room_route.inc` is derived exclusively from the six existing R126 adapter PC-to-index switches. Their guards, counters and underlying code remain unchanged. `tests/reference/gte_r126.c` is the verbatim R126 GTE implementation, compiled under renamed symbols only for differential testing. No external source, assets or dependencies incorporated; prior credits and public-release rights review remain in force.

### R128
Independently authored direct ordinary-memory routing and fixed-width little-endian accesses in `src/runtime.c`, based exclusively on the project’s existing R127 memory mapping and device interface. GTE arithmetic and channel specialization modify existing project code and retain its PSX-SPX acknowledgment. Test-only verbatim R127 runtime/GTE sources in `tests/reference/` are not production dependencies; the test padding normalization follows existing project practice. No external source, retail assets or dependencies added. Prior licensing, notices, credits and unresolved rights review retained.

### R129
Independently authored dispatcher, device-clock and immutable-range guard optimizations based solely on existing project code and the existing authenticated Japanese layout. The test-only prior generated code-range guard is retained under `tests/reference/code_ranges_r128.c`; no translated instruction bodies or external code were imported. Existing notices and unresolved rights review remain in force.

### R130
Independently authored host-only runtime hook routing, indexed routing generator for the existing project-derived optimized instruction blocks, guarded signed division and local tests. Existing original instruction block bodies unchanged. `tests/reference/micro_route_r129.c` retains only the prior project-generated entry-address routing switch for test stubs. No new external code, SDK, assets or dependencies. Existing original-game/AOT distribution and SPU Gaussian table provenance obligations remain outstanding.

### R131
Independently authored extension of existing native GPU transaction, line and VRAM row-copy code in `src/gpu.c` and `new/gl_surface.inc`. Uses existing shader arithmetic and local regression fixture conventions. No external renderer code or new dependency. Original game executables used privately only to regenerate authenticated AOT builds; raw retail inputs excluded. Existing credits, notices and unresolved distribution rights review retained.

### R132
Host-only default selection changes and independent default/opt-out regression fixtures derived from existing local R131 code. No new external code, game assets or dependencies.

### R133
Independently authored sparse gather shader/host packing and wrapped clear partitioning based on existing local GPU renderer and software oracle. Existing regression fixture extended; no external code or new dependencies.

### R134
Independently authored ordered combined-grid copy shader, wrap-aware band preparation and conservative bounds, based only on the existing `native_copy_rows`, `visual_rows.h` and GPU copy path. The independent test oracle implements the same ascending row snapshot semantics. No external source or dependencies added.

### R135
Host-only enhanced depth and visibility boundaries use existing linked projection tags and native/visual GPU surfaces. Pitch limits use original pad-clamp instruction sites guarded by opcode checks in `tools/generate.py`, with existing manual pitch and menu pathways. No new external code or dependencies. Historical byte-matching metrics unchanged.

### R136
Independently authored host-only room submission and homogeneous clipping using existing original callsite mappings, GTE state and packet metadata. No external source or dependencies; historical matching-C totals unchanged.

### R137

Independent host changes in `new/geometry_full_room.h`, `src/gpu.c`, `new/gl_surface.inc`, `new/geometry_near_raster.h`, test sources and build wiring. The original authenticated Japanese executable's matrix construction at 8002f7f4 and room setup at 80030670/800307a0 are the source of the yaw-only substitution; the original room list at 80065bfc is the source of the guarded full-view visibility route. No additional external renderer code or dependencies. No new matching C promotion claimed. Existing provenance and distribution limitations remain.

## R138 additions

Independently authored host enhancements and controlled regression fixtures based on authenticated original writer, matrix and collision-call boundaries. Changed source: `src/main.c`, `src/pc_options.h`, `src/runtime.c`, `src/gpu.c`, `src/gte.c`, `new/geometry_ecd_tags.h`, `new/runtime_hook_route.h`, `new/vertical_attacks.h`, `new/micro_ops.h`, `new/geometry_projection.h`, `new/geometry_model_cull.h`, `new/geometry_near_raster.h`, `new/native_geometry_blocks.c`, `new/geometry_full_room.h`, `new/model_packet_bridge.h`, Makefile and new R138 tests. No imported third-party implementation or retail assets. Existing provenance and rights caveats apply.

## R139 additions

Independent host-only code based on authenticated Japanese retail pickup state, room pickup scan, mine deployment, countdown, and attack instruction sites. See new/inventory_cheats.h, new/vertical_attacks.h, src/runtime.c, src/pc_menu.c, src/controls.c, src/frontend.c, src/pc_options.h and tests/test_r139_gameplay.c. No external implementation added. No matching-C promotion claimed.


## R140
PC-only full-look vertical collision adapters recovered and extended in `new/vertical_collision.h`, `new/vertical_attacks.h`, and `src/runtime.c`; original Japanese EXE used locally for verification, not bundled. See `reports/R140_RELEASE_NOTES.md`. No new matching-C claims.


## R141 checkpoint
PC-only runtime/menu/attack corrections and original-EXE-based fixture tests; see `reports/R141_RELEASE_NOTES.md` and `reports/R141_fixes/`. No new byte-matching C promotion; authenticated original game executable used locally but excluded. Current GCC/Clang binaries incrementally relinked; retained prior source provenance and licensing. No full retail campaign verification or public redistribution clearance claimed.


R142: independently written host quickload, GPU snapshot lifecycle and fractional UV interpolation changes with local synthetic tests. No imported code or new external assets. Existing notices remain applicable.

## R143 additions
Independently written host-side ECD billboard geometry and clipping changes in `new/geometry_ecd_tags.h`, `src/gpu.c` and the two `tests/test_r143_billboard*.c` fixtures. Uses the existing game packet metadata and standard C math library; no imported third-party implementation.

## R144 additions
Bounded scratchpad stack validation in `new/geometry_ecd_tags.h`; retail ECD dispatcher fixtures in `tests/test_r144_ecd_dispatch_billboard.c` and updated R143 tests. No new matching-C claim.

## R145 additions
Independently implemented host ECD sprite projection policy in `new/geometry_ecd_tags.h` and updated/new tests. No imported third-party code or matching-C promotion.


## R146 checkpoint
Independent host-side ECD projection correction in `new/geometry_ecd_tags.h` and tests, with retained authenticated original Japanese executable and AOT build objects used locally. No new matching-C promotion. See `reports/R146_RELEASE_NOTES.md`.

## R147 checkpoint
Independent host-side changes to `new/gl_surface.inc`, revision label and regression fixture. Original R146 sprite code retained unchanged; retained generated AOT objects used locally. See `reports/R147_RELEASE_NOTES.md`.

## R148 — Close-range blended effects

Independently authored host shader and DMA scope changes in `new/gl_surface.inc`; new `tests/test_r148_close_effects.c`. No imported source or new external dependencies, no changes to original game logic or historical matching-C accounting. Earlier rights and provenance review requirements remain unchanged. Both Linux binaries incrementally rebuilt; physical GPU FPS and complete gameplay not verified.


## R149 — Sustained rapid-fire effects

Independently authored resident shader optimization in `new/gl_surface.inc`, focused DMA regression `tests/test_r149_rapid_effects.c`, R148 fixture include guard and Makefile target, revision identifier in `src/main.c`. No external source added or retail logic changed. See `reports/R149_RELEASE_NOTES.md` for test results, retained generated objects and measurement limitations.


## R150 — Compact OpenGL dispatch grids

Independently authored host launch planner in `new/gl_dispatch_grid.h` and `new/gl_surface.inc`, new DMA fixture `tests/test_r150_dispatch_grid.c`, R149 test include guard, Makefile and revision label. No external code, retail assets or new dependencies imported. Prior rights review remains unresolved. Both development executables incrementally rebuilt; see `reports/R150_RELEASE_NOTES.md`.


## R151 — Shared geometry and GTE optimization

Independently authored host clipping and RTPT reuse in `new/geometry_clip_planes.h`, `new/geometry_near_raster.h`, `src/gpu.c`, `src/gte.c`; exact prior host GTE retained only as a test reference. New differential tests, Makefile targets and revision label. No external code or assets imported; existing rights review remains applicable. See `reports/R151_RELEASE_NOTES.md`.


## R152 — Compact GPU coverage and model depth consistency

Independently authored host tile planner and shader dispatch changes in `new/gl_tile_plan.h`, `new/gl_surface.inc`, and per-texel model depth policy in `src/gpu.c`. New tests, Makefile targets and revision identifier. No new imported source, retail assets or dependencies. Retained generated objects used for incremental executable builds. Prior rights review remains applicable. See `reports/R152_RELEASE_NOTES.md`.


## R153 — Packed GPU tile coverage and exact geometry-plan reuse

Independently authored host rendering changes in `new/gl_tile_plan.h`, `new/gl_surface.inc` and `new/gl_surface.h`, tests and Makefile targets, and revision banner in `src/main.c`. R152 tile planner retained solely as an exact test reference. Existing generated objects retained for incremental builds. No new imported source, retail assets or dependencies. Prior rights review remains applicable. See `reports/R153_RELEASE_NOTES.md`.

## R154 — Dense GPU coverage tables

Independently authored host changes in `new/gl_tile_plan.h`, `new/gl_surface.inc`, tests and Makefile targets, and revision banner in `src/main.c`. No new imported source, dependencies or retail assets. Retained generated build objects used for incremental relinking. Prior rights review remains applicable. See `reports/R154_RELEASE_NOTES.md`.


## R155 — Shared GTE projection and lighting optimization

Independently authored optimizations in `src/gte.c`; retained R154 GTE solely as a differential reference, new test and Makefile target, updated revision banner. No imported code, retail assets or additional dependencies. Existing generated objects retained for incremental relinking. Prior rights review remains applicable. See `reports/R155_RELEASE_NOTES.md`.


## R156 — Shared GTE arithmetic and GPU tile-edge preparation

Independently authored changes in `src/gte.c` and `new/gl_tile_plan.h`, exact R155 test references, tests and Makefile targets, and revision banner. No new imported code, retail assets or dependencies. Retained generated objects used for incremental relinking. Prior distribution-rights review remains applicable. See `reports/R156_RELEASE_NOTES.md`.

## R157 — Direct dense GPU coverage and incremental uniform uploads

Independently authored changes in `new/gl_surface.inc`, `new/gl_tile_plan.h`, `new/gl_uniform_delta.h`, exact R156 planner reference, tests, Makefile and revision banner. No new imported code, retail assets or dependencies. Both binaries incrementally relinked. See `reports/R157_RELEASE_NOTES.md`. Prior distribution-rights review remains applicable.


## R158
New independent host code in `new/gl_native_gather.h`, `new/gl_surface.inc`, `new/inventory_cheats.h`, `new/runtime_hook_route.h` and the accompanying tests. Original Japanese retail used locally as reference. No new external code or assets imported; previous rights restrictions remain in effect.

## R159

Ordered paired batch architecture and tests originate from the supplied Claude-assisted GL01 branch based on R158. Surface-lifetime, tile-admission and deferred-failure fixes and additional integration tests are project-authored host code. See the development note and R159 reports. No change to original-game source reconstruction accounting.

## R160

Project-authored extension of the credited Claude GL01/R159 ordered GPU architecture to authenticated enhanced depth jobs, compact coverage shader compatibility, and profile diagnostics in `new/gl_surface.inc`, `new/gl_primitives.c`, `new/performance_capture.h`, `src/frontend.c` and associated tests. The R159 diagnostic instrumentation is retained and extended. No external shader source imported, no matching-C promotions. See `reports/R160_RELEASE_NOTES.md`.

## R161

Project-authored private per-lane destination accumulation and sparse job-mask iteration in `new/gl_surface.inc`, built on the credited Claude GL01/R159 and R160 batch architecture; profiler counters and differential tests. No imported shader source or new matching C promotions. See `reports/R161_RELEASE_NOTES.md`.

## R162

Project-authored host submission change in `new/gl_surface.inc`, on the existing credited ordered-batch architecture. Direct GL regression, version labels and build target updated. No matching C promotions or imported shader sources. See `reports/R162_RELEASE_NOTES.md`.

## R164

Independently authored host native gather shader and unpack/validation in `new/gl_surface.inc`, direct GL regression `tests/test_r164_packed_gather.c`, optional native packing A/B mode in the existing R162 test. No imported shader sources or matching C promotions.

## R165

Project-authored native copy source residency in `new/gl_surface.inc`, independent test in `tests/test_r165_copy_source.c`, build and version labels. No matching C promotions or new third-party source.


R166 extends the independently authored host copy upload planner and shared full-band fill helper in `new/gl_surface.inc`, with regression `tests/test_r166_copy_overwrite.c`. The test uses the R165 CPU row oracle; no external source or assets imported.

R167 extends the independently authored host enhanced-surface transfer planner in `new/gl_surface.inc`, sharing R163 scratch and span planning; regression `tests/test_r167_upload.c` uses the existing SDL fixture and actual GL upload instrumentation. No external source or assets imported.

R168 adjusts synchronization in the independently authored shared host renderer `new/gl_surface.inc`; `tests/test_r168_barriers.c` adapts the existing R162 paired A/B fixture. No external source or assets imported.


## R169

Independently authored host palette equality cache in `new/gl_surface.inc`, production fixture adaptation and A/B test in `tests/`, and revision/build metadata. No new third-party source, assets, SDK or dependencies. Prior distribution restrictions and provenance findings remain unchanged.


## R170

Independent host cache extension and synthetic production DMA regression in `new/gl_surface.inc` and `tests/test_r170_clut_multi.c`. No new assets, SDK, dependencies or external source. Existing private development and redistribution restrictions remain unchanged.

## R171

Independently authored host CLUT proof map and synthetic tests in `new/gl_surface.inc` and `tests/`. No new game assets, SDK, external code or dependencies. Existing private development and distribution restrictions remain unchanged.

## R172 checkpoint

Independently authored host uniform cache and synthetic tests; no imported code, shaders or new retail assets. Existing private-development distribution restrictions and provenance review remain. See reports/R172_RELEASE_NOTES.md.


## R173 checkpoint

Independently authored host partial-array uniform location index and synthetic/GL regression tests. No imported code, new shaders, or raw retail assets. Existing private-development distribution restrictions and provenance review remain. See reports/R173_RELEASE_NOTES.md.

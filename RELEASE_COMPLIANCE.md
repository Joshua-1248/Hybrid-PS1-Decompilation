# Public release compliance gate — R108

Status: **private development checkpoint; public release not cleared**.

Completed for this change: retain earlier notices; identify the new host source files; acknowledge technical references; no imported DuckStation renderer code; no additional bundled SDK, driver or runtime library; exclude the supplied retail archives, raw retail executables, disc assets and private generated AOT build tree.

Before publishing:

- Review original game/decompilation rights and rights to distribute the AOT-derived normal and historical reference binaries. Excluding raw ROM/executable files alone does not resolve this.
- Audit all historical source, references, assets, numerical tables and external snippets for exact provenance and licenses. Resolve the earlier R71 DuckStation-sourced SPU Gaussian coefficients and cross-checked device code, not merely add a credit.
- Verify author credits against authoritative records and retain all required notices. Confirm any project license applies only to material its authors have authority to license; do not assign a blanket license to uncertain legacy sources.
- Confirm no unauthorized retail data, copyrighted BIOS material, generated code or other restricted assets in the intended public archive. Review each dependency and redistribution mode, and obtain appropriate legal advice/permission if necessary.

R106 is not a legal determination. This gate must remain open until reviewed.

R106 adds independently authored host rendering changes and tests only, retains prior notices, and does not resolve the previously documented SPU coefficient table or game-code distribution rights. The new package is a private development checkpoint.

R107 is a private experimental checkpoint; it adds independently authored host routing and diagnostics with no new third-party code. Existing credits and all historical review requirements remain in effect.

R108 independently implements a new GPU-owned enhanced surface and direct presentation, retaining all previous notices. No third-party renderer source or original disc content imported. No new bundled runtime dependency. Freshly linked game-derived development binaries still require the existing distribution-rights review. The R71 SPU Gaussian table remains flagged.

R109 is a private development checkpoint. Independently authored host changes and test fixtures only; no newly imported third-party renderer code or retail assets. Previous game-derived distribution and SPU table rights review remains unresolved.

R110 is a private development checkpoint: original host renderer optimizations and test fixtures only, no newly incorporated third-party source, raw retail executable, assets, or generated build tree. Existing distribution-rights and SPU coefficient provenance review remains outstanding.

R111 is a private development checkpoint. The DMA texture proof cache and tests are independently authored host code, using existing project interfaces. Both game-derived development executables were relinked; original retail files, private checkpoint and generated build tree are excluded. All prior notices, credits, and outstanding public distribution rights and SPU coefficient provenance requirements remain in effect.

R112 remains a private development checkpoint. Independently authored host synchronization, submission and mirror optimizations only. Both game-derived development executables were relinked. Raw retail files, private checkpoint, generated build tree and third-party reference archives excluded. Existing source and SPU coefficient provenance review and public distribution rights gate remain unresolved.

R113 remains a private development checkpoint. Native GPU transactions, synchronization, CPU fallback, and new fixtures are independently authored host changes. Game-derived binaries are relinked with retained unchanged AOT objects. Raw retail files, private checkpoints, third-party archives and the generated build tree are excluded. The original-game distribution rights, historical provenance and R71 SPU coefficient review remain unresolved; no legal clearance is claimed.

R114 remains a private development checkpoint. Independently authored host GPU 2D dispatch and regression fixtures only. Game-derived binaries relinked with unchanged retained AOT objects. No raw retail assets, private checkpoints, generated build tree or external reference archives bundled. Original-game distribution rights and historical provenance, including the R71 SPU table, remain unresolved.

R115 is a private development checkpoint. New paired GPU dispatch and native staging code and tests are independently authored; existing notices and rights review requirements remain in effect. Retained original-derived AOT objects are used only to relink the private runtime executables. Retail assets, generated build tree, reference archives and retail checkpoint are excluded. The R71 SPU table provenance and original game distribution permissions remain unresolved.

R118 remains a private development checkpoint. New native geometry adapters and validation fixtures are independently authored based on original-game-derived reconstructions. Both game-derived binaries relinked with retained unchanged generated and runtime objects, excluding retail executable, disc files, private checkpoint and third-party archives. Original-game distribution permissions, historical provenance and R71 SPU coefficient table review remain unresolved; no legal clearance is claimed.

R119 remains a private development checkpoint. The new native geometry adapters and fixtures are independently authored from the original-game-derived reconstruction. Both game-derived executables relinked with retained unchanged AOT/runtime objects; raw retail executables, disc assets, private checkpoint, third-party reference archives and generated build tree excluded. Original-game distribution permissions, historical provenance, and R71 SPU coefficient rights review remain unresolved. No public distribution clearance is claimed.

R120 is a private development checkpoint. The new model traversal code is independently authored from original-game-derived reconstruction; public distribution permission and R71 coefficient provenance remain unresolved. No public-release clearance is claimed.

R121 remains a private development checkpoint. New model adapters and fixtures are independently authored from original-game-derived reconstruction. Both normal executables relinked with retained unchanged generated/runtime objects; raw retail files, private checkpoint, build tree and reference archives excluded. Existing credits and notices retained; game-derived code distribution rights and R71 SPU coefficient provenance remain unresolved. No public distribution clearance claimed.

R122 remains a private development checkpoint. New room adapters and regression fixtures are independently authored from original-game-derived reconstruction. Both normal executables relinked using unchanged retained generated/runtime objects; raw retail files, private checkpoints, generated build tree and third-party reference archives excluded. Existing credits and notices retained. Game-derived code distribution rights and R71 SPU coefficient provenance remain unresolved; no public distribution clearance claimed.

R123 remains a private development checkpoint. New room grid adapters and fixtures are independently authored from original-game-derived reconstruction. Normal GCC and Clang executables relinked with retained unchanged generated/runtime objects. Raw retail files, private checkpoints, generated build tree and third-party archives excluded. Prior credits/notices, game-derived code distribution rights and R71 SPU coefficient provenance review remain unresolved. No public distribution clearance claimed.

R124 remains a private development checkpoint. New room adapters and fixtures are independently authored from original-game-derived reconstruction. GCC and Clang executables relinked using newly compiled modified native/runtime/frontend/main components and retained unchanged objects. Raw retail files, private checkpoints, generated build tree and third-party archives excluded. Prior credits/notices, game-derived code distribution rights and R71 SPU coefficient provenance review remain unresolved. No public distribution clearance claimed.

R125 remains a private development checkpoint. New adapters and tests derive from original-game-derived reconstruction. Normal binaries relinked with retained unchanged objects; raw retail files, private checkpoints, generated build tree and third-party archives excluded. Game-derived distribution rights and R71 SPU coefficient provenance remain unresolved. No public distribution clearance claimed.

R126 remains a private development checkpoint. New room adapters, GTE optimizations and test fixtures derive from existing project work. Both normal executables relinked with newly compiled modified components and retained unchanged generated/runtime objects. The reference GTE source is test-only. Raw retail files, private checkpoints, build objects and external reference archives are excluded. Existing credits/notices are preserved. Game-derived code distribution rights and R71 SPU coefficient provenance remain unresolved. No public distribution clearance claimed.

R127 remains a private development checkpoint. Existing GTE and room-dispatch code optimized independently. GCC and Clang executables relinked with newly compiled modified GTE/native/main components and retained unchanged objects. R126 GTE source is test-only. No raw retail disc/executable, private checkpoint, build objects or third-party reference archives added. Existing credits/notices are preserved; game-derived distribution rights and R71 SPU coefficient provenance remain unresolved. No public distribution clearance claimed.

R129: no new external material, retail assets or bundled dependencies. New host timing and guard code is independently authored from existing project behavior; earlier public-release blockers remain unresolved.

R130 is a private development checkpoint. Independently authored host routing and arithmetic changes; existing source notices, credits and licensing obligations retained. No new third-party code or raw retail assets. Existing translated instruction sources and derived binaries are not cleared for public distribution; review original game rights, all historical provenance and the SPU coefficient table before publication.

R131 remains a private development checkpoint. No new third-party source or dependencies; original Japanese files used locally for verification and clean AOT generation only. Raw original assets, executable inputs, generated build tree, private checkpoints and build objects excluded. Both current executables contain game-derived code as in earlier versions and are not cleared for public distribution. Existing rights and provenance obligations remain in force.

R132 preserves the R131 private-development distribution boundaries; both executables relinked from the unchanged authenticated generated objects, which are excluded from the ZIP. No new external code or dependencies.

R133 remains a private development checkpoint. No new third-party material, raw retail inputs or build objects included. Both current executables relinked with unchanged authenticated generated game objects. Existing rights review and source provenance obligations retained.

R134 remains a private development checkpoint. GPU copy changes independently authored from the existing native and enhanced CPU row oracle. Both current executables relinked with retained authenticated generated objects; no raw retail inputs, build objects or new dependencies bundled. Existing public distribution rights review remains open.

R135 remains a private development checkpoint. Optional enhanced-depth shader and pitch hooks authored against existing rendering and authenticated retail instruction sites. GCC/Clang executables incrementally rebuilt; retained generated objects and bootstrap source were used. No raw retail inputs or build objects included. Existing distribution rights review remains open.

R136 remains a private development checkpoint. Both executables incrementally rebuilt with retained generated sources/objects. No raw retail input, private checkpoint or build objects added to the package. Existing distribution rights review remains open.

R137 remains a private development checkpoint. Both current binaries built from locally authenticated Japanese retail inputs, followed by recompilation/relinking of the R137 changes. The package excludes the raw retail executable, disc archive, bootstrap input, generated build tree and private saves. Existing rights review remains open.

R138 remains a private development checkpoint. Independently authored host renderer and ray-endpoint changes and tests; no new third-party implementation or bundled raw retail input/build tree. Existing game-derived binary and historical SPU provenance review remains open.

R139 remains a private development checkpoint. No new third-party source or raw retail input; executables incrementally relinked with retained locally generated AOT objects. Existing game-derived code provenance and public distribution review remain open.


## R140
PC-only full-look vertical collision adapters recovered and extended in `new/vertical_collision.h`, `new/vertical_attacks.h`, and `src/runtime.c`; original Japanese EXE used locally for verification, not bundled. See `reports/R140_RELEASE_NOTES.md`. No new matching-C claims.


## R141 checkpoint
PC-only runtime/menu/attack corrections and original-EXE-based fixture tests; see `reports/R141_RELEASE_NOTES.md` and `reports/R141_fixes/`. No new byte-matching C promotion; authenticated original game executable used locally but excluded. Current GCC/Clang binaries incrementally relinked; retained prior source provenance and licensing. No full retail campaign verification or public redistribution clearance claimed.


R142 is a private development checkpoint; no new third-party source or disc assets imported. Prior public-release rights and provenance review remains open.

## R143 checkpoint
Preserves historical compliance review and notices. New host-only geometry code and tests, standard system libm linkage; no additional retail data, generated AOT build tree or third-party code bundled.

## R144 checkpoint
Host-only scratchpad stack validation and dispatcher regression fixtures; no imported third-party code or game data. See `reports/R144_RELEASE_NOTES.md`.

## R145 checkpoint
Host-only sprite projection changes, regression fixtures and current Linux executables. No new game data; prior review remains open. See `reports/R145_RELEASE_NOTES.md`.


## R146 checkpoint
Host-only sprite projection correction and regression tests; current incrementally rebuilt Linux executables. No new external code, retail media or build tree. Existing distribution review remains open. See `reports/R146_RELEASE_NOTES.md`.

## R147 checkpoint
Host-only OpenGL submission and shader optimization, independent tests, incrementally rebuilt current Linux executables. No new external code, retail media or matching-C promotion. Existing distribution review remains open. See `reports/R147_RELEASE_NOTES.md`.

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

Private development checkpoint integrating GL01 and host-side correctness fixes. GCC and Clang binaries relinked; no original retail assets, generated objects, historical compiler or raw executable included. Prior distribution-rights and provenance limitations remain.

R160 is a private development checkpoint. Host shader/renderer and diagnostic changes only, with retained credit for Claude GL01 architecture. Incremental GCC/Clang development binaries (normal and diagnostic) linked using existing generated objects. Raw original game assets and generated build tree excluded. Existing public rights and SPU coefficient provenance review remain unresolved.

R161 is a private development checkpoint. Incremental GCC/Clang normal and profiler binaries, host shader changes only. Existing rights/provenance review remains outstanding. Original game media and generated build tree excluded.

R162 is a private development checkpoint with freshly linked GCC/Clang game, profiler and independent renderer test binaries. No original media, generated AOT build objects, or stale game executables included; prior public-rights review remains outstanding.

R163 is a private development checkpoint with independently authored enhanced-surface readback optimization and regression tests. Game and profiler binaries relinked with authenticated unchanged R162 AOT objects. No raw retail media, generated objects or new external dependencies are included. Prior public distribution and source provenance reviews remain open.

## R164

Private development checkpoint; original host native readback packing and regression code only. No additional external dependencies or original disc assets included. The prior public-distribution rights and source provenance gates remain open.

## R165

Private development checkpoint. Native copy cache and independent test authored in this revision; both game and profiler binaries relinked with unchanged authenticated R164 generated objects. No original game media, generated build tree or new dependencies added. Prior rights review remains open.


R166 retains all previous notices and the private development checkpoint status. No new game assets, SDK, or external code included. Existing distribution rights review remains open.

R167 retains previous notices and private development checkpoint status. No new game assets, SDK or external code included. Existing distribution rights review remains open.

R168 retains previous notices and private development checkpoint status. No new game assets, SDK or external code included. Existing distribution rights review remains open.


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

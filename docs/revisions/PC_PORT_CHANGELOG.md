# R173 — Indexed partial-array uniform locations

Preserves the original 64-entry FIFO and actual driver locations using a 128-byte index. See `reports/R173_RELEASE_NOTES.md`.

# R172 — Indexed OpenGL uniform lookup

Shared enum-keyed location cache; four real GL A/B tests and full-capacity lookup test per compiler. See `reports/R172_RELEASE_NOTES.md`.

# R171 — Directly indexed DMA-local palette cache

All 65,536 aligned palette keys can be retained without eviction during a DMA list. Static 8 KiB map with lazy band invalidation. Thirty-two production CPU-oracle comparisons per compiler and exhaustive key test; see `reports/R171_RELEASE_NOTES.md`.

# R170 — Four-entry DMA-local palette cache

Retains four exact CLUT proofs per 16-row VRAM band, with conservative write invalidation and DMA-boundary reset. Sixteen production CPU-oracle A/B cases per compiler; see `reports/R170_RELEASE_NOTES.md`.

# R169 — DMA-local indexed palette cache

Default-on exact CLUT equality proofs with conservative native write invalidation and DMA-boundary reset. Twelve production CPU-oracle A/B cases per compiler; see `reports/R169_RELEASE_NOTES.md`.

# R168 — Redundant GPU barrier elision

Default-on removal of redundant native gather and ordered batch barriers, retaining pending scope and producer synchronization. Seven exact A/B comparisons per compiler. See `reports/R168_RELEASE_NOTES.md`.

# R167 — Coalesced enhanced-surface uploads

Default-on adjacent CPU-dirty band upload coalescing, reusing R163 scratch and transfer planner. Full-surface upload calls reduced 87.5%; full GPU parity on GCC and Clang. See `reports/R167_RELEASE_NOTES.md`.

# R166 — Native copy destination overwrite elision

Default-on upload omission for fully overwritten native VRAM bands in unconditional full-width copies; 50% fewer native upload bytes for aligned disjoint copies. Exact CPU-oracle parity, both Linux compiler builds. See `reports/R166_RELEASE_NOTES.md`.

# R165 — Transaction-local native copy source residency

Default-on cache of source-only native VRAM bands during successful copy transactions; 37.5% fewer upload calls and bytes in the five-copy oracle workload. Cache invalidated at transaction boundaries. See `reports/R165_RELEASE_NOTES.md`.

# R164 — Packed native GPU readback

Default-on two-pixel native VRAM gather packs two 16-bit values into one word, preserving RGB24 and mask bits. Up to 25% less native transfer data; exact full-surface and transaction validation. See `reports/R164_RELEASE_NOTES.md`.

# R163 — Coalesced enhanced GPU readbacks

Default-on contiguous dirty-band downloads, bounded lazy scratch allocation and exact pixel/transfer parity verified under GCC and Clang. Fresh Linux game and profiler builds included. See `reports/R163_RELEASE_NOTES.md`.

# R162 — Contiguous ordered batch uploads (full Linux build checkpoint)

One populated GL buffer upload replaces three upload API calls per ordered batch. Both standalone GCC/Clang renderer regressions pass. Fresh GCC and Clang game and profiler binaries are included. Both required Japanese retail executables were authenticated and used privately to regenerate AOT code. Original assets remain excluded. See `reports/R162_RELEASE_NOTES.md` for precise coverage and local build instructions.

# R161 — Ordered-batch destination caching

Default-on GPU-local per-pixel accumulation for paired and depth batches, automatic fallback, and direct-launch profiling with cache/tile counters. See `reports/R161_RELEASE_NOTES.md`. True 3D Rendering and Full Vertical Look remain off by default.

# R160 — Profile-guided ordered True 3D depth batching and shader compatibility

Default-on ordered depth batches, packed/SSBO compact coverage (SSBO preferred automatically on NVIDIA), shader error logs, and optional direct-launch performance capture binaries. See `reports/R160_RELEASE_NOTES.md`. True 3D and Full Vertical Look remain off by default.

# R159 — Ordered paired GPU batching integration

Integrates Claude GL01 with corrected surface lifetime, complete tile admission and deferred-error recovery. Ordered batching remains on by default. See `reports/R159_RELEASE_NOTES.md` and `docs/development/GPU_BATCHING_RESEARCH.md`.

# R158 — Per-band GPU readback and non-destructive pickup removal

The two harmful pickup modifiers now filter rendering and collection without deleting entities. GPU native readback gathers independent dirty-band rectangles. See `reports/R158_RELEASE_NOTES.md`.

# R157 — Direct dense GPU coverage and incremental uniform uploads

Direct GPU-ready coverage planning and exact partial uniform uploads, enabled by default. See `reports/R157_RELEASE_NOTES.md`.

# R156 — Shared GTE arithmetic and GPU tile-edge preparation

Exact GTE depth-cue forwarding and bounded overflow-check removal, plus precomputed OpenGL tile-edge increments. GPU defaults, confirmed sprite behavior and rendering coverage unchanged. See `reports/R156_RELEASE_NOTES.md`.

# R155 — Shared GTE projection and lighting optimization

Exact host GTE reciprocal precomputation, guarded translated dot products, and command-local reuse of repeated vertices and normals. No rendering policy or GPU default changes. See `reports/R155_RELEASE_NOTES.md`.

# R154 — Dense GPU coverage tables and large-triangle compact dispatch

One packed word per tile row, 512 enhanced + 64 native row capacity, cached upload-ready coverage, and exact native/enhanced dispatch parity. GPU defaults and user-confirmed sprite behavior unchanged. See `reports/R154_RELEASE_NOTES.md`.

# R153 — Packed GPU tile coverage and geometry-plan reuse

50% larger compact-plan capacity with unchanged shader uniform budget, exact CPU coverage-plan reuse and identical uniform upload suppression, including the optional single-triangle queue paths. R146 sprite projection, R152 model-depth policy and existing defaults preserved. See `reports/R153_RELEASE_NOTES.md`.

# R152 — Compact GPU coverage and model depth consistency

Default-enabled conservative tile-row dispatch for native, paired and enhanced depth compute. Correct inconsistent depth eligibility between ordinary and near-clipped authenticated textured model faces in optional True 3D. R146 sprite behavior and prior defaults preserved. See `reports/R152_RELEASE_NOTES.md`.

# R151 — Shared 2D/3D geometry optimization

Avoid redundant homogeneous clipper evaluations and vertex copies in room/model and ECD sprite submission; reuse repeated endpoints within original RTPT commands while preserving guest state and timing. R146 sprite placement and all GPU defaults remain intact. See `reports/R151_RELEASE_NOTES.md`.

# R150 — Compact OpenGL dispatch grids

Avoid idle workgroups in paired native/enhanced dispatches and the existing ordered-tile backend without changing any shader arithmetic, visibility or blend order. All acceleration defaults and user-verified R146 sprite behavior retained. See `reports/R150_RELEASE_NOTES.md` for actual workgroup counts and test limitations.

# R149 — Sustained rapid-fire effects

Skip redundant saturated additive-effect shading/stores and defer unused color work until after texture transparency. See `reports/R149_RELEASE_NOTES.md`. All existing defaults and R146 sprite projection retained.

# R148 — Close-range blended effect rendering

Defer resident destination reads until coverage, transparency and blending require them, and reuse DMA-scoped OpenGL bindings for radial lines and other simple 2D primitives. R146 sprite behavior and rendering defaults preserved. See `reports/R148_RELEASE_NOTES.md`.

# R147 — Scoped OpenGL depth rendering

True 3D GPU draws reuse DMA-scoped bindings and defer barriers across disjoint output rectangles. Occluded pixels are rejected before texture sampling. R146 sprite behavior and existing defaults are preserved. See `reports/R147_RELEASE_NOTES.md`.

# R146 — Stable sprite scaling during planar movement

True 3D ECD sprites use fixed screen-facing camera-space dimensions and perspective forward-depth scaling, rather than radial range. See `reports/R146_RELEASE_NOTES.md`. All existing defaults and legacy rendering remain unchanged.

# R145 — Stable off-axis sprite proportions

True 3D ECD sprites use screen-aligned proportions with radial-distance scaling and actual camera-center depth. See `reports/R145_RELEASE_NOTES.md`. R144 scratchpad support and all GPU/True 3D defaults are preserved.

# R144 — ECD dispatcher billboard correction

The True 3D billboard path now accepts the actual retail ECD scratchpad stack. See `reports/R144_RELEASE_NOTES.md`. GPU acceleration remains default On; True 3D and Full Vertical Look default Off.

# R143 — Viewpoint-facing world-space billboards

Corrects the True 3D ECD billboard plane and per-corner clipping across pitch and distance. See `reports/R143_RELEASE_NOTES.md`. GPU acceleration remains default On; True 3D and Full Vertical Look default Off.

# R142 — Quickload lifecycle and clipped True 3D textures

Preserves accepted Quickload requests, reuses matching mounted disc state, resets stale GPU state before restoration, and retains fractional UVs through camera-space clipping. See `reports/R142_RELEASE_NOTES.md` for verification and limitations. GPU acceleration defaults On; True 3D and Full Vertical Look default Off.

# R141 — Full-angle bullet aiming, Give menu and countdown corrections

Fixes the actual hitscan delayed-load entry, automatic full-angle attack routing when Full Vertical Look is active, selected-command-only Queued status and immediate live inventory grants, plus the Level 7/8 countdown callback freeze. See `reports/R141_RELEASE_NOTES.md` and `reports/R141_fixes/`. Existing GPU defaults and optional True 3D/Full Vertical Look defaults unchanged.

# R140 — Exact vertical attack collision

Straight-up/down hitscan and melee use a dedicated room/actor collision query. Vertical player projectile movement is swept using actual native fixed-point positions, with original impact dispatch retained. See `reports/R140_RELEASE_NOTES.md` for tested boundaries and limitations. GPU acceleration defaults On; True 3D and Full Vertical Look default Off.

# R139 — Gameplay modifiers and inventory cheats

New poison pickup removal modifiers, countdown freeze, tainted poison cure, infinite mines, and Give submenus. Full-look projectile/melee direction and projectile initialization extended to ±90 degrees; exact vertical impact collision remains unresolved. See `reports/R139_RELEASE_NOTES.md`. All new cheats are opt-in; R138 graphics defaults unchanged.

# R138 — Continuous True 3D and billboard correction

True 3D room and model geometry now operate at all permitted pitches, without switching at +/-340. The original ECD billboard writer uses camera-space perspective sizing. Full-look manual hitscan endpoints extend to exact vertical direction; the original equal-X/Z collision branch still requires floor/ceiling impact work. True 3D and Full Vertical Look remain Off by default; other GPU acceleration remains On. See `reports/R138_RELEASE_NOTES.md` for verification and limitations.

# R137 — Preserve world-space room grid at extreme pitch

Fixes the original corner-grid transform that flattened horizontal depth at +/-90 degrees before R136's camera-space clipping could operate. In the optional extreme-pitch path, use the retail yaw-only matrix to construct the X/Z room grid, then apply the original pitch matrix once. The room-list visibility check now considers the full view, and semi-enabled textured room packets depth-test opaque texels without writing depth for actually blended texels. True 3D and Full Vertical Look still default Off; other GPU acceleration stays enabled. See `reports/R137_RELEASE_NOTES.md` and `reports/R137_video/` for tests and limitations. Live gameplay confirmation remains necessary.

# R136 — Extreme-pitch room geometry

True 3D and Full Vertical Look remain Off by default. When both are active outside the original +/-340 pitch range, guarded original room callsites submit camera-space vertices with near-plane and viewport clipping. Original room traversal and materials remain authoritative. See `reports/R136_RELEASE_NOTES.md` for tests and remaining visibility limits.

# R135 — True 3D Rendering and Full Vertical Look

Optional True 3D Rendering adds enhanced-surface per-pixel depth for authenticated opaque projected geometry. It defaults Off, as does Full Vertical Look in Modifiers; the latter requires active True 3D, Hardware and Window-Resolution 3D. With both enabled the pitch limits are -1024/+1024 (90 degrees); disabling either restores -340/+340. Other R134 GPU acceleration defaults remain enabled. Existing saved preferences are respected. See `reports/R135_RELEASE_NOTES.md` and `reports/R135_video/` for tests and limitations.

# R134 — Overlapping and wrapping GPU VRAM copies

All GP0 copy geometries now have a resident native+enhanced path. Ordered copies preserve ascending row snapshots, including overlapping and wrapping destinations, and reuse the existing GPU gather allocation. Enabled by default; copy-only opt-out retains the original CPU-native path. Both Linux binaries relinked. See `reports/R134_RELEASE_NOTES.md` and `reports/R134_video/` for full-surface differential tests and limitations. Physical GPU performance remains unmeasured.

# R133 — GPU sparse synchronization and wrapped clears

Native GPU gathers skip clean VRAM bands; wrapping framebuffer clears remain GPU-resident. All R132 hardware acceleration defaults preserved. Both current Linux executables relinked. See `reports/R133_RELEASE_NOTES.md` and `reports/R133_video/` for tests and limits. Physical GPU FPS remains unmeasured.

# R132 — GPU acceleration enabled by default

Launch either current executable normally from `bin/`. Fresh configurations automatically select Hardware (OpenGL), Window-Resolution 3D and True Color; persistent native GPU transactions and compatible paired polygon dispatch are on without environment variables. Explicit saved video preferences and software rendering remain available. Existing saved configurations are not overwritten. See `reports/R132_RELEASE_NOTES.md` and `reports/R132_video/` for both compiler builds, exact parity and opt-out tests, and limitations. Physical GPU performance remains unmeasured.

# R131 — GPU-resident 2D and VRAM operations

Persistent native OpenGL mode now renders polylines, non-wrapping clears and disjoint non-wrapping VRAM copies on both native and enhanced GPU grids, with ordered CPU replay and explicit synchronization boundaries. Enable with `HYBRID_GL_NATIVE_RUN=2 HYBRID_GL_NATIVE_PAIR=1 HYBRID_GL_AUDIT=1 ./hybrid_pc_gcc` from `bin/` and select Hardware, Window-Resolution 3D and True Color. Historical R131 default (superseded by R132); `HYBRID_GL_NATIVE_FILL=0`, `HYBRID_GL_NATIVE_COPY=0` disable new paths individually. Both Linux executables freshly built and relinked. See `reports/R131_RELEASE_NOTES.md` and `reports/R131_video/` for exact tests, startup CD retries and physical-GPU limitations. Private development checkpoint; rights review remains open.

# R130 — Execution dispatcher overhaul

Exact hook routing, compact indexed optimized-instruction routing and guarded 32-bit signed division. A 120-frame private retail replay confirms lower median CPU execution time and identical state. Both Linux executables relinked; see `reports/R130_RELEASE_NOTES.md` and `reports/R130_video/`. Original timing and OpenGL defaults unchanged; physical GPU performance and public distribution rights remain unverified.

# R129 — Runtime dispatch and device timing

Faster platform routing, device clock conversion, SPU/CD timing and immutable-code range checks. Original timing and OpenGL defaults unchanged. Both Linux executables relinked. See `reports/R129_RELEASE_NOTES.md` and `reports/R129_video/` for tests, benchmarks and limitations. Physical GPU performance and public distribution rights remain unverified.

# R127 — GTE projection/lighting and indexed room dispatch

Optimizes RTPS/RTPT constant-row transforms, zero-translation lighting dot products and depth-cue interpolation; preserves original 44-bit MAC behavior, IR3 flag quirk, projection metadata and timing. The 198 ordinary room entries previously searched across six handlers now route directly through a compact indexed table; the separate corner handler and all 20 arithmetic trap fallbacks are unchanged. Normal renderer settings and experimental GPU modes unchanged. Both Linux binaries relinked. See `reports/R127_RELEASE_NOTES.md` and `reports/R127_video/`. Physical GPU performance and public distribution rights remain unverified.

# R126 — Ordinary room renderer complete; first GTE optimization

21 new guarded room adapters (244 instruction sites): 199/219 blocks, 1,922/1,942 sites, 98.97% including 20 retained arithmetic trap sites. All ordinary room blocks have native adapters. Two verified delayed-load handoffs are supported. GTE leading-zero normalization and ordinary MVMVA/matrix operations optimized. Default enabled; `HYBRID_NATIVE_ROOM_FINISH=0` disables the new room adapters, not the GTE changes. Software and Hardware renderer settings unchanged. Both Linux binaries relinked. See `reports/R126_RELEASE_NOTES.md` and `reports/R126_video/`. Private checkpoint; physical GPU performance and public distribution rights remain unverified.

# R125 — Native room surface and wall-grid setup

69 new guarded room adapters (437 original instruction sites); visible room coverage 1,678/1,942 sites. Original trap and delayed-load fallback preserved. Default enabled; `HYBRID_NATIVE_ROOM_SURFACES=0` disables the R125 adapters. Existing OpenGL defaults unchanged. Both Linux executables relinked. See `reports/R125_RELEASE_NOTES.md` and `reports/R125_video/`. Private checkpoint; physical GPU performance and distribution rights remain unverified.

# R124 — Native room lighting, entity traversal and revisited surfaces

57 additional guarded native room basic-block adapters (555 original instruction sites). Includes room initialization and lighting, stable entity distance sorting, revisited surface construction, draw-mode packet linking, and room traversal/epilogue. Two specific original delayed-load boundaries are supported in the native execution dispatcher. Default enabled; `HYBRID_NATIVE_ROOM_LIGHTING=0` disables only these adapters. The original fallback and existing OpenGL settings remain intact. Both Linux executables relinked. See `reports/R124_RELEASE_NOTES.md` and `reports/R124_video/`. Private development checkpoint; physical GPU performance and distribution rights remain unverified.

# R122 — Native visible-room geometry and traversal

21 new guarded native room blocks, including floor/ceiling tile and shared wall-strip construction, traversal and visibility checks. Default enabled; `HYBRID_NATIVE_ROOM=0` disables the new blocks only. OpenGL defaults unchanged. GCC and Clang executables relinked. See `reports/R122_RELEASE_NOTES.md` and `reports/R122_video/`. Physical GPU performance remains unverified; private checkpoint, not public distribution clearance.

# R121 — Complete guarded model basic-block integration

All 35 original shared-model renderer blocks now have guarded native C adapters (1,034 instruction sites). 19 new setup/exit adapters; valid scratchpad stack layouts now accepted by model transform/projection and eligible Gouraud writers. Default enabled. `HYBRID_NATIVE_MODEL_SETUP=0` disables the new setup adapters only; `HYBRID_NATIVE_GEOMETRY=0` disables all native graphics adapters. Original AOT fallback and GPU defaults preserved. Both Linux executables relinked; see `reports/R121_RELEASE_NOTES.md` and `reports/R121_video/`. Physical GPU speedup unverified. Private checkpoint; no public distribution clearance claimed.

# R120 — Native model traversal and culling

Six additional guarded C blocks implement packet budget checks, face record loading, NCLIP, culling, primitive selection and list traversal at original execution boundaries. Valid RAM and scratchpad stack layouts supported. Default enabled; `HYBRID_NATIVE_MODEL_TRAVERSAL=0` disables only R120; `HYBRID_NATIVE_GEOMETRY=0` disables all native graphics blocks. Hardware defaults unchanged. GCC and Clang executables relinked for R120; see `reports/R120_RELEASE_NOTES.md` and `reports/R120_video/`. Physical GPU performance remains unverified. Private checkpoint; public distribution rights unresolved.

# R119 — Native Gouraud model packet integration

Four additional guarded native C model packet writers (G3, G4, GT3, GT4) join the existing flat-lit writers, completing production integration of all eight packet-writing blocks. The shared model geometry dispatcher still handles the surrounding model setup, culling and traversal at original block boundaries. Original guest timing, GTE lighting, ordering-table links and precision metadata preserved. Default enabled; `HYBRID_NATIVE_GOURAUD=0` disables just the four new writers; `HYBRID_NATIVE_GEOMETRY=0` disables all R116–R119 replacements. The existing OpenGL default and experimental native GPU modes are unchanged. GCC and Clang binaries relinked for R119. See `reports/R119_RELEASE_NOTES.md` and `reports/R119_video/`. Physical GPU performance unverified; this is a private development checkpoint, not a public distribution clearance.

# R118 — Native flat subdivision and flat-lit model packets

Eight additional guarded C blocks execute at original recursion/primitive boundaries. Shared midpoint, vertex-copy, lighting and ordering-table services; original instruction accounting and projection metadata retained. Default enabled; `HYBRID_NATIVE_FLAT_SUBDIVISION=0` and `HYBRID_NATIVE_MODEL_FACE=0` independently disable the new groups; `HYBRID_NATIVE_GEOMETRY=0` disables all R116–R118 native geometry replacements. OpenGL defaults unchanged. Both Linux executables relinked for R118; see `reports/R118_RELEASE_NOTES.md` and `reports/R118_video/`. Physical GPU performance unverified. Private development checkpoint; public release rights review outstanding.

# R117 — Native textured room subdivision

Four additional guarded C blocks integrated at original recursive call boundaries. Default enabled; `HYBRID_NATIVE_SUBDIVISION=0` disables only R117 subdivision; `HYBRID_NATIVE_GEOMETRY=0` disables all R116/R117 geometry replacements. Hardware rendering defaults unchanged. Both normal Linux executables relinked for R117. See `reports/R117_RELEASE_NOTES.md` and `reports/R117_video/`. Physical GPU performance remains unverified; private development checkpoint, public distribution rights unresolved.

# R116 — Native C geometry integration

Five guarded native geometry blocks now execute in production with original instruction accounting and block boundaries. Default enabled; `HYBRID_NATIVE_GEOMETRY=0` selects the prior dispatch path. `HYBRID_GL_AUDIT=1` reports block usage. R115 renderer defaults and optional paired GPU mode are unchanged. Both Linux binaries relinked for R116; see `reports/R116_RELEASE_NOTES.md` and `reports/R116_video/`. Physical GPU speedup not established. Private development checkpoint; public distribution rights remain unresolved.

# R115 — Combined GPU polygon dispatch and native residency (experimental)

Normal Hardware retains the proven enhanced GPU renderer with CPU native mirror. No settings changes required. Optional `HYBRID_GL_NATIVE_RUN=2` enables R114 native polygons and 2D rendering, now with an 8,192-command bounded replay capacity and coalesced native band uploads. Add `HYBRID_GL_NATIVE_PAIR=1` to combine compatible native and enhanced compute polygon passes into one dispatch. Hardware + Window-Resolution 3D + True Color required. `HYBRID_GL_NATIVE_SHORT_RUN=1` restores the prior 4,096-command limit for comparison; `HYBRID_GL_NATIVE_2D=0` retains the older polygon-only experiment. `HYBRID_GL_AUDIT=1` prints native transaction and paired draw counts. GPU-native paths remain opt-in: physical GPU performance is unmeasured, and llvmpipe is slower than default Hardware. See reports/R115_RELEASE_NOTES.md and reports/R115_video/. Both Linux binaries relinked for R115 using retained unchanged generated objects. Private checkpoint; public distribution rights remain unresolved.

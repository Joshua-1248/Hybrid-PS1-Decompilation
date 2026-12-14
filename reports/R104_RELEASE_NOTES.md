# R104 — Video integration, first production model/GL step

R103 contained complete staged C for the focused graphics window but ran R93 binaries. R104 is a fresh production runtime build from the authenticated JP 5.877 main and bootstrap executables (GCC and Clang). The semantic C model body is exercised with its production geometry bridge in a linked test, not yet selected for ordinary gameplay. Original AOT dispatch remains authoritative for gameplay until instruction timing, IRQ/yield boundaries, all enhancement-specific hooks and room integration are verified.

## Geometry policy and GPU execution

* Separate authenticated model packet headers from room/effect packet headers, using a distinct host-only provenance marker. No guest RAM layout or quicksave structure changes.
* Default Geometry Holes policy no longer enlarges model triangles, reintroduces originally culled model faces or performs speculative saturation/near recovery on identified model packets. Original model coverage is retained. Room seam and near-plane recovery remain active. This is conservative containment of the reported diamond protrusions, not a verified visual fix in an actual campaign. It can also retain original holes on models.
* Valid model subpixel/perspective tags remain available independently. Shared explicit packet-header and vertex-copy helpers are used by original instruction hooks and the staged C model emitter when built with `HYBRID_SEMANTIC_MODEL_BRIDGE`. The model test verifies actual packet and depth metadata against original AOT.
* Eligible original model packets can now enter ordered native GL compute batches even when Geometry Holes is enabled, with precision corrections disabled for that native-resolution route. Enhanced window-resolution rendering can use the existing GL compute path with its supported perspective/subpixel corrections enabled because the model no longer requests a CPU seam expansion. All normal GL eligibility, ordering, first-use verification, feedback and CPU fallback guards remain. This is not a new direct vertex/fragment renderer or device-resident frame pipeline; the current compute path still uses CPU-authoritative VRAM and readbacks.
* To reproduce the former model-hole algorithm for diagnosis only, set `HYBRID_LEGACY_MODEL_HOLES=1` before launching. Default is conservative. Previous R78/R87/R91 tests specifically expecting the old model recovery algorithm should be run with this environment variable. Old save states may contain generic header markers until their bounded lifetime expires; start a fresh level/session for visual comparisons.

## Completed validation

Per compiler: 384 fix-on/off model native+enhanced frame comparisons (all eight original types, six depth patterns, four independent precision combinations, original and micro paths); four room seam cases; 4,096 whole-model semantic-vs-AOT comparisons across eight option combinations; 20,480 packet headers and 71,680 vertex metadata values checked, including 37,520 positive and 13,728 near tags; 144 software-vs-GL DMA2 model comparisons. Per compiler actual GL commits: native 66, enhanced 64, enhanced with both precision options 65; zero reported GL parity failures. GL tests ran under Mesa software GL (Xvfb/llvmpipe) only; no physical GPU exposed. The normal game's hardware detector is unchanged. No speedup or physical hardware utilization is claimed.

Additional per-compiler regression: R92 room-near 84 cases, R89 model policy 128 face cases + 16 disabled-repair-tag cases, R91 legacy wholly-near 64 cases. The longer historical R87 cull regression was not completed during this sweep; no claim about it. Actual campaign visual/gameplay verification and timing-aware native C dispatch remain outstanding.

## Binaries and source

`bin/hybrid_pc_gcc` and `bin/hybrid_pc_clang` are R104. The older exact R93 binaries are placed in `bin/oracle_r93/` for hash-pinned historical regression tests only. The associated Python scripts now resolve that directory. No retail files or private generated AOT outputs are included. Rebuild using original JP P69.EXE and SLPS_011.02; existing game directory layout and options remain unchanged. No new historical byte-matching promotions.

### Reproduce R104 tests

```
make generate BASEROM=/path/to/JP/STARTUP/P69.EXE
make -j4 CC=gcc BUILD=build/gcc BOOTROM=/path/to/JP/SLPS_011.02 binary build/gcc/test_r104_model_policy build/gcc/test_r104_semantic_model build/gcc/test_r104_model_gl
build/gcc/test_r104_model_policy
build/gcc/test_r104_semantic_model
xvfb-run -a env LIBGL_ALWAYS_SOFTWARE=1 build/gcc/test_r104_model_gl
```
Repeat with `CC=clang BUILD=build/clang`, adjusting target paths. The GL test permits a software GL context only inside the harness.

## Next integration order

1. Add explicit room geometry source metadata and verify room/model linked-entity paths with original retail data; preserve exact guest timing/IRQ/call boundaries.
2. Integrate the reconstructed C geometry into the normal execution path once those constraints are satisfied.
3. Introduce ordered device-side geometry submission, texture/CLUT and blending semantics, GPU-resident frame surfaces and presentation without ordinary full-frame CPU round trips. Retain the original backend for fidelity and fallback. Benchmark on a physical GPU in a real campaign.

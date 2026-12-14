# R91 — Geometry repair consistency

Baseline: R90. Two localized GPU fixes; GTE arithmetic and original code
unchanged. GCC and Clang GPU and main objects rebuilt, executables relinked
against existing unchanged objects. Both report R91 in --help.

- In authenticated oversized world/model quads with saturated shared
  vertices and trustworthy tags for every corner, restore the shared
  coordinates once for both constituent triangles. Preserve ordinary
  exterior-corner behavior, and exclude blended STP texels on changed
  halves. No inferred depth for ordinary billboards or incomplete tags.
- Do not fall back to the retail saturated packet for authenticated model
  faces wholly below the near plane (including positive depths). Clip
  against the existing near plane, as for crossing faces.

New controlled differential regressions, both GCC and Clang: 64 wholly-near
model face cases (eight original emission paths, four depth arrangements,
ordinary and Micro-Optimized execution): R90 renders 64/64 unexpectedly;
R91 renders 0/64. 64 GTE-projected shared saturated corner cases across
native and enhanced rendering, precision switches, color mode, shading and
semi-enabled packet modes: R90 wrong-side sample 64/64, R91 0/64. The
baseline comparison uses the saved R90 GCC GPU object and unchanged other
objects. Full logs included. These are controlled renderer fixtures, not
an exact reproduction of the user's reported room.

11 prior suites completed on both compilers: model projection policy,
oversized quad policy, vertex-cache checks, GTE depth, GTE commands, signed
MAC, quad consistency, distance thresholds, fog, model tags and near-plane
emission. The next model-culling suite was interrupted by the execution
time limit; remaining suites were not completed in this pass. No new
retail campaign replay, physical GPU, full campaign, or performance check.
No new matching C or staged draft promotion; 50.0065% historical checkpoint
unchanged. Full historical matching source/toolchain remains unavailable.

Reproduce with make BUILD=build/gcc CC=gcc build/gcc/test_r91_model_near
build/gcc/test_r91_quad_saturation (then run both binaries); substitute
clang for the other toolchain. Original private retail files excluded.

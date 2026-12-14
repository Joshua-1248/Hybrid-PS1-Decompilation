# Hybrid PC R82 — Authenticated saturated projection recovery

Baseline: R81. Geometry Crack Fix now retains an optional, bounded host-only
pre-clamp screen coordinate marker for GTE projections whose SXY output
saturates, with positive transformed depth, non-overflowing reciprocal and
unclamped IR1/2. The actual GTE data, control registers and FLAG are unchanged.
Marker -2 is distinct from the original DMA-link marker (-1); no reciprocal
depth is implied. A repair requires an authenticated original room/model packet,
all three vertices to carry usable GTE projection metadata, an actual original
oversize rejection, and at least one verified saturated vertex. It preserves
drawing-area clipping and excludes blended texels from recovered coverage.
No guesses for missing/saturated untagged vertices, near-plane crossings,
behind-camera vertices or excessive projected coordinates; 8192 is a host
safety bound. No change when the enhancement is disabled. Existing projection
metadata layout is unchanged; a full Quickload replay was not performed in R82.

Both compilers: original JP room emitter 0x80032610 with fixture vertices
projecting to x=-1200/+1200 (SXY clamps to -1024/+1023). With fix ON R81
renders zero pixels (recompiled exact archived R81 gpu/gte/runtime source),
R82 draws 26,240 native and 104,960 enhanced pixels. With fix OFF, or for
fully blended/STP or transparent texture, both draw zero. 12 actual original
emission fixtures and 40 GTE metadata safety/parity tests per compiler pass.
Both ordinary and micro AOT paths tested, 640x480 True Color output plus
native surface. R78--R81 crack, GPU, GTE, distance and fog regressions pass.
This does not repair guest polygons never emitted or do true near-plane
clipping; exact user screenshot room, campaign visual comparison and physical
GPU remain unverified. No claim that all cracks are resolved.

Parallel decompilation: 608-byte screen-clipped FT4 original function staged
as C; 1,024 differential cases per compiler pass (475 accepted, 549 rejected),
including full RAM, GTE registers, stack pointer and metadata. Total staged
1,444 original ASM bytes across five functions. No historical compiler match
or new complete matched rebuild; Pass 362 matching C unchanged. The full
historical matching source and compiler workflow are still not available.

Both compilers rebuilt changed GPU, GTE, runtime and dependent micro objects,
then relinked using retained original AOT objects (not a clean full build).
The R82 tests and R81 baseline comparison logs are included. Nonfatal inherited
test formatting warnings remain. No retail assets/build caches included.

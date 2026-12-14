# Hybrid PC R79 — Oversized room/model polygons and parallel C reconstruction

Baseline: R78. Geometry crack fix remains optional and off by default. The
original GPU size check rejects triangles spanning >=1024 pixels horizontally
or >=512 vertically. R78 bypassed this for fully projection-tagged opaque
polygons, but excluded all semi-enabled commands. R79 allows semi-enabled
textured room/model triangles to bypass that limit only if the original
DMA writer provenance and all three valid projection tags survive. The
native and scaled software rasterizers suppress STP texels throughout the
formerly rejected triangle, not just the expanded edge. Zero texels still
skip, clipping and mask behavior remain, and the GL backend uses the existing
fallback for repaired triangles. No broader change to original geometry or
arbitrary expansion beyond the R78 margin. No untagged oversized recovery.

GCC and Clang changed GPU source freshly compiled and executables relinked.
56 controlled oversized cases per compiler, plus mixed opaque/STP/zero texels
and original JP routine 0x80032610 in four enhancement/micro configurations.
The original-emitter fixture was rejected entirely with fix Off; fix On
produces 26,240 nonblack native pixels and 104,960 at 640x480. This is a
controlled geometry fixture, not a full gameplay scene. Existing R78 crack,
R23, GPU, raster and R55 quad/compute fallback suites also pass on both.
First retail-emitter test used an overstrict expected exact green value;
corrected test measures nonblack pixels because original Gouraud modulation
is retained. Final tests pass. No current live campaign/physical GPU test,
exact user screenshot pose, or proof for genuinely missing/unsubmitted
polygons or lost projection tags. Original Red Book sync unresolved.

Parallel C reconstruction: draft for 192-byte original ASM section
split_8003207c; 512 differential cases per compiler compare guest RAM, GTE,
projection metadata and observed v0. The draft is isolated from live dispatch
and not a byte-identical matching promotion. Full Pass 362 matching project
and historical toolchain were not recovered; matching-C count remains the
historically reported 229,424/458,788 bytes (50.0065%). No new full retail
relink claim. Original reference and AOT generators unchanged.

No commercial disc data, saves, build caches or prior ZIPs included. See
included logs and source integrity report for exact package changes.

# Hybrid PC R85 — Direct flat room clipping and room GTE setup

Baseline R84. The direct flat black room quad writer 0x8003207c projects
four vertices and writes the packet using SXY stores. The original source
pointer is lost before the header-link store. At 0x800320f4, validate the
reserved 24-byte primitive, black F4 command, original source and OT ranges,
nonoverlap, and a genuine front/behind crossing or fully behind quad.
Capture homogeneous camera-space vertices using the existing R83 projector,
replace the four SXY words with fail-closed degenerates, and authenticate the
finished link at 0x80032120 with the four tags. The guest allocation, link,
GTE state and snapshot layout are unchanged. This uses existing host tag
storage and the existing flat-room near-plane raster path. When disabled,
no new processing. This is a black occlusion coverage correction, not a
claim that every geometry hole is resolved.

30 direct emitter tests per compiler: six depth patterns, both fix and
Micro-Optimizations states, plus three metadata/disable failure cases for
each micro state. A fresh R84 runtime object from the original R84 source
was linked with the same unchanged renderer/AOT objects and fixture for
baseline comparison. Native/high-res black pixels for crossing case with
fix enabled: 20514/81859 R84 -> 9839/39126 R85. Fully behind case:
51521/206085 -> 0/0. All-front case: 3454/13815 unchanged. All 12 option-off
cases match the R84 baseline exactly. Both GCC and Clang pass 19 existing
renderer/semantic-C suites, with identical output. Private retail JP EXE
SHA-256 was verified against the canonical identity. No retail files bundled.

Parallel decompilation: room_render_gte_setup at 0x8002f7f4 (292 bytes)
reconstructed as an unpromoted caller-level C draft using original translated
RotMatrix. 1024 comparisons per compiler pass: full RAM, GTE registers and
command count, projection tags, HI/LO, stack pointer and observed return.
Total staged semantic coverage 2600 bytes/eight routines. No verified matching
C promotion; historical Pass 362 remains 229424/458788 bytes (50.0065%).

Model path audit: 0x8002a3c8 sets scratchpad base; 0x8002a3d8 selects
0x1f800020; 0x8002a558/55c/560 store the projected SXY triples there.
The main RAM-only tag cache rejects those addresses. Model face paths load
scratchpad SXY via ordinary loads and copy to packet RAM (e.g. 0x8002a7ec,
0x8002a800). No model clipping change in R85. Future work needs authenticated
scratchpad vertex provenance, copies to packets, and safe near-plane handling
that respects original face culling and ordering. Exact screenshot poses,
physical GPU, full Quickload replay, and complete historical compiler rebuild
remain unverified. Both binaries were relinked with freshly compiled runtime;
unchanged AOT and other device objects were reused from the recovered build
cache (shared build directory); this is an incremental build, not a clean AOT
rebuild. Build logs include existing nonfatal warnings.

# Hybrid PC R84 — Flat subdivided room near-plane clipping

Baseline: R83. Original Japanese flat subdivision routine 0x8003213c
can reach its level-2 leaf with behind-camera corners. Unlike GT4, this
F4 leaf submits a black polygon without checking the depth flag. At its
original completed header write 0x800325dc, validate the exact reservation,
OT link, vertex source, addresses, and black opaque F4 command. Reuse the
R83 homogeneous vertex clipping implementation with the same near plane
floor(H/2)+1. Only camera-plane crossings with a vertex beyond that near
plane, or all-four-behind flat quads, are eligible. Original guest packet
allocation, header, OT link, and GTE results are retained; four SXY words
become fail-closed degenerates with scoped host metadata. No guest polygon
buffer growth, new snapshot fields or changes to reference/AOT source.
Ordinary all-front leaves, invalid metadata, and unrelated writers are not
converted. Existing textured recovery continues to require a mixed crossing.

Verification: 30 flat emitter cases per compiler (six depth patterns,
options on/off, micro on/off, metadata loss or option disabled after emission).
The actual R83 runtime/GPU objects were linked against the same controlled
fixture for direct baseline comparison. With the fix enabled, the crossing
fixture draws 20,514 black pixels at native resolution / 81,859 at 640x480 on
R83; R84 clips this to 9,839 / 39,126, with analytical interior/exterior
pixel checks. All-behind fixture: 51,521 / 206,085 R83, zero / zero R84.
All-front counts and every option-off fixture are unchanged. This is black
occlusion coverage correction, not a claim that all visible holes are fixed.
Both compilers pass all 19 selected renderer and semantic C suites, including
79 earlier GT4 near-plane cases. Logs agree exactly. Initial regression runner
omitted the required P69.EXE argument for test_gte; corrected invocation passed.
The historical private Japanese executable hash was checked, not redistributed.

Parallel decompilation: original 500-byte projected F2 line routine 0x8002fb88
staged separately; 1,024 full RAM/GTE/tag/return comparisons per compiler
passed (625 emitted, 399 rejected). Staged semantic C totals 2,308 original
ASM bytes, seven functions. Historical matching-C progress remains
229,424/458,788 bytes; no promotion or full historical rebuild claimed.

Both executables freshly relinked from updated runtime/GPU code and retained
original AOT objects. Incremental build, not full AOT regeneration. Existing
nonfatal compiler formatting warnings remain documented in build logs.
Full model near-plane clipping, direct F4 emitter, campaign screenshot pose,
physical GPU, and full Quickload replay remain unverified or outside scope.
No game files or build caches included.

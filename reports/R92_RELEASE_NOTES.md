# R92 — Room clipping, projection-cache invalidation and ECD C reconstruction

Baseline: complete R91 source archive. Corrects the flat room paths at
0x8003207c and 0x8003213c for positive depths below the near plane, including
fully sub-near faces. Only the Geometry Crack Fix path changes. Original room
packet allocation, ordering-table linkage and GTE registers are preserved.
In the wholly-near fixture R91 draws 51,520 native black pixels (206,080 at
640x480); R92 draws zero. Both compilers pass 84 original room cases.

Large BIOS memcpy/memset/memmove previously cleared all projection metadata
for writes >= 131072 bytes. R92 checks actual physical-address overlap with
cached four-byte coordinates, including unaligned writes and KSEG aliases.
R91 changes the stationary-wall image in 72/72 unrelated-write cases; R92
changes 0/72. Both compilers pass 72 overlap safety cases. No save format change.

New complete staged C draft: ECD wireframe volume routine 0x8002d454–0x8002d75f
(780 bytes). 512 differential cases per compiler pass, including 120 complete,
120 partial, 240 depth-rejected, 32 buffer-full. Eleven complete staged
functions total 4012 bytes; plus 308 partial bytes = 4320. No new historical
matching C; prior reported 229424/458788 = 50.0065389679% remains unchanged.

23 selected prior suites pass on each compiler, including the previously
interrupted 2048-case model-culling test. Actual retail checkpoint replay:
24 combinations of the three visual enhancement switches at coupled 1x, 4x,
Unlimited draw/fog; 1152 frame advances per compiler, repeated Quickload,
matching frame/RAM/audio-count digests between compilers and R90. First replay
attempt failed because the harness was pointed at the extracted data folder
rather than the game project root. Corrected retry passes; both logs retained.

Build: changed runtime and main objects compiled with release flags, both
executables relinked using unchanged existing objects (not clean rebuilds).
GCC reports existing misleading-indentation warning in player_modifiers.h.
Neither original matching reference nor AOT generator changed. No original
retail files or test save distributed. Exact reported flickering room and
physical GPU remain untested; no full campaign or physical audio fidelity
claim. No new GTE arithmetic change or performance benchmark in this revision.

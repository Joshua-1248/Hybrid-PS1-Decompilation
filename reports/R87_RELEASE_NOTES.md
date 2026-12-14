# Hybrid PC R87 — targeted GTE and wall-rendering test build

Based on R86 and the recovered in-progress R87 tree. The GTE RTPS/RTPT
loop used indices 24+i with i=0..2, writing MAC0..2 instead of MAC1..3.
The new loop uses 25+i. IR1/2/3 saturation uses signed 32-bit MAC values
rather than the wider accumulator (cross-checked against the recovered
DuckStation reference). This is a core GTE correction, not an enhancement;
it applies at 1x distance and with all enhancements disabled. AVSZ3/4,
NCLIP and division reviewed; the tested existing command cases pass.
No proof yet that the incorrect MAC registers caused the observed walls.

Ordinary GP0 quads now select one perspective/subpixel policy for all four
vertices, even when Geometry Crack Fix is disabled. Partial metadata uses
integer/affine rendering on both halves. Never expand the shared diagonal
of ordinary quads. Oversized and near-clipped packets have separate recovery
rules. This prevents the tested partial-tag discontinuity, not every possible
texture seam. Both native and 640x480 software surfaces tested with varying
synthetic depth tags (1024..8192), opaque/semi-enabled textured quads and
independent affine/warp/crack options. These are controlled fixtures, not a
live distant-wall reproduction.

Recovered R87 work includes eight model packet types with near-plane
clipping, and a narrowly scoped original model NCLIP cull correction.
The 192 model emission cases, 12 texture cases, 6 stale-tag cases pass on
both final builds. The full 2048-case cull suite passed before the final
GTE correction (95 recoverable false rejections); rerun on final builds
was interrupted by execution timeout and is not counted as final PASS.

F12 Diagnostics has five persistent title toggles, all off by default:
FPS, renderer, GPU commits, game status/Quicksave, development stop reason.
All 32 title masks, navigation, config persistence and 548 menu layouts pass
on GCC and Clang. Physical OBS capture has not been tested.

Final GCC/Clang tests completed: 1536 MAC/IR register cases (zero mismatches),
2688 partial-tag quad cases (zero inconsistent renders), GTE command groups,
R30 geometry, R78 room crack and transparency tests, model near-plane tests.
R86 saved GCC GTE object: 895 mismatching MAC/IR values in the same boundary
test (two register value checks per case). Other objects from current tree.
The complete old cull logs are explicitly marked pre-GTE; final logs end at
the interrupted cull suite. The R87 world-debug-label C draft is included
as an unpromoted draft; matching C progress is unchanged, historical Pass
362 229424/458788 (50.0065%). Final draft differential run not completed.

Both executables relinked with updated runtime, GTE, GPU, frontend/menu and
micro objects, using recovered unchanged AOT objects. Not a clean rebuild.
No original reference or generator changes. No retail assets or save data
bundled. Actual distant walls, flicker over time, hardware GPU, extended
distance stress, full Quickload replay and full campaign unverified.

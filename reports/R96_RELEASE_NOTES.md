# R96 — Original ECD primitive reconstruction (R93 production binaries retained)

Baseline: R95_GRAPHICS_DECOMPILATION_SOURCE_R93_BINARIES. Original JP
section `ecd_render_primitive_8002b32c`, [0x8002b32c,0x8002ba28), 1788 bytes.
The retained generated micro source covers all 447 instruction sites. The
new independent structured C draft performs the original projection and
size rejection, allocates the initial draw mode and textured quad, constructs
one Gouraud line and two Gouraud triangles per angular step, and emits the
final draw mode. OT slot is 31, not slot 32. The observed successful cursor
advance is 64+76*N, where N=ceil(4096/floor(4096/segments)) for valid positive
segment counts. Signed arithmetic and byte truncation follow the original.
Original library helper 0x80070bdc remains an AOT call. Packet link instruction
sites and helper stack saves are preserved for memory/provenance equivalence.

## Verification

512 synthetic fixtures each on the R93 GCC and Clang AOT binary (1024
comparisons): 248 successful, 248 rejected (64 positive-depth), 16 full buffer,
128 rotating effects, 1519 fan loop iterations per compiler. Full RAM,
GTE registers and command count, projection tags, HI/LO, SP, preserved
registers and observed v0 compared. Initial mismatch was two callee-save
words in the original draw-mode helper's stack frame; supplying the original
s16 packet pointer and s17 projected Y fixed it. Final logs pass.

The previous R95 release's private retail executable and build objects are
not available in this session. To avoid guessing or reporting a fabricated
fresh retail match, the test uses a private temporary copy of each hash-pinned
R93 ELF with DF_1_PIE cleared for dlopen, and resolves original functions by
its own ELF symbols. No bundled executable changes. Synthetic RAM includes
a generated trigonometric table, palette and texture fixtures; no claim that
these are actual retail tables. The comparison is against the retained AOT
implementation, not hardware or a freshly authenticated original EXE. This
loader is Linux x86-64/glibc-specific and is not part of the production port.

```
python3 tools/test_retained_ecd_oracle.py --compiler gcc
python3 tools/test_retained_ecd_oracle.py --compiler clang
```

A direct original-AOT Makefile target is provided for a future environment
with private P69.EXE and regenerated build objects. It has not been run here.
Malformed zero/negative or excessive segment counts and trap/exception,
interrupt, timing, arbitrary register/memory alias and live campaign behavior
are not verified. The draft stops on nonterminating segment steps rather
than hanging the host. No original historical compiler match, runtime
integration, fresh PC build, graphics backend change or FMV work is claimed.

## Inventory

16 staged complete routine ranges / 11,168 original ASM bytes; +1,788 from
R95. Historical matching C 229,424/458,788 (50.0065389679%); unchanged.
240 unstaged historical ASM sections / 218,196 bytes. Focused rendering
window: 14/24 staged, 10,580/33,736 bytes; 10 unstaged / 23,156 bytes.
R96 inventory is updated from R95's retained hash records, not reauthenticated
from the private original executable. The inventory tool mapping is updated
for fresh verification once that file is available. Next focused target is
subdivided ECD geometry 0x8002cd68 (1,772 bytes), then model setup and emission.

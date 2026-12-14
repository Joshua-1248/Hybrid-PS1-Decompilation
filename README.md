# Hybrid (PlayStation) matching decompilation — Japanese 5.877

This repository is the bootstrap for a **matching decompilation** of
MotiveTime/Elite's *Hybrid* on PlayStation.

The project is now structured like an incremental PS1 matching decomp rather
than a loose reverse-engineering notebook: an exact checksum target, a
manifest-driven split/link layout, named assembly functions, reconstructed
headers/source candidates, cross-version evidence, and compiler/diff tooling.

## Licensing, legal status, and credits

This is an unofficial reverse-engineering / matching-decompilation research
project. **No original retail/prototype executable, historical Sony compiler,
Psy-Q SDK binary, or extracted copyrighted game asset is distributed here.**
Users supply required external binaries locally for verification.

Original project tooling and documentation are MIT-licensed where stated;
decompiled/reconstructed game code remains subject to the rights of the original
copyright holders and is not purported to be relicensed by that grant. See
[`LICENSE`](LICENSE), [`NOTICE`](NOTICE), [`CREDITS.md`](CREDITS.md), and
[`THIRD_PARTY_NOTICES.md`](THIRD_PARTY_NOTICES.md) for scope and provenance.


## Canonical target

The primary retail target is the **Japanese 5.877 build dated 1997-10-20**
(`SLPS-01102`), because it predates the European and cancelled American 6.03
builds.

- Main executable: `P69.EXE`
- PS-X EXE load address: `0x80010000`
- Entry PC: `0x8006C8C0`
- Loaded payload: `0xCA800`
- Expected SHA-256:
  `968f3ed561728c4212b44a3593fcf4d5331f9858a6a482e78ba8581bb5b32401`

EU/US 6.03, the two prototypes, Virtuoso versions and Russian localizations are
comparison/evidence builds. They are **not** substituted for the Japanese
baseline.

## Exact rebuild

The Japanese payload is now **100% source-represented**: there are no opaque
baserom slices left in the linked image. Recovered code/data is represented by
named source sections, while bytes that are demonstrably zero alignment/linker
or runtime reserve but lack object semantics remain explicitly classified as
`pad` rather than being misreported as recovered game data.

```sh
make setup BASEROM=/path/to/japanese/P69.EXE
make -j"$(nproc)"
```

A correct build ends with:

```text
SHA-256 968f3ed561728c4212b44a3593fcf4d5331f9858a6a482e78ba8581bb5b32401
MATCH
```

The original game executable is not included in this project or its release
archives.

## Current promoted code — Pass 36

`make progress` currently reports:

```text
JP payload:                 829,440 bytes
Matching ASM:               456,680 bytes (55.0588%)
Recovered data:             366,863 bytes (44.2302%)
Matching C:                   2,108 bytes (0.2541%)
Semantic reconstructed:     825,651 bytes (99.5432%)
Resolved padding/reserve:     3,789 bytes (0.4568%)
Source represented:         829,440 bytes (100.0000%)
Opaque preserved:                 0 bytes (0.0000%)
```

The canonical linked JP payload remains byte-identical with SHA-256
`64526664d3ca70f9627eacf2bacdbfddb5b11706cffbe79c648fd8c91888cb77`.

The exact-C pipeline now uses the validated Sony PlayStation GCC 2.7.2
compiler (`GNU C 2.7.2 [AL 1.1, MM 40] Sony Playstation`) with relocation
preservation for selected functions and narrowly scoped ASPSX-compatibility
transforms where retail assembler behavior has been proven. Recent exact-C
promotions include `weapon_unlock_slot`, `evt_var_set`, `evt_var_add`,
`evt_var_threshold`, and `evt_var_inc_threshold`.

The Japanese 5.877 build remains authoritative. EU/US 6.03, prototypes, and
Virtuoso-lineage material are comparison evidence only. Prototype-derived
semantic mappings are tracked separately from byte-identical cross-build
matches so refactored code is not mislabeled as exact.

The authoritative machine-readable function list is `config/jp_functions.csv`.
Pass-specific evidence and validation notes are under `docs/` and the handoff
files in the repository root.


## Pass 16 MUF / LEV tail recovery

Pass 16 adds **3,064 exact ASM bytes** while keeping the Japanese retail hash
unchanged. The main new promotions are `material_compute_tpage`
(`0x80047D7C`), `parse_muf_fragment` (`0x80055D30`),
`room_draw_order_contains` (`0x800658FC`), `room_get_draw_order_list`
(`0x8006595C`) and `render_room_draw_order` (`0x80065980`). The already-exact
`0x800490D4` helper is now named `gpu_upload_image_aligned`.

The retail 0x14-byte MUF material descriptor now has code-proven fields for
pixel mode, fragment count, CLUT, PS1 tpage, UV origin and image dimensions.
The final `+0x12` word remains deliberately unknown because the recovered
parser does not write it.

The variable LEV section after the 0x41-byte room records is now decoded as
per-room `-1`-terminated **draw-order/visibility lists**, followed by the
`0xFFFE` delimiter, up to 16 animation records, and finally a fixed 128 x 128
sector grid of counted room-ID lists. The engine expands the latter into a
30,720-entry runtime sector room-list pool.

See `docs/re_pass16/` for code-backed derivation and corpus validation.

## Pass 19 zero-space completion

The final neutral-zero pass eliminates the remaining unresolved `zero` and
`bss` classes. Ten code/format-bounded runtime objects absorb **1,255 bytes**
that were previously neutral zero fragments, including level-animation
records, memory-card work arrays, formatting scratch, an ECD render scratch
record, MUF parser scratch, a boot/text buffer, and a 24 x 0x10 runtime-record
array. Existing anonymous subobject symbols remain separate in source rather
than being folded away.

The remaining **3,844 zero bytes** have no independently provable game-object
semantics and are therefore explicitly classified as alignment/runtime/linker
**padding/reserve**. They are source-generated zero bytes, not baserom slices,
and are not counted as semantic reconstruction. This leaves `zero=0`,
`bss=0`, `bin=0`, and 100% source representation while keeping the semantic
figure honest at **99.5366%**.

`tools/audit_recovered_data.py` now performs **65 hard checks**, including the
canonical whole-EXE SHA, linked-payload byte identity, the final zero-runtime
object boundaries and JP instruction proofs, complete pad/reserve zero-byte
classification, and the duplicate-function preservation invariant. See
`docs/re_pass19/`.

## New semantic recoveries

The retail item-use switch and level item/message table now prove:

```text
used-item mask bit 0x1 = Red Key    (object ID 35)
used-item mask bit 0x2 = Green Key  (object ID 37)
used-item mask bit 0x4 = Blue Key   (object ID 36)
used-item mask bit 0x8 = Yellow Key (object ID 38)
```

The combined EVT mask `0x7` therefore means **Red + Green + Blue**, not all four
keys.

The same evidence resolves:

- object ID 39 = Computer Passcard;
- object ID 44 = Computer;
- EVT handler 7 = Computer + Passcard requirement;
- EVT handler 93 = Computer-only requirement.

See `docs/re_pass4/notes/event_item_use_predicates.md` and
`config/jp_known_items.csv`.


## ECD action progress

The Japanese matching build now exposes the full retail action machinery rather
than leaving it inside baserom slices. Retail uses signed actions `-3..33`.
Actions 18..22 are a proven navigation/path-planning family. Actions 32/33
share a vertical target-Y transition. New follow-up RE also identifies action
28 as a high-confidence **retry/acquire IQ slot** state: it waits 16-79 ticks,
tries to allocate an IQ descriptor when `ecd->iq < 0`, repeats itself on
failure, and returns to normal action `-1` once allocation succeeds.

Actions 26/27 are a paired IQ/AI-descriptor coordination lifecycle; actions
29-31 remain intentionally unnamed. See
`docs/re_pass5/ecd_actions26_33_followup.md`.

## Pass 6 structural recoveries

The AI/IQ working pool is now structurally recovered: **80 records of 0x80
bytes**, with JP routines `iq_reset_slots` (`0x80039410`), `iq_alloc_slot`
(`0x80039440`) and `iq_free_slot` (`0x800394C4`). `ECD.iq` stores the slot
index. Action 28 is therefore named descriptively as
`HYBRID_ECD_ACTION_RETRY_IQ_SLOT`. See `include/game/iq.h` and
`docs/re_pass6/iq_slot_pool.md`.

The POD model relocator at `0x80029DF4` is now promoted exactly. It relocates
three internal pointer tables, fixes four U/V pairs in every 0x1C-byte face,
and resolves the serialized material ID through the 0x14-byte MUF material
descriptor. See `include/game/model.h`, `include/game/material.h`, and
`docs/re_pass6/pod_model_relocation.md`.

`ecd_free` at `0x80033B90` and the adjacent pool-maintenance routines are
now promoted too. They prove `ECD +0x20` as the room-chain next pointer and
`Room +0x60` as the room-chain head. See
`docs/re_pass6/ecd_pool_lifecycle.md`.

`game_rand16` at `0x80032DD4` has also been reconstructed algebraically as a
two-seed modular generator using moduli 32749 and 32143. Its C candidate is a
useful compiler fingerprint because retail strength-reduces both divisions.
See `docs/re_pass6/game_rng.md`.


## Pass 7 actor/type dispatch recoveries

The actor hierarchy is now structurally visible in the matching tree. `ecd_update_all` begins at JP `0x8003466C`, iterates the active 234-entry ECD pool, calls `ecd_update_by_type`, relinks entities when their room changes, and frees records marked for deletion. The prior `0x80034670` boundary was four bytes late and has been corrected.

`ecd_update_by_type` (`0x800165B4`) is a switch over ECD IDs 6..209 using the pointer table at `0x80010000`. `ecd_init_by_type` (`0x80017738`) covers IDs 0..209 from the table at `0x800103B0`. The update table collapses to 25 distinct case targets and the init table to 15, strongly indicating large original C switches with many shared/default cases rather than dozens of separate source functions.

Three common AI update variants at `0x80050EEC`, `0x8005117C`, and `0x8005140C` sit below those type cases and above the signed 37-way ECD action state machine. See `docs/re_pass7/`.

## Pass 9 shared entity-script / FX runtime

The actor animation path has now resolved into a shared 4-byte entity-script
language rather than a simple frame table. Each entry is:

```c
typedef struct HybridEntityScriptEntry {
    s16 value;
    s16 param;
} HybridEntityScriptEntry;
```

For ordinary entries, `value >= 0` is the current animation/frame value and
`param` is its tick duration. Negative values are script controls: `-1` loops
to the script start, `-2` executes command opcode `param`, `-3` terminates the
scripted object, and `-4` rewinds one entry.

The 45-opcode command interpreter at JP `0x80018018` is now promoted exactly.
It is shared by normal ECD actors and a separate compact FX runtime rather than
being an ECD-only animation function. The compact FX system consists of **140
records of 0x24 bytes** at `0x800EBD20` and a **64-entry, 0x10-byte FX type
definition table** at `0x800874F4`. The FX type table ends exactly where the
210-entry ECD type-definition table begins at `0x800878F4`.

The corrected per-type actor animation matrix is JP **`0x80089B04`**. It is
indexed as `[ecd->type_id][ecd->anim]`, with 16 script pointers per ECD type.
The common character/flyer paths resolve IDs 92..101 directly to the surviving
developer archetypes Fast Flyer, Slow Flyer, Male, Female, Light Kop,
Fujichima, Boss, MaleX, Gundam and FemaleX.

Room linkage is now split into two proven lists: `Room +0x60` is the ECD
ownership/update chain, while `Room +0x64` is a heterogeneous render chain
containing visible ECD and FX records. `ECD +0x00` is the ECD next pointer in
that render chain; `ECD +0x20` remains the ECD-only room/update-chain pointer.

See `docs/re_pass9/` and the new headers `include/game/entity_script.h` and
`include/game/fx.h`.

## Compiler / assembler matching pipeline

The historical compiler has been validated as Sony PlayStation GCC 2.7.2 with
the core invocation `-O2 -G0 -mips1 -mcpu=3000 -msoft-float` for the matching
work completed so far. The compiler binary itself is **not distributed**.

Passes 34–36 added relocation-preserving object handling, allowing natural C to
reference real JP globals instead of embedding synthetic absolute addresses. A
small, opt-in compatibility layer also reproduces specific ASPSX indexed-symbol
expansions where the retail instruction stream proves Sony assembler behavior
differs from modern LLVM/GNU-compatible assembly.

Matching C is accepted only when the linked bytes match retail exactly and the
complete JP payload retains the canonical SHA-256. Compiler/assembler workarounds
are not used to disguise semantic mismatches.

Historical compiler and QEMU helper binaries are local validation inputs and are
excluded from the repository by policy and `.gitignore`.


## Repository layout

```text
asm/jp/                    named exact-matching assembly
asm/jp/game/evt/           individually split EVT handlers
config/jp_layout.csv       canonical JP address/range manifest
config/jp_functions.csv    promoted function catalog
config/jp_known_symbols.csv
config/jp_known_items.csv
config/compiler_candidates.csv
include/                   reconstructed target headers
src/decomp_candidates/     source-oriented C not yet in matching build
src/compiler_probes/       self-contained historical-compiler probes
tools/                     split/link/checksum/compiler/diff helpers
docs/re_pass4..re_pass16/ accumulated cross-build RE evidence
```

## Normal workflow

1. Identify and bound a Japanese function.
2. Recover its role/name from JP code plus cross-version evidence.
3. Promote it out of a baserom slice with `tools/gen_exact_module.py` and update `config/jp_layout.csv`.
4. `make verify` — the SHA-256 must remain exact.
5. Add a conservative C reconstruction under `src/decomp_candidates/`.
6. Test historical compilers once available locally.
7. Replace exact-word assembly with C only when the C object matches retail.
8. Keep EU/US/prototype/Virtuoso evidence documented rather than silently
   changing the Japanese implementation to resemble a later build.

## Accuracy rule

Descriptive names are promoted only where evidence supports them. Original
source names are distinguished from reverse-engineered descriptive names.
Unresolved fields remain `unk_*`/`param_*` rather than being guessed.

See `CONTRIBUTING.md`, `docs/TOOLCHAIN.md`, `docs/ROADMAP.md`, and
`docs/REFERENCES.md`.


## Pass 24 update

Four additional current-Clang leaves (68 bytes) now match exactly, raising exact C to 296 bytes while preserving the byte-identical linked payload. See `docs/re_pass24/`.

## Pass 25 update

The active focus moved to ASM-to-C conversion. Two additional exact-ASM routines
(32 bytes total) now build as natural matching C: `func_80049974` and
`CD_set_test_parmnum`. Exact C is now **328 bytes** and exact ASM is **458,460
bytes**; the complete source-only linked payload remains byte-identical. Pass 25
also adds readable semantic C for 17 short Psy-Q LIBGPU packet initializers that
remain linked as exact ASM because current Clang chooses different registers.
See `docs/re_pass25/`.

### Pass 27 SDK identity recovery
Recovered high-confidence Psy-Q LIBSPU/LIBSND/LIBCD identities for 14 exact-ASM functions (3,840 bytes) around the SPU allocator, VAB load/transfer path, and CD TOC path. Byte accounting is unchanged; no function is counted as exact C without a compiler byte match. See `docs/re_pass27/`.

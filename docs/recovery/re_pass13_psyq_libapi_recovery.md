# Pass 13 — Psy-Q / Sony kernel-library separation

Pass 13 expands the high-confidence separation of Sony/Psy-Q runtime code from
MotiveTime game code in the Japanese 5.877 executable.

## Evidence policy

Names in this pass were accepted only when the Japanese retail instruction body
and an independent Sony/Psy-Q library/API identity agreed. Direct BIOS veneers
are especially strong evidence because they encode both the BIOS table (`A0`,
`B0`, or `C0`) and function index literally in the four-instruction body.

The 1999 Sony library inventory is newer than Hybrid, so it is used as a symbol
and module-name reference rather than proof that Hybrid used that exact SDK
revision. The Japanese executable's own instructions remain authoritative.

## Corrected raw-veneer names

The first draft used several user-facing wrapper names for raw BIOS veneers.
The library inventory distinguishes these from the underlying `*2` exports.
Pass 13 therefore uses:

- `firstfile2` at `0x8006CA20` (not `firstfile`)
- `InitPAD2`, `StartPAD2`, `StopPAD2`, `PAD_init2` at
  `0x8006D254..0x8006D294`
- `InitCARD2`, `StartCARD2`, `StopCARD2` at
  `0x800857C0..0x800857F0`

The higher-level `firstfile`, `InitPAD`, `StartPAD`, `StopPAD`, `PAD_init`,
`InitCARD`, `StartCARD`, and `StopCARD` names remain available for their real
wrappers if/when those bodies are independently identified.

## Direct BIOS veneers promoted

The recovered set includes kernel/event/file/controller/card helpers such as:

- `LoadExec`, `_bu_init`, `_96_init`, `_96_remove`, `GetConf`, `SetMem`
- `OpenEvent`, `CloseEvent`, `TestEvent`, `EnableEvent`, `DisableEvent`
- `EnterCriticalSection`, `ExitCriticalSection`, `SetSp`, `GetSp`
- `open`, `lseek`, `read`, `write`, `close`, `format`, `firstfile2`,
  `nextfile`, `erase`
- `Krom2RawAdd`, `ChangeClearPAD`
- `InitPAD2`, `StartPAD2`, `StopPAD2`, `PAD_init2`, `PAD_dr`
- `SysEnqIntRP`, `SysDeqIntRP`, `ChangeClearRCnt`
- `ReturnFromException`, `ResetEntryInt`, `HookEntryInt`
- `DeliverEvent`, `WaitEvent`
- `GPU_cw`, `FlushCache`
- `exit`, `puts`, `strtoul`, `setjmp`, `strcat`, `strcmp`, `strncmp`,
  `strcpy`, `strncpy`, `strlen`, `memcpy`, `memset`, `memchr`, `printf`
- `_card_info`, `_card_load`, `_card_status`, `_card_wait`, `_card_write`,
  `_new_card`, `InitCARD2`, `StartCARD2`, `StopCARD2`

The exact addresses and module names are in `config/jp_functions.csv` and
`docs/re_pass13/psyq_libapi_symbols.csv`.

## `_patch_pad`

`0x8006D2DC..0x8006D344` is promoted as `_patch_pad` (104 bytes). The routine:

1. saves its caller state;
2. enters a critical section;
3. obtains the B0 table;
4. derives/stores PAD handler pointers and clears patch state;
5. calls `FlushCache`;
6. restores the saved return state.

This behavior agrees with the Sony LIBAPI `PATCH` module, which exports
`_patch_pad`, `EnablePAD`, and `DisablePAD`.

Two small indirect PAD functions immediately before `_patch_pad` remain
structurally present but intentionally unnamed. They are plausible members of
the same PATCH module, but Pass 13 does not assign `EnablePAD`/`DisablePAD`
until ordering/behavior evidence distinguishes them unambiguously.

## `_patch_gte`

`0x8006EDC8..0x8006EE34` is promoted as `_patch_gte` (108 bytes). It enters a
critical section, requests the C0 table, copies a 0x38-byte patch body from
`0x8006EE34..0x8006EE6C`, flushes the instruction cache, exits the critical
section, and returns. The copied patch body remains preserved as data rather
than being misclassified as normal executable source.

Sony library inventories independently identify `PATCHGTE` as exporting
`_patch_gte`.

## Exactness

All promotions in this document are exact assembly extracted from the
user-supplied Japanese executable. After the full Pass 13 changes, `make
verify` still reproduces the canonical SHA-256 exactly.

# Prototype executable xref follow-up — Pass 36

Canonical target remains Japanese Hybrid/Psalm 69 5.877.  The supplied prototype EXEs are historical evidence only.

## Alpha 2.1 camera/debug status cluster

Alpha strings and xrefs:

- `CAMERA X`     at Alpha VA `0x80010500`, referenced near `0x8002C6E4`
- `CAMERA Z`     at Alpha VA `0x8001050C`, referenced near `0x8002C718`
- `CAMERA Y`     at Alpha VA `0x80010518`, referenced near `0x8002C74C`
- `CAMERA ANG`   at Alpha VA `0x80010524`, referenced near `0x8002C780`
- `CAMERA ROOM`  at Alpha VA `0x80010530`, referenced near `0x8002C7B4`

All five belong to the same large Alpha debug/status renderer rooted in the `0x8002C118` region.  The adjacent loads expose camera/debug state globals, but retail-name backports are deferred until their JP access patterns are independently correlated.

## Alpha EVT debug hook

`ECD TEST OP` is at Alpha VA `0x80010D34` and is referenced by the tiny routine at `0x8003ADD0..0x8003ADF8`, which calls the Alpha debug text/output helper.  This is strong evidence for an ECD/EVT debug operation hook, but no retail function is renamed solely from this string.

## Alpha MainMan initialization diagnostic

`FAILED TO INIT MAINMAN ECD` is at Alpha VA `0x800126B4` and is referenced in `init_mainman_player_ecd` (`0x80051570`) from both the preconfigured-start and auto-start initialization branches (`0x80051620` and `0x800516B0`).  This independently confirms that MAINMAN and ECD are original development terminology.

## ASPSX indexed-symbol expansion

Sony GCC 2.7.2 emits symbolic indexed memory operands such as:

    lh $3,g_event_vars($2)

Sony ASPSX expands this through `$at`.  LLVM's MIPS assembler instead reuses the destination register, changing retail bytes.  Pass 36 adds an opt-in compatibility transform that expands the Sony form as:

    lui  $1,%hi(symbol)
    addu $1,$1,index
    lh   dst,%lo(symbol)($1)

This is assembler compatibility, not register-forcing C.  It is enabled only for byte-proven sections.

## Exact-C results

- `evt_var_threshold` `0x8003F664..0x8003F6E4` — 128 bytes exact C; requires the ASPSX indexed-symbol compatibility expansion.
- `evt_var_inc_threshold` `0x8003F780..0x8003F820` — 160 bytes exact C; normal relocation-preserving assembly is sufficient.

`evt_if_room_action_flags_lt_var` was reconstructed semantically and compiles to the correct size, but GCC reorders the `g_rooms` and `g_event_vars` loads versus retail.  It remains exact ASM.

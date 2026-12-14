# Hybrid (PlayStation) — decompilation and PC port

Unofficial reverse-engineering and preservation project for *Hybrid* (Psalm 69)
on PlayStation, plus a native PC runtime built from the recovered code.

Canonical target: Japanese retail 5.877 (`SLPS-01102`), `P69.EXE`.
SHA-256 `968f3ed561728c4212b44a3593fcf4d5331f9858a6a482e78ba8581bb5b32401`.

## Status

- Matching C: 229,424 of 458,788 bytes (50.0065%), 1,126 of 1,382 sections.
- PC port: R202. 24 new compilable C candidates in R202, 60 across R199-R202.
- Candidates are drafts. They are not exact matches and not behaviour-verified.

## Layout

| Path | Contents |
| --- | --- |
| `src/` | PC runtime: CPU, GPU, GTE, MDEC, CD, audio, pad, frontend |
| `new/` | Generated AOT helpers and port headers |
| `reference/` | Recovered PS1 C, `jp_layout.csv`, Pass 362 handoff |
| `decomp_drafts/` | Host-side drafts, not linked into the game |
| `tools/` | `generate.py` and the `decompilation/` toolkit |
| `tests/` | Oracles and unit tests |
| `reports/` | Per-revision evidence |
| `docs/revisions/` | Revision notes R183-R202, and the PC port changelog |

## Build

You need your own copy of `P69.EXE`. It is not in this repository.

    make BASEROM=/path/to/P69.EXE

Default output is `build/gcc/hybrid_pc`. Set `CC=clang` for a Clang build.
Needs `libcrypto`, `libdl`, `pthread` and `libm`.

## Legal

No retail executable, Sony compiler, Psy-Q SDK binary or extracted game asset is
distributed here. Game code remains the property of its rights holders. Project
tooling is MIT where stated. See `LICENSE`, `NOTICE`, `CREDITS.md`,
`THIRD_PARTY_NOTICES.md`, `SOURCE_PROVENANCE.md` and `RELEASE_COMPLIANCE.md`.

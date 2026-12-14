# Hybrid R179 — Historical compiler bridge and PS1 ABI candidate preparation

This tools/draft revision follows R178. No game runtime changes, new executable builds or strict matching-C promotions. R173 remains the PC runtime baseline; strict matching remains 229,424/458,788 bytes (50.0065389679%).

## Actual environment result

- Recovered `gcc-2.7.2-psx.tar.gz` from the user's Library. `cc1` SHA-256 matches R94 and R158/Pass 362 historical records: `0359379289db8e3904b8ed3b25b422ca631c8d71ab2f543d533c39ed2967764f`.
- Native execution fails here with `Exec format error`; no installed `qemu-i386`/`qemu-i386-static`. Package repository retrieval and external binary retrieval did not succeed. The source archive is not an executable runner. No historical C was compiled in R179.
- Pass 362's retained report proves this same binary previously ran on an i386-capable x86-64 host and was used with a Clang-based assembly pipeline. The full original `cc1psx_compile.py` and matching source tree are still not present in the R173 PC package. The R179 pipeline is an independent experimental bridge, not a verified reproduction of all historical flags or ASPSX behavior.

## New tools

`tools/historical_psx_adapter.py`: SHA-gates cc1, tries native execution then detected QEMU user runners (or explicit `HYBRID_I386_RUNNER`), preprocesses with freestanding MIPS Clang, calls historical cc1, transforms the emitted assembly using the recovered MASPSX snapshot, assembles using GNU MIPS AS if present (otherwise experimental Clang integrated assembler), links at the supplied address, checks the exact function extent, and writes provenance. Unresolved symbols fail; per-source `.symbols.json` maps explicit external names to addresses. A failed historical compile cannot fall back to modern C compilation. MASPSX is included with its license, copied from the user's stored archive. `--aspsx-version 2.86` and `--small-data 0` are initial experimental settings, not confirmed original settings. GP-relative code will need further compiler and assembler flag calibration. Linking an alias does not establish that the original compiler uses GP-relative addressing.

`tools/historical_matrix.json`: eight initial compiler profiles, including `-fno-strength-reduce` (known relevant to Pass 362). No assumption that all profiles are supported or match.

`tools/run_historical_sweep.py`: authenticates the retail executable and compiler, refuses a nonempty output directory, stops if the compiler cannot run, tests an existing empty-function C control, and requires at least one exact independently repeated control before running two additional matched C controls and seven previously reconstructed candidates. Results are ranked by the R174 byte comparator. Never promotes functions automatically.

All prior R174–R176 tools and reports are included. See the prior READMEs for their usage.

## Run on Linux Mint

The user already has the compiler archive. Extract it to a private path. On Linux Mint an x86-64 host may run the static i386 compiler directly. If necessary, install QEMU user-mode emulation and toolchain dependencies:

```sh
sudo apt update
sudo apt install qemu-user binutils-mipsel-linux-gnu clang lld
```

From the extracted R179 directory, adjust the paths to your actual files:

```sh
export HYBRID_CC1="$HOME/Downloads/gcc-2.7.2-psx/cc1"
chmod +x "$HYBRID_CC1"
python3 tools/historical_psx_adapter.py --probe preflight_local.json
python3 tools/run_historical_sweep.py \
  --cc1 "$HYBRID_CC1" \
  --baserom /path/to/P69.EXE \
  --layout /path/to/Hybrid_PC_R173/reference/jp_layout.csv \
  --out local_historical_results --jobs 4
```

Set `HYBRID_I386_RUNNER=/usr/bin/qemu-i386` only if native execution fails and QEMU is installed. The adapter otherwise auto-detects it. `HYBRID_MIPS_AS` can select the GNU assembler; `HYBRID_MASPSX` selects an alternate MASPSX script. The default bridge is experimental; if an exact control fails, inspect `build.log` and `candidate.provenance.json` rather than marking it matched. To isolate the initial controls, use `--controls-only`. Reuse a new output directory per sweep.

## Candidate work

R177's three rendering drafts are under `candidates/`. The four R178 entity routines are converted into freestanding C89 PS1-target drafts under `target_candidates/` with separate host/target ABI macros. Target versions use direct external calls and explicit link aliases instead of host runtime `H*` and callback arguments. Names and prototypes are reconstruction hypotheses. The original entry trampoline sets `gp = 0x8009d054` (LUI 0x800a followed by ADDIU -12204); the GP offsets 0x1574, 0x1768 and 0x17a0 map to 0x8009e5c8, 0x8009e7bc and 0x8009e7f4. No fixed register assumptions are made in the native target C.

All four compile and link at their intended addresses with modern Clang MIPS-I O2; none is an exact retail match. Shared function bodies retested with the same R178 controlled external-call oracle (512 cases per function per compiler, 4096 total). All pass under GCC and Clang with UBSan. This checks the shared bodies and host boundary adapter, not compiled target MIPS execution. The four routines are already included in R178 semantic progress (2,456 bytes), not newly recovered bytes. See `reports/target_candidate_diagnostic.json` and `reports/entity_{gcc,clang}.log`.

## Verification

`reports/bridge_verification.json` and `reports/bridge_test.log`: 20 checks passed, including real MASPSX + Clang assembly + linked-address byte comparison of an independently authored eight-byte assembly control, repeated assembly, explicit external call relocation, rejection of wrong address/invalid symbols/undefined relocations/wrong cc1, six C preprocessing checks and fail-closed handling of unavailable cc1. The assembly-only control is not historical C compilation. Historical `cc1` execution remains blocked. `reports/sweep_gate.log` demonstrates orchestration stops at preflight. No retail executables, generated retail bytes, compiler executable or game binaries are packaged.

To reproduce the entity host checks using private authenticated R173 AOT objects, run `REUSE_OBJECTS=1 tests/run_refactored_entity_oracle.sh PROJECT P69.EXE SLPS_011.02`. Omit the variable to generate and build fresh in the private project. To reproduce the bridge tests, use `python3 tests/verify_historical_bridge.py --cc1 "$HYBRID_CC1" --baserom /path/to/P69.EXE --layout /path/to/jp_layout.csv --out bridge_local.json`.

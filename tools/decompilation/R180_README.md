# Hybrid R180 — Recovered compiler execution and exact controls

The authenticated original PSX compiler `cc1` (SHA-256 `0359379289db8e3904b8ed3b25b422ca631c8d71ab2f543d533c39ed2967764f`) now executes in the current environment using Unicorn 2.1.4 built from the user's stored `unicorn-master(1).zip`. Native i386 execution remains unavailable. QEMU source was recovered but requires dependencies not present here (including GLib development files).

## Reproduction

Extract the user's compiler and Unicorn archives separately. From this toolkit:

```sh
./tools/build_unicorn_x86.sh /path/to/unicorn-master
export PYTHONPATH=/path/to/unicorn-master/bindings/python
export LIBUNICORN_PATH=/path/to/unicorn-master/build-hybrid-x86
export HYBRID_I386_RUNNER="$PWD/tools/cc1_i386_runner.py"
export HYBRID_CC1=/path/to/gcc-2.7.2-psx/cc1
python3 tools/run_r180_batch.py --cc1 "$HYBRID_CC1" \
  --baserom /path/to/P69.EXE --layout /path/to/R173/reference/jp_layout.csv \
  --out r180_local --jobs 4 --single-profile
```

The output directory must be empty. Omit `--single-profile` to try three flag profiles. The historical adapter can alternatively use native i386 or QEMU. The wrapper is a limited, deterministic Linux ABI implementation for this one exact compiler; it does not implement general Linux process execution. Its guest file access is limited to an explicit input, output and virtual scratch files. Time, memory and instruction limits apply; unsupported system calls stop execution. Some single-process libc bookkeeping calls are stubbed. It is not a general-purpose sandbox or a security boundary. Only use it with the authenticated compiler and trusted project inputs.

## Results

The verified single-profile run uses `-O2`, MASPSX 2.86 with G8, Clang integrated assembler (MIPS-I) and LLD. All three already-matched C controls reproduced retail byte-for-byte twice: `auto_leaf_8006c8b8` (8 B), `auto_leaf_80027db4` (24 B), `stream_read_u8` (28 B). The seven R177/R178 drafts all compiled and linked but differ from retail. Two R177 drafts required C89 declaration reordering; these are in `c89_render_candidates/`. They are not newly behavior-tested here. The explicit GP argument in the bordered quad draft is still a diagnostic approximation. No strict C promotions are claimed. The initial broader matrix timed out before completing, and the two original C99-style drafts failed historical parsing. The final complete single-profile run was performed after correcting those declarations and adding runner input/output bounds. Six runner checks pass. See `reports/r180/summary.json`, per-case reports, and `reports/r180_runner_tests.json`.

The assembler flags are not established for every function. Exact controls do not prove universal correctness of the emulated compiler or the whole historical toolchain. No independent native i386 A/B comparison was performed. No executable, proprietary compiler binary, Unicorn build binary or retail executable is bundled. Existing R173 runtime and game binaries remain unchanged. Strict matching C remains 229,424/458,788 bytes (50.0065%). The previously validated 4,212 semantic C bytes are not counted toward strict matches.

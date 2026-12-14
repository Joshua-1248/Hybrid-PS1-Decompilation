# R97 — Model wrappers and subdivided ECD geometry

Baseline R96. Three complete original JP code ranges, 4,000 original bytes
(1,000 retained instruction sites) manually reconstructed into structured C:

* [8002e0ac,8002e4f8), 1,100 bytes: ECD model wrapper. Original 81-unit
  depth threshold, direction quadrant, three lighting modes, fixed-point
  color matrix, 1536 floor on the selected blue matrix component, model
  scale attenuation (220/256), model frame selection and common dispatch.
* [8002dc44,8002e0ac), 1,128 bytes: model setup wrapper. Original guest
  stack arguments, angle accumulator, camera projection, rotation and light
  matrices, per-channel lighting, nonuniform scale, signed quadrant division,
  fog/back-color state and geometry offset restore.
* [8002cd68,8002d454), 1,772 bytes: subdivided ECD geometry. Nine vertices
  form four textured quads; optional sector-derived Y, entity exception 91,
  original palette/light mode, texture-page bit selection, signed fixed-point
  extents, sequential GTE rotation and projection, exact rejection masks,
  texture subdivision, and shared FT4 clipping/packet emission. The original
  renderer's color state is restored. Calls the original 8002fd7c function,
  not a parallel renderer. Shared staging header contains common guest
  memory, lighting and original library call helpers.

## Verification

GCC and Clang each: 512 ECD model wrapper, 512 model setup, 512 subdivided
ECD geometry cases = 3,072 new differential comparisons. Additionally 512
R96 ECD primitive regression cases per compiler = 1,024 regression tests.
All pass. RAM, scratchpad, GTE registers and count, projection tags, HI/LO,
SP, preserved registers, observed v0 and model boundary arguments compared.

Each compiler: 312 ECD model submissions, 184 depth rejections, 16 full
buffers; 512 model setup submissions; 255 subdivided ECD cases emitted
842 actual FT4 packets, including 73 partial submissions, 225 non-emitting
cases, 16 full buffers and 16 missing textures. Synthetic game Q16 sin and
Psy-Q Q12 sin/cos tables permit varied rotation; not authenticated retail
data. Four lighting/flag modes, varied orientations, screen offsets, signed
angles, depth, camera offsets, dimensions and scale are exercised. The
subdivided geometry test uses the real retained AOT quad emitter and original
matrix calls. The model tests intercept 8002a1fc (frame selection) and
8002a304 (model pipeline) on both paths, recording argument registers, three
stack arguments and return PC, then returning a deterministic sentinel.
These are explicit test seams; the model pipeline and frame selection internals
are not validated by these tests. In production-intended draft code the calls
remain actual AOT dispatch. No seam is present in production source or binary.

Test runner is Linux x86-64/glibc-specific, uses private temporary copies of
the hash-pinned R93 executable and synthetic fixtures. Reproduce:

```
python3 tools/test_retained_rendering_oracle.py --compiler gcc
python3 tools/test_retained_rendering_oracle.py --compiler clang
python3 tools/test_retained_ecd_oracle.py --compiler gcc
python3 tools/test_retained_ecd_oracle.py --compiler clang
```

No fresh original EXE authentication, historical C matching, hardware
verification, live campaign replay or production dispatch integration is
claimed. Not all caller-saved registers, pathological inputs, arbitrary
memory aliasing, traps and interrupt timing have been tested. Existing R93
GCC and Clang production executables remain byte-identical. R97 source is
staged only; no new production executables have been built. Private P69.EXE,
complete historical source/build workflow and historical matching compiler
are still required. The old release files remain as historical records.

## Inventory

Historical matching C: 229,424/458,788 (50.0065389679%), unchanged.
19 complete staged ranges / 15,168 bytes; 237 unstaged ranges / 214,196 bytes.
Focused rendering window: 17/24 staged, 14,580/33,736 bytes (43.22% by bytes).
7 focused ranges remain unstaged / 19,156 bytes. No promotion to matching C.
Next: 8002a0fc (256-byte model pipeline section, retained micro coverage
absent), 8003213c (1,236-byte flat subdivision), 8002e88c (1,684-byte overlay),
80032610 (1,988-byte textured subdivision), 8002ef20 (2,088 bytes),
8002a304 (4,136-byte shared model renderer), 80030224 (7,768-byte room renderer).

# Hybrid PC R86 — Model scratchpad projection metadata

Baseline R85. The original Japanese model pipeline at 0x8002a304 projects
vertices in triples at 0x8002a52c, with SWC2 writes at 0x8002a558/55c/560
into scratchpad starting at 0x1f800020. The original face writers use
ordinary LW/SW to copy projected coordinates into F3/F4/G3/G4/FT3/FT4/
GT3/GT4 packets. R85 lost metadata at both boundaries.

R86 scopes scratchpad tags to those original projection stores, clears
unused tail tags at the first projection store for a new model, and
propagates only fresh positive or saturation tags for 28 authenticated
SXY writes. Validate live source index/pointer, exact scratchpad base,
source bytes, destination register/offset, and value, with IRQ/bootstrap
exclusion. Other writes invalidate tags. The normal runtime and fast
Micro-Optimized RAM writes share one helper. No coordinate-based matching,
inferred Z or guest memory changes. Existing bounded cache and snapshot
format unchanged; collisions fail closed. The option-disabled path
continues to use original coordinates. The enhancement corrects eligible
all-front saturated model geometry, not all model clipping.

Controlled tests execute the original projection loop and F4 emitter.
Fresh R85 runtime compiled from the R85 archive linked to original cached
AOT/device objects for baseline. With Geometry Crack Fix enabled, R85
rejects the saturated test quad (0 native/high-resolution pixels); R86
renders 26240/104960 pixels in native/640x480. Same with Micro-Optimizations.
All four disabled cases and ordinary all-front test coverage are identical
to R85. 32 original face emissions (8 formats x 2 fix states x 2 micro
states) validate raw coordinate identity and tags; 252 individual copy
site checks cover same-coordinate/different-depth provenance, invalidated
and stale tags, disabled fix, invalid base, IRQ, mismatched word,
destination, and unrelated write. New model tail invalidation tested.

Parallel decompilation: 408-byte gpu_emit_world_line (0x8002e664) staged as
semantic C. 1024 differential comparisons per compiler; 448 emitted,
448 depth-rejected, 128 buffer-full. Full RAM, GTE data/control, GTE command
count, tags, HI/LO, stack and return agree. No dispatch integration and no
historical compiler match. Nine staged routines total 3008 original ASM bytes;
Pass 362 matching-C metric remains historical 229424/458788 (50.0065%).

The original Japanese executable was authenticated by SHA-256
968f3ed561728c4212b44a3593fcf4d5331f9858a6a482e78ba8581bb5b32401.
No retail executable, disc assets, user saves or build cache bundled.
Runtime and all four Micro-Optimization objects rebuilt for each compiler
at project release flags, linked with unchanged recovered AOT/device objects.
This is an incremental build; not a full clean AOT rebuild. Existing
nonfatal warnings in GCC runtime compilation are retained in the log.

Remaining: actual model near-plane clipping and original face culling;
other ECD rendering paths not audited in this revision; exact screenshot
poses, real campaign visual results, hardware GPU performance and full
Quickload replay not tested. Neither the geometry defect as a whole nor
historical matching decompilation is declared complete.

Reproduce targeted tests with the normal build workflow and a private
Japanese retail executable:

```
make all CC=gcc BUILD=build/gcc BASEROM=/path/to/P69.EXE
make CC=gcc BUILD=build/gcc build/gcc/test_r86_model_tags build/gcc/test_r86_decomp
build/gcc/test_r86_model_tags
build/gcc/test_r86_decomp /path/to/P69.EXE
```

Repeat with CC=clang BUILD=build/clang. For a direct baseline comparison,
compile the same model test with -DBASELINE and link to unchanged R85
runtime and Micro-Optimization objects instead of R86.

Both final builds passed all 21 selected prior regression suites, plus
new model provenance and world-line tests. See per-compiler logs.

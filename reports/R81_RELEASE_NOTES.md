# Hybrid PC R81 — Opaque untextured oversized geometry

Baseline R80. Extend the existing authenticated integer-coordinate
fallback to opaque flat/Gouraud room/model polygons, not merely textured
ones. Preserve the already-supported textured path, existing fully tagged
path, default-off rendering, masking/clipping and rejection of untextured
blending and unsafe coordinates. No new guessed depth or broad screen fill.

Both compilers: 384 controlled flat/Gouraud cases, covering horizontal and
vertical size limits, native and enhanced resolution, True Color, fix-off,
blended, unrelated, stale, saturated and noncanonical inputs. The actual
JP black quad emitter at 0x8003207c, tested against a red background with
its tags deliberately erased, draws zero pixels under R80 even with the
fix ON, versus 26,240 native and 104,960 at 640x480 in R81. Both micro AOT
settings tested. R80 comparison compiled the exact R80 GPU source/header
against unchanged retained build objects. The R78--R80 crack tests,
GPU/raster tests, R74 distance and R75 fog tests pass on both compilers.

Parallel reconstruction: two unpromoted C drafts (264 + 324 original
bytes), 1,024 controlled original-AOT differential cases each per compiler;
all pass, including strict vs inclusive boundary handling. R79/R80 drafts
also pass 512/1,024 comparisons. Total 836 original ASM bytes staged,
3,584 differential cases per compiler across the four drafts. No live
integration or historical matching-compiler certification. Historical
Pass 362 matching C remains 229,424/458,788 (50.0065%).

Both compilers recompiled the changed GPU dependency and relinked with
retained verified R80 build objects. No clean rebuild of all AOT sources
claimed. Test code has nonfatal formatting warnings, including inherited
misleading-indentation warnings. Exact screenshot room, camera pose,
physical GPU and live campaign visuals remain unverified. Geometry
never emitted by the original guest is outside this repair. Red Book
synchronization is unchanged. No retail assets or build caches included.

# Hybrid PC R80 — Lost-projection-tag geometry recovery

Baseline: R79. R79 required all three projection tags for oversized
triangle recovery. Original room packets can retain their authenticated
DMA header marker but lose projection tags after normal RAM stores. The
R80 enhancement accepts such textured room/model triangles if all raw
SXY coordinates are canonical signed values strictly between -1024 and
1023, avoiding the saturation endpoints. No depth is synthesized. Fully
tagged R79 behavior remains; unverified, expired, rewritten and unrelated
packets are rejected. True blended STP and zero texels retain rejection
in previously oversized semi-enabled triangles. Existing clipping,
masking, raster paths and original default-off limits remain.

Both compilers: 288 controlled raw/partial metadata, saturation,
noncanonical, unrelated/stale, transparent and fix-off cases passed;
four original JP room-emitter cases with deliberately erased SXY tags
passed. R79 actual binary objects with Geometry Crack Fix ON drew zero
pixels in this same fixture; R80 draws 26,240 native and 104,960 640x480
pixels, with Micro-Optimizations OFF or ON. Earlier R79/R78 and R30
geometry, GPU/raster, 400 native distance, 225 GTE color and R75 fog
regressions pass. R79's earlier untagged-polygon fixture expectation was
updated because the authenticated integer fallback is intentionally new.

Parallel C: added a separate 56-byte original GTE NCLIP predicate draft
at 0x80029d6c. 1,024 original-AOT-vs-C comparisons per compiler pass,
including full RAM, GTE registers, stack and return value. The previous
192-byte black quad draft's 512 comparisons also pass. Total staged
248 ASM bytes are NOT promoted into matching C or live dispatch. The
historical Pass 362 matching count remains 229,424/458,788 (50.0065%);
no historical compiler proof or full matching source tree recovered.

Both GCC and Clang compiled changed GPU source and relinked against
retained R79 build objects. Verified the cached R79 executables' hashes
matched the baseline archive and source directories matched except for
the two intentional rendering edits. No full clean recompile claimed.
Original reference and AOT generators untouched. No actual physical GPU,
current live campaign, exact screenshot room or camera pose tested. The
fallback does not recover geometry never submitted or ambiguously
saturated coordinates with lost tags. Red Book sync remains unresolved.
No retail assets, build caches or previous ZIPs in the release.

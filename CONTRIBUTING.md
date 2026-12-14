# Decompilation conventions

- Japanese 5.877 is the primary matching target.
- Never change code merely to resemble EU/US 6.03; later versions are evidence, not the JP source baseline.
- Preserve duplicate functions when the binary contains duplicates.
- Mark guessed names/fields explicitly until evidence confirms them.
- Every matching change must keep `make verify` green.
- Do not commit or distribute baserom executables or extracted copyrighted assets.
- Keep tool/library attribution and provenance in notes when external references are introduced.

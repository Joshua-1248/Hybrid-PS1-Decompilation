# Reference builds and tooling

## Canonical matching target

- Hybrid Japanese retail 5.877 (`SLPS-01102`), dated 1997-10-20.
- User supplies `P69.EXE`; it is never committed or included in release archives.

## Comparison/evidence builds

The RE notes also use user-supplied European/USA retail executables, two Psalm 69/Hybrid prototypes, regional boot loaders, Russian localization derivatives, and Virtuoso DOS/3DO material. These are evidence for names, format evolution, and function ancestry; they do not replace Japanese retail as the byte-matching target.

## Public decompilation tooling references

- decompals/old-gcc: reproducible historical GCC families, including PSX-targeted builds.
- maspsx: Psy-Q/ASPSX-compatible assembly conversion used by PS1 matching projects.
- LLVM/Clang/LLD: currently used only for exact `.word` assembly/linking and host-side bootstrap verification.

No Sony SDK/compiler binaries are distributed by this project.

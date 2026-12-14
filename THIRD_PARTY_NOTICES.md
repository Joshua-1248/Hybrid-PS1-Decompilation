# R40 addendum — Enhanced OpenGL blend and mask compute

The new destination snapshot packing, mask bitset, compact span optimization and GLSL blend logic are original host-side code written for this project, using the installed OpenGL system API via the existing SDL2 resolver. No additional third-party shaders, rendering engines, SDK headers, libraries or driver binaries are imported or redistributed. All previous licenses, attribution and rights caveats below remain in force.

# R37 addendum — Enhanced-resolution OpenGL compute

`new/gl_high.inc` and `new/gl_high_bridge.h` are newly written host-side rasterization and transfer logic for Hybrid PC. The native DMA capacity and packing changes are also original host code. No external shader, rendering engine, loader, SDK header, runtime library or graphics driver is imported or redistributed. The dynamically resolved OpenGL and SDL2 system API dependency and all previous attributions, licenses and commercial game rights caveats remain in force.

# R34 addendum — Persistent VRAM

The new band-cache, write-through GLSL and buffer synchronization logic in `new/gl_primitives.c` is original host code. No additional third-party library, loader, driver or shader source is imported or redistributed. Existing SDL2, OpenGL and other notices and commercial game rights caveat remain in force.

# R33 addendum — Native triangle compute

The new GLSL compute shader and OpenGL ABI loader in `new/gl_primitives.c` are newly written for Hybrid PC; no external renderer or shader code was imported. They call the installed OpenGL implementation through SDL2's existing runtime function resolver. The OpenGL 4.3 API and memory barrier documentation (reference only): https://registry.khronos.org/OpenGL/ and https://wikis.khronos.org/opengl/GLAPI/glMemoryBarrier . No SDK headers, GPU driver or library binaries are redistributed. All R32 and earlier notices remain applicable. The rights caveat for commercial game-derived material is unchanged.

# Third-party notices — R32 OpenGL presentation

All existing R31 reference sources and historical documentation are retained unchanged. No new third-party renderer implementation, shader source, engine code, game assets, SDK headers, or graphics-driver binaries are bundled. The new host code calls SDL2's dynamically loaded APIs and selects SDL's installed OpenGL/OpenGL ES renderer. SDL2 remains an external system dependency; OpenGL/OpenGL ES drivers are supplied by the operating system or GPU vendor. The project does not implement or claim certification of the OpenGL standard.

## SDL2

Simple DirectMedia Layer (SDL), copyright (C) 1997-2025 Sam Lantinga and contributors. SDL2 is distributed under the zlib license. Upstream project and license: https://www.libsdl.org/license.php and https://github.com/libsdl-org/SDL. Existing `src/sdl2_abi.h` is a minimal ABI declaration subset, not a redistributed SDL implementation; R32 adds API declarations and numeric constants only. The upstream license is reproduced below for attribution.

This software is provided 'as-is', without any express or implied
warranty.  In no event will the authors be held liable for any damages
arising from the use of this software.

Permission is granted to anyone to use this software for any purpose,
including commercial applications, and to alter it and redistribute it
freely, subject to the following restrictions:

1. The origin of this software must not be misrepresented; you must not
   claim that you wrote the original software. If you use this software
   in a product, an acknowledgment in the product documentation would be
   appreciated but is not required.
2. Altered source versions must be plainly marked as such, and must not be
   misrepresented as being the original software.
3. This notice may not be removed or altered from any source distribution.


## OpenGL / OpenGL ES

OpenGL is a registered trademark of Hewlett Packard Enterprise, used here only to identify the graphics API. See https://www.khronos.org/legal/trademarks and https://registry.khronos.org/OpenGL/. No Khronos specification or header is redistributed and no affiliation, endorsement or conformance certification is claimed. The installed graphics driver retains its own license (Mesa, NVIDIA, AMD, Intel, etc.).

## Existing dependencies and game material

The existing dynamically linked OpenSSL libcrypto dependency remains unchanged; consult https://www.openssl.org/source/license.html for the installed version's terms. No SDL2, OpenSSL, Mesa or vendor runtime binaries are bundled. Existing original game/decompilation provenance stays in `reference/`, `README.md` and historical reports; this notice does not grant redistribution rights over the commercial game or third-party code. Use the owner's original authenticated Japanese 5.877 P69.EXE and disc assets locally. No original executable, disc data, BIOS ROM, music, generated AOT source, or saved state is included in this archive. Any broader public distribution of reverse-engineered game material requires its own rights review.

## R41 addendum
The exact enhanced upload cache, range planner and tests are original host-side implementations, using the already documented OpenGL buffer API. No new third-party source, header, binary or license dependency was introduced. Existing notices and rights limitations apply unchanged.

## R42 addendum
The tagged perspective shader, guarded interpolation and corresponding tests are original host-side implementations of the existing CPU enhancement. The implementation uses the previously documented OpenGL compute API and GLSL language; no third-party shader source, headers, graphics driver or new library is redistributed. Original licensing and asset restrictions remain in force.

## R65 addendum
New host MDEC device based on published PSX-SPX MDEC hardware documentation (https://psx-spx.consoledev.net/macroblockdecodermdec/). The user-supplied DuckStation source was consulted as a behavioral reference; its implementation is not bundled. Startup translation derives from the owner's authenticated Japanese retail executable using the existing project instruction-lowering code. No new third-party runtime library or movie asset is bundled. Prior rights and dependency notices remain applicable.

## R71 addendum — SPU Gaussian coefficient data
The 512 numerical PlayStation hardware interpolation coefficients in `new/spu_gaussian.h` are transcribed from the user-supplied DuckStation `src/core/spu.cpp` table (https://github.com/stenzek/duckstation). The scalar interpolation and block-history integration are locally written; no DuckStation executable, SIMD implementation, or other upstream source is included. The fixed-point formula was checked against that behavioral reference and PSX-SPX hardware documentation (https://psx-spx.consoledev.net/soundprocessingunitspu/). Prior notices remain applicable.

## R105 addendum — Native DMA residency and profiling
The new long-run planner, existing compute integration modifications, host raster counters and tests are independently written for this project. DuckStation (stenzek and contributors, https://github.com/stenzek/duckstation) was an architectural reference; the supplied archive identifies CC BY-NC-ND 4.0. No DuckStation renderer implementation is imported in R105. The prior R71 numerical coefficient attribution is retained and explicitly flagged for review. See SOURCE_PROVENANCE.md, CREDITS.md and RELEASE_COMPLIANCE.md. No claim of public distribution clearance is made.

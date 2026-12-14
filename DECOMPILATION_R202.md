# R202 — Twenty-four additional compilable ASM reconstruction candidates

Twenty-four new dedicated C candidates cover 41,544 Japanese retail bytes. All compiled and linked with authenticated GCC 2.7.2 PSX, MASPSX and Clang/LLD. No exact matching or behavioral validation is claimed. Original ASM remains authoritative. Purposes and prototypes are provisional.

| Function | Provisional purpose | Retail bytes | Best latest-source compiled bytes | Aligned instruction edits |
|---|---|---:|---:|---:|
| `auto_func_800209cc` | Entity and room spatial processing | 1416 | 1520 | 223 |
| `auto_func_80043148` | Level and intermission flow | 2096 | 2092 | 306 |
| `auto_func_800596dc` | Display/menu sequence | 2464 | 2340 | 355 |
| `auto_func_8005b9d8` | Textured HUD drawing | 1020 | 824 | 178 |
| `auto_func_8006476c` | Geometry helper | 1148 | 1140 | 231 |
| `auto_large_80053630` | Memory-card/menu workflow | 3452 | 3304 | 596 |
| `auto_leaf_80024f94` | Entity/game state update | 2756 | 2648 | 331 |
| `auto_trap_8005647c` | GPU packet drawing | 1512 | 1624 | 412 |
| `auto_trap_8005b05c` | Animated display sequence | 1724 | 1728 | 246 |
| `auto_trap_8006039c` | Collision and impact handling | 1848 | 1804 | 249 |
| `auto_trap_800617f4` | Entity movement and spatial tests | 1368 | 1488 | 292 |
| `auto_trap_80062e08` | Spatial/collision query | 1084 | 1088 | 184 |
| `auto_trap_80063244` | Collision and impact handling | 1440 | 1476 | 267 |
| `ecd_alloc` | Entity allocation and initialization | 1356 | 1760 | 418 |
| `ecd_update_all` | Global entity update and maintenance | 1768 | 1824 | 319 |
| `evt_module_pre_nop_pre_p37_000` | Event module loading and initialization | 3976 | 4360 | 879 |
| `putdispenv` | Display environment setup | 1192 | 1156 | 237 |
| `rotmatrix` | Fixed-point rotation matrix | 656 | 560 | 198 |
| `rotmatrixyxz` | Fixed-point YXZ rotation matrix | 656 | 556 | 209 |
| `split_80037f80` | Entity damage/effects processing | 1476 | 1444 | 258 |
| `split_8003b71c` | Entity state and geometry processing | 1372 | 1396 | 217 |
| `split_8003c638` | Nearby room/impact entity processing | 1768 | 1640 | 333 |
| `xbuild_80066574` | Geometry/record processing | 2084 | 3160 | 627 |
| `xbuild_80066d98` | Geometry/record processing | 1912 | 2588 | 856 |

52 historical compiler attempts, 51 successful nonmatching builds, one runner-limit failure. A second additional target has an unresolved incoming register dependency and was not submitted to compilation. Both are retained separately as incomplete and not included in the 24-function total.

R199–R202 combined: 60 newly compilable candidates covering 84,360 retail bytes. This is draft coverage, not matching progress or an assertion of behavioral equivalence. Matching inventory stays 1,147 C and 235 ASM ranges, 235,348/458,788 bytes (51.2978%). The 284 hardware-only wrapper bytes remain excluded. No runtime changes, full historical relink, or fresh Linux binary builds. See reports/decompilation/r202/generation_notes.md and summary.json for provenance and limitations. All R201 archive entries retained.

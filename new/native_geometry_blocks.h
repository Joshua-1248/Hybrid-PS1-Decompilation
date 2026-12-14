#ifndef HYBRID_NATIVE_GEOMETRY_BLOCKS_H
#define HYBRID_NATIVE_GEOMETRY_BLOCKS_H
#include "runtime.h"
#include <stdint.h>
/* R116: semantic geometry loops, integrated at original AOT block boundaries.
 * Each successful call consumes exactly one original block. No guest interrupts,
 * scheduler checks, or frame yields are skipped. Ineligible states use AOT.
 * Derived from the staged model/room C and authenticated JP instructions. */
int native_geometry_block(H *h);
void native_geometry_stats(uint64_t counts[5]);
void native_subdivision_stats(uint64_t counts[4]);
void native_flat_stats(uint64_t counts[4]);
void native_model_face_stats(uint64_t counts[4]);
void native_gouraud_stats(uint64_t counts[4]);
void native_model_traversal_stats(uint64_t counts[6]);
void native_model_setup_stats(uint64_t counts[19]);
void native_room_grid_stats(uint64_t counts[30]);
void native_room_lighting_stats(uint64_t counts[57]);
void native_room_surface_stats(uint64_t counts[49]);
void native_room_wall_grid_stats(uint64_t counts[20]);
void native_room_stats(uint64_t counts[21]);
void native_room_finish_stats(uint64_t counts[21]);
#endif

/*
 * Source-oriented reconstruction of JP 0x80044560.
 *
 * Retail computes squared distance in the X/Z plane. This candidate is kept
 * outside the matching build until the historical compiler reproduces the
 * original multiply scheduling/register allocation.
 */
#include "hybrid_types.h"

s32 distance_squared_2d(s32 x1, s32 z1, s32 x2, s32 z2)
{
    s32 dx = x2 - x1;
    s32 dz = z2 - z1;
    return dx * dx + dz * dz;
}

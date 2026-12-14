#include "hybrid_types.h"

/* squared distance between (x0,y0) and (x1,y1) */
s32 func_80044560(s32 x0, s32 y0, s32 x1, s32 y1)
{
    s32 dx = x1 - x0;
    s32 dy = y1 - y0;
    return dx*dx + dy*dy;
}

/* Inclusive unsigned angle interval, including intervals that wrap through zero. */
#include "hybrid_types.h"

s32 func_8004446C(u32 start, u32 end, u32 angle)
{
    s32 result;
    if (end < start) {
        if (angle >= start)
            goto inside;
        else
            goto check_end;
    } else if (angle < start) {
        goto outside;
    }
check_end:
    if (end < angle)
        goto outside;
inside:
    result = 1;
    goto done;
outside:
    result = 0;
done:
    return result;
}

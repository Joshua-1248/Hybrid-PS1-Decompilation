#include "hybrid_types.h"

/* Increment a packed-BCD byte (e.g. a CD minute/second/sector field). */
s32 auto_static_8001bdfc(s32 bcd)
{
    s32 next;

    if ((bcd & 0xF) == 9) {
        next = (bcd & 0xF0) + 0x10;
    } else {
        next = bcd + 1;
    }
    return next & 0xFF;
}

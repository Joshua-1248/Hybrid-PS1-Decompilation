#include "hybrid_types.h"
u16 stream_read_u16le(u8 **cursor) {
    u8 *p;
    u32 lo, hi;
    p = *cursor;
    *cursor = p + 1;
    lo = p[0];
    *cursor = p + 2;
    hi = p[1];
    return (u16)(lo | (hi << 8));
}

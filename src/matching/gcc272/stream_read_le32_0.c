#include "hybrid_types.h"
u32 stream_read_le32_0(u8 **cursor) {
    u8 *p;
    u32 value, b1, b2, b3;
    p = *cursor;
    *cursor = p + 1;
    value = p[0];
    *cursor = p + 2;
    b1 = p[1];
    *cursor = p + 3;
    b2 = p[2];
    *cursor = p + 4;
    b3 = p[3];
    value |= b1 << 8;
    value |= b2 << 16;
    value |= b3 << 24;
    return value;
}

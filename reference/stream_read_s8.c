#include "hybrid_types.h"
s8 stream_read_s8(u8 **cursor) {
    u8 *p = *cursor;
    *cursor = p + 1;
    return *(s8 *)p;
}

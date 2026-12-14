#include "hybrid_types.h"
u8 stream_read_u8(u8 **cursor) {
    u8 *p = *cursor;
    *cursor = p + 1;
    return *p;
}

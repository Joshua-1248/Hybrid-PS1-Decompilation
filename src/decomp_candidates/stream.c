/*
 * Source-oriented reconstruction of the six stream readers.
 *
 * This file is intentionally NOT part of the matching build yet.  The exact
 * retail instructions live in asm/jp/stream_readers.s until the original C
 * compiler/version and flags are identified and a C translation matches.
 */
#include "stream.h"

s8 stream_read_s8(u8 **cursor) {
    u8 *p = *cursor;
    *cursor = p + 1;
    return *(s8 *)p;
}

u8 stream_read_u8(u8 **cursor) {
    u8 *p = *cursor;
    *cursor = p + 1;
    return *p;
}

s16 stream_read_s16le(u8 **cursor) {
    u8 *p = *cursor;
    *cursor = p + 2;
    return (s16)(p[0] | (p[1] << 8));
}

u16 stream_read_u16le(u8 **cursor) {
    u8 *p = *cursor;
    *cursor = p + 2;
    return (u16)(p[0] | (p[1] << 8));
}

u32 stream_read_le32_0(u8 **cursor) {
    u8 *p = *cursor;
    *cursor = p + 4;
    return (u32)p[0] | ((u32)p[1] << 8) | ((u32)p[2] << 16) | ((u32)p[3] << 24);
}

u32 stream_read_le32_1(u8 **cursor) {
    u8 *p = *cursor;
    *cursor = p + 4;
    return (u32)p[0] | ((u32)p[1] << 8) | ((u32)p[2] << 16) | ((u32)p[3] << 24);
}

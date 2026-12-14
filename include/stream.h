#ifndef HYBRID_STREAM_H
#define HYBRID_STREAM_H

#include "hybrid_types.h"

s8  stream_read_s8(u8 **cursor);
u8  stream_read_u8(u8 **cursor);
s16 stream_read_s16le(u8 **cursor);
u16 stream_read_u16le(u8 **cursor);
u32 stream_read_le32_0(u8 **cursor);
u32 stream_read_le32_1(u8 **cursor);

#endif

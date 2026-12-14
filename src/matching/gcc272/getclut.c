#include "hybrid_types.h"
u16 GetClut(s32 x, s32 y) {
    return (u16)((y << 6) | ((x >> 4) & 0x3f));
}

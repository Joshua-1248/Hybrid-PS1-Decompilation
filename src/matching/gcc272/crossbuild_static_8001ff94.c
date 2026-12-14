#include "hybrid_types.h"
s32 crossbuild_static_8001ff94(void *p, s32 bit) {
    u32 mask, value;
    mask = 1u << bit;
    value = *(volatile u32 *)((u8 *)p + 0x40);
    return -((value & mask) == 0);
}

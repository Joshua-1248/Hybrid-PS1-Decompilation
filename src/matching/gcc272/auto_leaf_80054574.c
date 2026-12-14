#include "hybrid_types.h"
s32 auto_leaf_80054574(void *unused, u8 *p) {
    return *(s16 *)(p + 8 + ((u32)p[2] << 1)) < 0;
}

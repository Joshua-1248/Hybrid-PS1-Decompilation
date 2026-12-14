#include "hybrid_types.h"
void crossbuild_static_8004d770(u8 *p) {
    u8 value = p[0x62];
    *(s16 *)(p + 0x4e) = 0;
    p[0x62] = value & 0x7f;
}

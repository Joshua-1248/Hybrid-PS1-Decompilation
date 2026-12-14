#include "hybrid_types.h"
void SetLineG3(void *vp) {
    u8 *p = (u8 *)vp;
    p[3] = 7;
    p[7] = 0x58;
    *(u32 *)(p + 0x1c) = 0x55555555u;
}

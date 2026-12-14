#include "hybrid_types.h"
void SetLineF4(void *vp) {
    u8 *p = (u8 *)vp;
    p[3] = 6;
    p[7] = 0x4c;
    *(u32 *)(p + 0x18) = 0x55555555u;
}

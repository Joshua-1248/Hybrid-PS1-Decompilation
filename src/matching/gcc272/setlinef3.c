#include "hybrid_types.h"
void SetLineF3(void *vp) {
    u8 *p = (u8 *)vp;
    p[3] = 5;
    p[7] = 0x48;
    *(u32 *)(p + 0x14) = 0x55555555u;
}

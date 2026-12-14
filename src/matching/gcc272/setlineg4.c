#include "hybrid_types.h"
void SetLineG4(void *vp) {
    u8 *p = (u8 *)vp;
    p[3] = 9;
    p[7] = 0x5c;
    *(u32 *)(p + 0x24) = 0x55555555u;
}

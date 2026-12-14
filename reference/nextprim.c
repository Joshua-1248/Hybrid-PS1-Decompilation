#include "hybrid_types.h"
u32 *NextPrim(u32 *p) {
    return (u32 *)((p[0] & 0x00ffffffu) | 0x80000000u);
}

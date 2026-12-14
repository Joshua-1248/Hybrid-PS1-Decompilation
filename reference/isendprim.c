#include "hybrid_types.h"
s32 IsEndPrim(u32 *p) {
    return (p[0] & 0x00ffffffu) == 0x00ffffffu;
}

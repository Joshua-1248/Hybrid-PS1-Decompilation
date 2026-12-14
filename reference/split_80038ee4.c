/* AUTO: m2c + autofix2, zero-diff under GCC 2.7.2. Readability pass pending. */
#include "hybrid_types.h"
typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
#include "m2c_macros.h"
#define NULL 0
s32 func_8009D5B4(s32, s32, s16);                   /* extern */

s32 split_80038ee4(void *arg0, void *arg1) {
    s16 temp_a2;

    temp_a2 = M2C_FIELD(arg0, s16 *, 0x14);
    return (u32) (((func_8009D5B4(temp_a2 - M2C_FIELD(arg1, s16 *, 0x14), M2C_FIELD(arg0, s16 *, 0x16) - M2C_FIELD(arg1, s16 *, 0x16), temp_a2) - M2C_FIELD(arg1, s16 *, 0x1E)) & 0xFFF) - 0x200) >= 0xC01U;
}

#include "hybrid_types.h"
u8 auto_leaf_80027db4(s32 value) {
    if (value < 10) return (u8)(value + '0');
    return (u8)(value + '7');
}

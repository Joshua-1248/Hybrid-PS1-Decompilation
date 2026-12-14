#include "hybrid_types.h"

/* CRC-16-CCITT (polynomial 0x1021), one byte, MSB first. */
s32 func_8006A038(s32 crc, s32 byte)
{
    s32 data = byte << 8;
    s32 i = 8;

    do {
        if ((data ^ crc) & 0x8000) {
            crc = (crc << 1) ^ 0x1021;
        } else {
            crc <<= 1;
        }
        i--;
        data <<= 1;
    } while (i != 0);
    return crc & 0xFFFF;
}

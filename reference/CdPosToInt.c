typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;
typedef int M2C_UNK;
#ifndef NULL
#define NULL ((void *)0)
#endif
#define M2C_FIELD(base,type,off) (*(type)((char *)(base) + (off)))
#define M2C_ERROR(...) ((void)0)

s32 CdPosToInt(void *arg0) {
    u8 temp_a1_26;
    u8 temp_a2_6;
    u8 temp_v1_5;

    temp_v1_5 = M2C_FIELD(arg0, u8 *, 0);
    temp_a2_6 = M2C_FIELD(arg0, u8 *, 1);
    temp_a1_26 = M2C_FIELD(arg0, u8 *, 2);
    return (((((((temp_v1_5 >> 4) * 0xA) + (temp_v1_5 & 0xF)) * 0x3C) + (((temp_a2_6 >> 4) * 0xA) + (temp_a2_6 & 0xF))) * 0x4B) + (((temp_a1_26 >> 4) * 0xA) + (temp_a1_26 & 0xF))) - 0x96;
}

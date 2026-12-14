/* R202: preliminary typed C reconstruction. Not a runtime replacement.
 * Field widths/types inferred by M2C; unresolved calling conventions,
 * stack aliases, delay-slot effects, and arithmetic still need review.
 */
typedef unsigned char u8; typedef signed char s8;
typedef unsigned short u16; typedef signed short s16;
typedef unsigned int u32; typedef signed int s32;
typedef s32 M2C_UNK; typedef s8 M2C_UNK8; typedef s16 M2C_UNK16; typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(expr) + (offset)))
#define NULL ((void *)0)
#define saved_reg_gp ((void *)0x8009D054U)
extern s16 auto_func_80054590();
extern M2C_UNK ecd_free();
extern M2C_UNK ecd_init_by_type();
extern s16 iq_alloc_slot();
extern M2C_UNK libapi_printf();
extern M2C_UNK xbuild_8002104c();

void *ecd_alloc(s16 arg0, s16 arg1, u16 arg2, s16 arg3, u16 arg4, u16 arg5, u8 arg6, u16 arg7) {
    u8 sp10;
    s16 temp_s3;
    s16 temp_v0_6;
    s16 temp_v1;
    s16 var_a1;
    s16 var_a1_3;
    s16 var_a3;
    s16 var_v0_4;
    s16 var_v0_5;
    s16 var_v1_2;
    s32 temp_a0;
    s32 temp_s2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_7;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 var_a1_2;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v1;
    u16 *temp_v0_8;
    u16 temp_s7;
    u16 var_a2;
    void *temp_a1;
    void *temp_a2;
    void *temp_s0;
    void *temp_s1;
    void *temp_v1_4;
    void *var_a0;
    void *var_a0_2;
    void *var_s0;
    void *var_v0;

    var_a2 = arg2;
    var_a3 = arg3;
    temp_s7 = var_a2;
    temp_s3 = var_a3;
    sp10 = arg6;
    var_v0_2 = arg7 << 0x10;
loop_1:
    var_a1 = -1;
    if (var_v0_2 >= 0) {
        goto block_14;
    }
    var_v0_3 = 1;
    if (M2C_FIELD(saved_reg_gp, s32 *, 0x1574) == 0) {
        goto block_7;
    }
    var_a3 = 0x800A09C0;
    var_a2 = 0x800EE2D0;
loop_4:
    temp_a0 = M2C_FIELD(saved_reg_gp, s32 *, 0x1574) - 1;
    temp_v1 = M2C_FIELD((0x800A09C0 + (temp_a0 * 2)), s16 *, 0);
    M2C_FIELD(saved_reg_gp, s32 *, 0x1574) = temp_a0;
    temp_v0 = M2C_FIELD(((temp_v1 * 0x7C) + 0x800EE2D0), s32 *, 4);
    var_a1 = temp_v1;
    if (temp_v0 == 0) {
        goto block_6;
    }
    if (temp_a0 != 0) {
        goto loop_4;
    }
block_6:
    var_v0_3 = temp_v0 != 0;
block_7:
    if (var_v0_3 == 0) {
        goto block_15;
    }
    var_a2 = M2C_FIELD(((arg0 * 0x24) + 0x80080000), u16 *, 0x7902);
    var_a0 = (void *)0x800EE2D0;
    var_a1_2 = 0xEA;
    var_s0 = (void *)0x800EE2D0;
loop_9:
    temp_v0_2 = var_a1_2 - 1;
    if (M2C_FIELD(var_s0, s16 *, 0x46) >= M2C_FIELD(var_a0, s16 *, 0x46)) {
        goto block_11;
    }
    var_a0 = var_s0;
block_11:
    var_a1_2 = temp_v0_2;
    var_s0 += 0x7C;
    if ((temp_v0_2 << 0x10) != 0) {
        goto loop_9;
    }
    var_v0 = NULL;
    if (M2C_FIELD(var_a0, s16 *, 0x46) >= (s16) var_a2) {
        goto block_46;
    }
    var_a1 = (s16) ((u32) (0 - (((u32)var_a0 - 0x800EE2D0U) * 0x42108421)) >> 2);
    goto block_15;
block_14:
    var_a1 = (s16) arg7;
block_15:
    if ((var_a1 << 0x10) != 0) {
        goto block_23;
    }
    if (arg0 == 0) {
        goto block_23;
    }
    libapi_printf(0x80011E00, var_a1, var_a2, var_a3);
    M2C_FIELD(saved_reg_gp, s32 *, 0x1574) = 0;
    var_a1_3 = 1;
    var_a3 = 0xFF;
    var_a2 = 0x800A09C0;
    var_a0_2 = (void *)0x800EE34C;
loop_18:
    if (M2C_FIELD(var_a0_2, s32 *, 4) == 0) {
        goto block_20;
    }
    if (M2C_FIELD(var_a0_2, s16 *, 0x1A) != 0xFF) {
        goto block_21;
    }
block_20:
    temp_v1_2 = M2C_FIELD(saved_reg_gp, s32 *, 0x1574);
    M2C_FIELD((0x800A09C0 + (temp_v1_2 * 2)), s16 *, 0) = var_a1_3;
    M2C_FIELD(saved_reg_gp, s32 *, 0x1574) = (s32) (temp_v1_2 + 1);
block_21:
    var_a1_3 += 1;
    var_a0_2 += 0x7C;
    if (var_a1_3 < 0xEA) {
        goto loop_18;
    }
    var_v0_2 = arg7 << 0x10;
    goto loop_1;
block_23:
    temp_s0 = (var_a1 * 0x7C) + 0x800EE2D0;
    var_v1 = arg4 << 0x10;
    if (M2C_FIELD(temp_s0, s32 *, 4) == 0) {
        goto block_25;
    }
    ecd_free(var_a1, var_a1, var_a2, var_a3);
    var_v1 = arg4 << 0x10;
block_25:
    temp_a2 = ((var_v1 >> 0x10) * 0x68) + 0x801575A0;
    M2C_FIELD(temp_s0, void **, 0x20) = (void *) M2C_FIELD(temp_a2, void **, 0x60);
    temp_v0_3 = arg0 * 0x24;
    temp_a1 = temp_v0_3 + 0x800878F4;
    M2C_FIELD(temp_a2, void **, 0x60) = temp_s0;
    M2C_FIELD(temp_s0, void **, 0x24) = temp_s0;
    M2C_FIELD(temp_s0, s32 *, 0x78) = 0;
    M2C_FIELD(temp_s0, s16 *, 0x1A) = arg0;
    temp_s2 = M2C_FIELD((0x800878F4 + temp_v0_3), s32 *, 0) | 0x80000000;
    M2C_FIELD(temp_s0, s32 *, 4) = temp_s2;
    M2C_FIELD(temp_s0, s16 *, 0x5E) = -1;
    temp_v0_4 = arg1 << 0x10;
    M2C_FIELD(temp_s0, s32 *, 0x38) = temp_v0_4;
    M2C_FIELD(temp_s0, s32 *, 0x2C) = temp_v0_4;
    temp_v0_5 = temp_s7 << 0x10;
    M2C_FIELD(temp_s0, u16 *, 0x12) = arg4;
    M2C_FIELD(temp_s0, s16 *, 0x14) = arg1;
    M2C_FIELD(temp_s0, u16 *, 0x16) = temp_s7;
    M2C_FIELD(temp_s0, s32 *, 0x3C) = temp_v0_5;
    M2C_FIELD(temp_s0, s32 *, 0x30) = temp_v0_5;
    M2C_FIELD(temp_s0, u16 *, 0x46) = (u16) M2C_FIELD(temp_a1, u16 *, 0xE);
    M2C_FIELD(temp_s0, u16 *, 0x1C) = (u16) M2C_FIELD(temp_a1, u16 *, 0x1C);
    M2C_FIELD(temp_s0, u16 *, 0x58) = (u16) M2C_FIELD((((s16) M2C_FIELD(temp_s0, u16 *, 0x12) * 0x68) + 0x801575A0), u16 *, 0x20);
    M2C_FIELD(temp_s0, u16 *, 0x5A) = (u16) M2C_FIELD((((s16) M2C_FIELD(temp_s0, u16 *, 0x12) * 0x68) + 0x801575A0), u16 *, 0x22);
    M2C_FIELD(temp_s0, u16 *, 0x54) = (u16) M2C_FIELD(temp_a1, u16 *, 0x18);
    var_v0_4 = M2C_FIELD(temp_a1, s16 *, 0x1A);
    if (var_v0_4 >= 0) {
        goto block_27;
    }
    var_v0_4 = 0 - var_v0_4;
block_27:
    M2C_FIELD(temp_s0, s16 *, 0x56) = var_v0_4;
    if ((s16) arg7 != -1) {
        goto block_29;
    }
    temp_v0_6 = M2C_FIELD(temp_a2, u16 *, 0x20) + temp_s3;
    M2C_FIELD(temp_s0, s16 *, 0x18) = temp_v0_6;
    var_v1_2 = M2C_FIELD(temp_s0, s16 *, 0x18);
    M2C_FIELD(temp_s0, u16 *, 0x58) = (u16) temp_v0_6;
    goto block_34;
block_29:
    temp_v0_7 = temp_s3 << 0x10;
    if ((s16) arg7 != -2) {
        goto block_31;
    }
    M2C_FIELD(temp_s0, s16 *, 0x18) = temp_s3;
    M2C_FIELD(temp_s0, s32 *, 0x40) = temp_v0_7;
    M2C_FIELD(temp_s0, s32 *, 0x34) = temp_v0_7;
    goto block_35;
block_31:
    var_v0_5 = M2C_FIELD(temp_a1, s16 *, 0x1A);
    if (var_v0_5 >= 0) {
        goto block_33;
    }
    var_v0_5 = 0 - var_v0_5;
block_33:
    var_v1_2 = M2C_FIELD(temp_a2, u16 *, 0x22) + var_v0_5 + (temp_s3 + 1);
    M2C_FIELD(temp_s0, s16 *, 0x18) = var_v1_2;
block_34:
    temp_v1_3 = var_v1_2 << 0x10;
    M2C_FIELD(temp_s0, s32 *, 0x40) = temp_v1_3;
    M2C_FIELD(temp_s0, s32 *, 0x34) = temp_v1_3;
block_35:
    temp_v1_4 = (arg0 * 0x24) + 0x800878F4;
    M2C_FIELD(temp_s0, u16 *, 0x1E) = arg5;
    temp_v0_8 = M2C_FIELD(temp_v1_4, u16 **, 8);
    M2C_FIELD(temp_s0, u16 **, 0x28) = temp_v0_8;
    M2C_FIELD(temp_s0, u16 **, 0xC) = temp_v0_8;
    if (temp_v0_8 != NULL) {
        goto block_37;
    }
    M2C_FIELD(temp_s0, u16 *, 0x4C) = (u16) M2C_FIELD(temp_v1_4, u16 *, 0xC);
    goto block_38;
block_37:
    M2C_FIELD(temp_s0, u16 *, 0x4C) = (u16) M2C_FIELD(temp_v0_8, u16 *, 0);
block_38:
    M2C_FIELD(temp_s0, u16 *, 0x10) = (u16) M2C_FIELD(M2C_FIELD(temp_s0, u16 **, 0xC), u16 *, 2);
    temp_s1 = (arg0 * 0x24) + 0x800878F4;
    M2C_FIELD(temp_s0, s32 *, 8) = (s32) M2C_FIELD(temp_s1, s32 *, 4);
    if (!(temp_s2 & 2)) {
        goto block_40;
    }
    M2C_FIELD(temp_s0, u16 *, 0x52) = arg5;
    M2C_FIELD(temp_s0, u16 *, 0x50) = (u16) M2C_FIELD(temp_s1, u16 *, 0x14);
    M2C_FIELD(temp_s0, u16 *, 0x4E) = (u16) M2C_FIELD(temp_s1, u16 *, 0x16);
    xbuild_8002104c(temp_s0, temp_a1, temp_a2);
block_40:
    var_v0 = temp_s0;
    if (!(temp_s2 & 8)) {
        goto block_46;
    }
    M2C_FIELD(temp_s0, u16 *, 0x48) = (u16) M2C_FIELD(temp_s1, u16 *, 0x12);
    M2C_FIELD(temp_s0, s8 *, 0x60) = -1;
    M2C_FIELD(temp_s0, s16 *, 0x44) = 1;
    M2C_FIELD(temp_s0, s32 *, 0x64) = 0x800EE2D0;
    M2C_FIELD(temp_s0, s16 *, 0x5C) = -1;
    M2C_FIELD(temp_s0, s8 *, 0x62) = 0;
    M2C_FIELD(temp_s0, s8 *, 0x77) = 0;
    M2C_FIELD(temp_s0, s8 *, 0x76) = 0;
    M2C_FIELD(temp_s0, s16 *, 0x6A) = 0;
    M2C_FIELD(temp_s0, s16 *, 0x68) = 0;
    M2C_FIELD(temp_s0, s16 *, 0x70) = -1;
    M2C_FIELD(temp_s0, u8 *, 0x61) = sp10;
    M2C_FIELD(temp_s0, u16 *, 0x4A) = (u16) M2C_FIELD(temp_s1, u16 *, 0x10);
    if (!(temp_s2 & 0x200000)) {
        goto block_44;
    }
    M2C_FIELD(temp_s0, s16 *, 0x5E) = iq_alloc_slot(-1);
    if (!(sp10 & 2)) {
        goto block_45;
    }
    M2C_FIELD(temp_s0, s16 *, 0x70) = auto_func_80054590(temp_s0);
    goto block_45;
block_44:
    M2C_FIELD(temp_s0, s16 *, 0x5E) = -1;
block_45:
    ecd_init_by_type(temp_s0);
    var_v0 = temp_s0;
block_46:
    return var_v0;
}

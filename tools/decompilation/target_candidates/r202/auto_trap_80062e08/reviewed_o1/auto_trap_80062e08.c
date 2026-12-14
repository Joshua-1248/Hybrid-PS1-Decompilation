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
extern s32 auto_func_800445e8();
extern s32 auto_leaf_80044584();
extern s32 recovered_func_8005e444();
extern s32 xbuild_800444a8();
extern s32 xbuild_8005defc();
extern s32 xbuild_80064090();
extern s32 xbuild_8009d5b4();

s32 auto_trap_80062e08(void *arg0, void *arg1, s32 arg2, s32 arg3) {
    M2C_UNK sp48;
    s32 sp50;
    M2C_UNK sp54;
    M2C_UNK sp58;
    void *sp5C;
    void *sp60;
    s32 sp68;
    s32 sp70;
    s32 sp78;
    s32 sp80;
    s32 sp88;
    void *sp90;
    s32 sp98;
    s32 spA0;
    s16 temp_fp;
    s16 temp_s1;
    s16 temp_t1;
    s16 temp_v0;
    s16 var_s2;
    s16 var_s3_2;
    s32 temp_s0;
    s32 temp_s1_2;
    s32 temp_s4;
    s32 temp_v0_2;
    s32 var_a0;
    s32 var_s0;
    s32 var_s5;
    s32 var_s6;
    s32 var_s7;
    s32 var_t0;
    s32 var_v0;
    s32 var_v0_2;
    void *var_s3;

    sp68 = arg2;
    sp60 = arg0;
    sp50 = 0;
    temp_fp = M2C_FIELD(arg1, s16 *, 0);
    temp_t1 = M2C_FIELD(arg1, s16 *, 4);
    sp70 = (s32) temp_t1;
    sp78 = (s32) M2C_FIELD(arg1, s16 *, 2);
    sp88 = (s32) M2C_FIELD(((arg3 * 0x2C) + 0x80090000), s16 *, -0x696E);
    if (xbuild_8005defc((temp_fp & 0xFFFF) | (temp_t1 << 0x10), (M2C_FIELD(sp60, s16 *, 0x12) * 0x68) + 0x801575A0, 0x801575A0) == 0) {
        goto block_2;
    }
    sp80 = (s32) M2C_FIELD(sp60, s16 *, 0x12);
    goto block_3;
block_2:
    sp80 = xbuild_80064090(temp_fp, sp70);
block_3:
    if (sp80 != -1) {
        goto block_5;
    }
    return 0;
block_5:
    var_s7 = 0x7FFFFFFF;
    var_s5 = 0x800EE34C;
    var_s6 = 0xE9;
    sp90 = NULL;
    temp_v0 = M2C_FIELD(((arg3 * 0x2C) + 0x80090000), s16 *, -0x6970);
    var_s3 = (void *)0x800EE34C;
    sp98 = (sp68 - temp_v0) & 0xFFF;
    spA0 = (sp68 + temp_v0) & 0xFFF;
loop_6:
    if (!(M2C_FIELD(var_s3, s32 *, 4) & 0x40)) {
        goto block_15;
    }
    if (var_s5 == sp60) {
        goto block_15;
    }
    if (var_s5 == M2C_FIELD(sp60, s32 *, 0x24)) {
        goto block_15;
    }
    temp_s1 = M2C_FIELD(var_s3, s16 *, 0x14) - temp_fp;
    temp_s0 = M2C_FIELD(var_s3, s16 *, 0x16) - sp70;
    temp_s4 = (temp_s1 * temp_s1) + (temp_s0 * temp_s0);
    if (temp_s4 >= var_s7) {
        goto block_15;
    }
    if (temp_s4 == 0) {
        goto block_15;
    }
    temp_v0_2 = xbuild_8009d5b4(temp_s1, temp_s0);
    var_v0_2 = xbuild_8009d5b4(M2C_FIELD(var_s3, s16 *, 0x1C), auto_leaf_80044584(temp_v0_2, temp_s1, temp_s0));
    var_a0 = temp_v0_2 - var_v0_2;
    if (var_v0_2 != 0) {
        goto block_13;
    }
    var_v0_2 = 1;
    var_a0 = temp_v0_2 - 1;
block_13:
    if (xbuild_800444a8(var_a0 & 0xFFF, (temp_v0_2 + var_v0_2) & 0xFFF, sp98, spA0) == 0) {
        goto block_15;
    }
    var_s7 = temp_s4;
    sp90 = var_s3;
block_15:
    var_s6 -= 1;
    var_s3 += 0x7C;
    var_s5 += 0x7C;
    if (var_s6 != 0) {
        goto loop_6;
    }
    temp_s1_2 = (s32) sp90 & (0 - ((sp88 * sp88) >= var_s7));
    if (temp_s1_2 == 0) {
        goto block_20;
    }
    var_s3_2 = M2C_FIELD(temp_s1_2, s16 *, 0x14);
    var_s2 = M2C_FIELD(temp_s1_2, s16 *, 0x16);
    var_s0 = M2C_FIELD(temp_s1_2, s16 *, 0x18) - (((s32) (M2C_FIELD(temp_s1_2, u16 *, 0x56) << 0x10) >> 0x13) * 5);
    var_t0 = auto_func_800445e8(var_s3_2 - temp_fp, var_s2 - sp70) - M2C_FIELD(temp_s1_2, s16 *, 0x1C);
    if (var_t0 > 0) {
        goto block_19;
    }
    var_t0 = 1;
block_19:
    sp50 = (s32) ((var_s0 - sp78) << 0x10) / var_t0;
    goto block_21;
block_20:
    var_s0 = sp78;
    var_t0 = sp88;
    var_s3_2 = temp_fp + ((s32) (M2C_FIELD(((sp68 * 4) + 0x80090000), s32 *, -0x6E4) * sp88) >> 0x10);
    var_s2 = sp70 + ((s32) (M2C_FIELD(((((0x400 - sp68) & 0xFFF) * 4) + 0x80090000), s32 *, -0x6E4) * sp88) >> 0x10);
block_21:
    var_v0 = 0;
    if (recovered_func_8005e444(temp_fp, sp70, var_s3_2, var_s2, sp78, var_s0, sp80, sp60, &sp50, var_t0, 1, 0, 0x10, &sp54, &sp58, &sp48, temp_s1_2, &sp5C) != 2) {
        goto block_23;
    }
    var_v0 = (s32) sp5C & (0 - ((M2C_FIELD(sp5C, s32 *, 4) & 0x240) == 0x240));
block_23:
    return var_v0;
}

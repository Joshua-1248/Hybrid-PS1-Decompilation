s32 auto_func_800445e8(s32, s32, s32);              /* extern */
s32 auto_leaf_80044584(s16, s16, s32);              /* extern */
void *ecd_alloc(s16, s16, s32, s32, s32, s32, s32, s32); /* extern */
u32 recovered_func_8005e444(s16, s32, s16, s16, s32, s32, s32, void *, s32 *, s32, s32, s32, s32, M2C_UNK *, M2C_UNK *, s16 *, s32, s32 *); /* extern */
s32 xbuild_800444a8(s32, s32, s32, s32);            /* extern */
s32 xbuild_8005defc(s32, s32, M2C_UNK);             /* extern */
s32 xbuild_8005fe94(s32, void *);                   /* extern */
s32 xbuild_80064090(s16, s32);                      /* extern */
s16 xbuild_8009d5b4(s16, s32);                      /* extern */

s32 auto_trap_80060e74(void *arg0, void *arg1, s32 arg2, s32 arg3, u16 arg4, s32 arg5, s32 arg6) {
    s16 sp48;
    s16 sp50;
    s32 sp58;
    M2C_UNK sp5C;
    M2C_UNK sp60;
    s32 sp64;
    s32 sp68;
    M2C_UNK sp6C;
    M2C_UNK sp70;
    s32 sp74;
    void *sp78;
    s32 sp80;
    s32 sp88;
    s32 sp90;
    s32 sp98;
    s32 spA0;
    s32 spA8;
    s32 spB0;
    void *spB8;
    s32 spC0;
    s32 spC8;
    s16 temp_fp;
    s16 temp_s0_3;
    s16 temp_s1;
    s16 temp_s1_2;
    s16 temp_s1_3;
    s16 temp_s1_4;
    s16 temp_s2;
    s16 temp_s2_2;
    s16 temp_t1;
    s16 temp_v0_2;
    s16 temp_v0_4;
    s16 temp_v0_6;
    s16 temp_v1;
    s16 var_s0;
    s16 var_s1;
    s16 var_v0_2;
    s32 temp_a2;
    s32 temp_lo;
    s32 temp_lo_2;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s0_4;
    s32 temp_s0_5;
    s32 temp_s1_5;
    s32 temp_s1_6;
    s32 temp_s3;
    s32 temp_s3_2;
    s32 temp_s4;
    s32 temp_v0_3;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_s3_2;
    s32 var_s4;
    s32 var_s5;
    s32 var_s6;
    s32 var_s7;
    s32 var_t0;
    s32 var_v0;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 var_v1;
    u32 temp_v0_5;
    void *temp_s2_3;
    void *temp_v0;
    void *temp_v0_7;
    void *var_s3;

    var_s6 = saved_reg_s6;
    sp80 = arg2;
    sp78 = arg0;
    sp88 = arg3;
    temp_fp = M2C_FIELD(arg1, s16 *, 0);
    temp_t1 = M2C_FIELD(arg1, s16 *, 4);
    sp90 = (s32) temp_t1;
    sp98 = (s32) M2C_FIELD(arg1, s16 *, 2);
    if (xbuild_8005defc((temp_fp & 0xFFFF) | (temp_t1 << 0x10), (M2C_FIELD(sp78, s16 *, 0x12) * 0x68) + 0x801575A0, 0x801575A0) == 0) {
        goto block_2;
    }
    spA8 = (s32) M2C_FIELD(sp78, s16 *, 0x12);
    goto block_3;
block_2:
    spA8 = xbuild_80064090(temp_fp, sp90);
block_3:
    var_v0 = -1;
    if (spA8 == -1) {
        goto block_52;
    }
    var_s5 = 0x800EE34C;
    spB0 = 0x7FFFFFFF;
    spB8 = NULL;
    temp_v0 = (sp88 * 0x2C) + 0x8008968C;
    var_s7 = 0xE9;
    spA0 = (s32) M2C_FIELD(temp_v0, s16 *, 6);
    temp_v1 = M2C_FIELD(temp_v0, s16 *, 4);
    var_s3 = (void *)0x800EE34C;
    sp68 = 0;
    spC0 = (sp80 - temp_v1) & 0xFFF;
    spC8 = (sp80 + temp_v1) & 0xFFF;
loop_5:
    if (!(M2C_FIELD(var_s3, s32 *, 4) & 0x40)) {
        goto block_14;
    }
    if (var_s5 == sp78) {
        goto block_14;
    }
    if (var_s5 == M2C_FIELD(sp78, s32 *, 0x24)) {
        goto block_14;
    }
    temp_s1 = M2C_FIELD(var_s3, s16 *, 0x14) - temp_fp;
    temp_s0 = M2C_FIELD(var_s3, s16 *, 0x16) - sp90;
    temp_s4 = (temp_s1 * temp_s1) + (temp_s0 * temp_s0);
    if (temp_s4 >= spB0) {
        goto block_14;
    }
    if (temp_s4 == 0) {
        goto block_14;
    }
    temp_v0_2 = xbuild_8009d5b4(temp_s1, temp_s0);
    var_v0_2 = xbuild_8009d5b4(M2C_FIELD(var_s3, s16 *, 0x1C), auto_leaf_80044584(temp_v0_2, temp_s1, temp_s0));
    var_a0 = temp_v0_2 - var_v0_2;
    if (var_v0_2 != 0) {
        goto block_12;
    }
    var_v0_2 = 1;
    var_a0 = temp_v0_2 - 1;
block_12:
    if (xbuild_800444a8(var_a0 & 0xFFF, (temp_v0_2 + var_v0_2) & 0xFFF, spC0, spC8) == 0) {
        goto block_14;
    }
    spB0 = temp_s4;
    spB8 = var_s3;
block_14:
    var_s7 -= 1;
    var_s3 += 0x7C;
    var_s5 += 0x7C;
    if (var_s7 != 0) {
        goto loop_5;
    }
    var_s4 = (s32) spB8 & (0 - ((spA0 * spA0) >= spB0));
    if (sp78 != (void *)0x800EE2D0) {
        goto block_24;
    }
    temp_s1_2 = M2C_FIELD(var_s4, s16 *, 0x14);
    temp_s2 = M2C_FIELD(var_s4, s16 *, 0x16);
    temp_v0_3 = M2C_FIELD(var_s4, u16 *, 0x56) << 0x10;
    temp_a2 = temp_v0_3 >> 0x11;
    temp_s0_2 = (M2C_FIELD(var_s4, s16 *, 0x18) - temp_a2) - (temp_v0_3 >> 0x12);
    var_t0 = auto_func_800445e8(temp_s1_2 - temp_fp, temp_s2 - sp90, temp_a2) - M2C_FIELD(var_s4, s16 *, 0x1C);
    if (var_t0 > 0) {
        goto block_18;
    }
    var_t0 = 1;
block_18:
    if (var_t0 < 0xF3D) {
        goto block_20;
    }
    var_a0_2 = 0;
    goto block_22;
block_20:
    sp58 = (s32) ((temp_s0_2 - sp98) << 0x10) / var_t0;
    var_a0_2 = 0;
    if (recovered_func_8005e444(temp_fp, sp90, temp_s1_2, temp_s2, sp98, temp_s0_2, (s32) M2C_FIELD((void *)0x800EE34C, s16 *, -0x6A), sp78, &sp58, var_t0, 1, 1, 0x10, &sp5C, &sp60, &sp50, var_s4, &sp64) != 2) {
        goto block_22;
    }
    var_a0_2 = sp64 == var_s4;
block_22:
    if (var_a0_2 != 0) {
        goto block_24;
    }
    var_s4 = 0;
block_24:
    if (var_s4 == 0) {
        goto block_28;
    }
    temp_s1_3 = M2C_FIELD(var_s4, s16 *, 0x14);
    temp_s0_3 = M2C_FIELD(var_s4, s16 *, 0x16);
    temp_s3 = xbuild_8005fe94(sp98, (void *) var_s4);
    temp_s1_4 = temp_s1_3 - temp_fp;
    temp_s0_4 = temp_s0_3 - sp90;
    temp_v0_4 = xbuild_8009d5b4(temp_s1_4, temp_s0_4);
    var_s6 = auto_leaf_80044584(temp_v0_4, temp_s1_4, temp_s0_4);
    if (var_s6 > 0) {
        goto block_27;
    }
    var_s6 = 1;
block_27:
    temp_lo = (s32) ((temp_s3 - sp98) << 0x10) / var_s6;
    var_s1 = ((s32) (var_s6 * M2C_FIELD(((temp_v0_4 * 4) + 0x80090000), s32 *, -0x6E4)) >> 0x10) + temp_fp;
    var_s0 = ((s32) (var_s6 * M2C_FIELD(((((0x400 - temp_v0_4) & 0xFFF) * 4) + 0x80090000), s32 *, -0x6E4)) >> 0x10) + sp90;
    sp68 = temp_lo;
    var_s3_2 = ((s32) (temp_lo * var_s6) >> 0x10) + sp98;
    goto block_34;
block_28:
    if (arg5 != 0) {
        goto block_33;
    }
    var_s1 = M2C_FIELD((s16 *)0x800EE2E4, s16 *, 0);
    var_s0 = M2C_FIELD((s16 *)0x800EE2E6, s16 *, 0);
    temp_s3_2 = M2C_FIELD((s16 *)0x800EE2E8, s16 *, 0) - ((s32) (M2C_FIELD((u16 *)0x800EE326, u16 *, 0) << 0x10) >> 0x11);
    var_s6 = auto_func_800445e8(var_s1 - temp_fp, var_s0 - sp90);
    if (var_s6 > 0) {
        goto block_31;
    }
    var_v0_3 = (temp_s3_2 - sp98) << 0x10;
    goto block_32;
block_31:
    var_v0_3 = (s32) ((temp_s3_2 - sp98) << 0x10) / var_s6;
block_32:
    sp68 = var_v0_3;
    var_s3_2 = sp98 + ((s32) (var_v0_3 * var_s6) >> 0x10);
    goto block_34;
block_33:
    var_s3_2 = sp98;
    var_s1 = temp_fp + ((s32) (M2C_FIELD(((sp80 * 4) + 0x80090000), s32 *, -0x6E4) * spA0) >> 0x10);
    var_s0 = sp90 + ((s32) (M2C_FIELD(((((0x400 - sp80) & 0xFFF) * 4) + 0x80090000), s32 *, -0x6E4) * spA0) >> 0x10);
block_34:
    var_v1 = 0x18000;
    if (arg5 != 0) {
        goto block_36;
    }
    var_v1 = 0xC000;
block_36:
    var_v0_4 = sp68;
    if (sp68 >= 0) {
        goto block_38;
    }
    var_v0_4 = 0 - var_v0_4;
block_38:
    if (var_v1 >= var_v0_4) {
        goto block_43;
    }
    if (sp68 >= 0) {
        goto block_41;
    }
    sp68 = 0 - var_v1;
    goto block_42;
block_41:
    sp68 = var_v1;
block_42:
    var_s1 = temp_fp + ((s32) (M2C_FIELD(((sp80 * 4) + 0x80090000), s32 *, -0x6E4) * var_s6) >> 0x10);
    var_s0 = sp90 + ((s32) (M2C_FIELD(((((0x400 - sp80) & 0xFFF) * 4) + 0x80090000), s32 *, -0x6E4) * var_s6) >> 0x10);
    var_s3_2 = sp98 + ((s32) (sp68 * var_s6) >> 0x10);
block_43:
    temp_v0_5 = recovered_func_8005e444(temp_fp, sp90, var_s1, var_s0, sp98, var_s3_2, spA8, sp78, &sp68, spA0, 0, 0, 0, &sp6C, &sp70, &sp48, var_s4, &sp74);
    var_v0_5 = temp_v0_5 < 2U;
    if (temp_v0_5 != 1) {
        goto block_45;
    }
    spA0 = auto_func_800445e8(sp48 - temp_fp, sp4C - sp90);
    var_v0_5 = temp_v0_5 < 2U;
block_45:
    var_v0 = 5;
    if (var_v0_5 == 0) {
        goto block_52;
    }
    temp_s2_2 = sp48 - temp_fp;
    temp_s1_5 = sp4C - sp90;
    temp_v0_6 = xbuild_8009d5b4(temp_s2_2, temp_s1_5);
    temp_s1_6 = auto_leaf_80044584(temp_v0_6, temp_s2_2, temp_s1_5);
    temp_s2_3 = (sp88 * 0x2C) + 0x8008968C;
    temp_s0_5 = (s32) (sp68 * temp_s1_6) >> 0x10;
    temp_v0_7 = ecd_alloc(M2C_FIELD(temp_s2_3, s16 *, 0xE), temp_fp, sp90, sp98, (s32) (s16) spA8, (s32) temp_v0_6, 0, -2);
    if (temp_v0_7 != NULL) {
        goto block_48;
    }
    return -1;
block_48:
    temp_lo_2 = (s32) (temp_s1_6 << 9) / (s16) M2C_FIELD(temp_v0_7, s16 *, 0x50);
    if (temp_lo_2 != 0) {
        goto block_50;
    }
    M2C_FIELD(temp_v0_7, s16 *, 0x4E) = 0;
    M2C_FIELD(temp_v0_7, s32 *, 4) = (s32) (M2C_FIELD(temp_v0_7, s32 *, 4) | 0x80);
    return -1;
block_50:
    M2C_FIELD(temp_v0_7, u16 *, 0x48) = arg4;
    M2C_FIELD(temp_v0_7, u8 *, 0x76) = (u8) sp88;
    M2C_FIELD(temp_v0_7, void **, 0x24) = sp78;
    M2C_FIELD(temp_v0_7, s16 *, 0x6A) = 0;
    M2C_FIELD(temp_v0_7, s16 *, 0x4E) = (s16) ((s32) ((s32) (temp_s0_5 << 0x11) / temp_lo_2) >> 8);
    M2C_FIELD(temp_v0_7, s16 *, 0x44) = (s16) ((s32) (spA0 << 7) / (s16) M2C_FIELD(temp_v0_7, s16 *, 0x50));
    M2C_FIELD(temp_v0_7, s16 *, 0x1C) = 0xA;
    M2C_FIELD(temp_v0_7, s16 *, 0x6E) = (s16) (((s32) (M2C_FIELD(temp_s2_3, s16 *, 6) << 7) / (s16) M2C_FIELD(temp_v0_7, s16 *, 0x50)) + 1);
    var_v0 = 0;
    if (arg6 == 0) {
        goto block_52;
    }
    M2C_FIELD(temp_v0_7, s32 *, 8) = arg6;
block_52:
    return var_v0;
}

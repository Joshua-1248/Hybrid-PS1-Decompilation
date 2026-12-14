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
extern M2C_UNK auto_func_8005fd10();
extern M2C_UNK auto_func_8005ff40();
extern s32 auto_leaf_80044584();
extern M2C_UNK ecd_alloc();
extern M2C_UNK entity_fx_runtime_pre_deactivate();
extern s32 game_rand16();
extern s32 recovered_func_8005e444();
extern M2C_UNK split_80037e1c();
extern M2C_UNK split_80038544();
extern s32 xbuild_800444a8();
extern M2C_UNK xbuild_8005fb0c();
extern s32 xbuild_8009d5b4();

s32 auto_trap_80063244(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4) {
    s16 hit_xyz[4];
    s32 sp50;
    M2C_UNK sp54;
    s32 sp58;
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
    M2C_UNK var_a0_2;
    M2C_UNK var_a0_3;
    s16 temp_s1;
    s16 temp_s7;
    s16 var_a1;
    s16 var_a2;
    s16 var_a3;
    s16 var_s2;
    s16 var_s3_2;
    s16 var_t0;
    s32 temp_s0;
    s32 temp_s1_2;
    s32 temp_s4;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_a0;
    s32 var_fp;
    s32 var_s0;
    s32 var_s5;
    s32 var_s6;
    s32 var_v0;
    s32 var_v0_2;
    u16 temp_v1;
    u16 temp_v1_2;
    void *var_s3;

    var_fp = 0x7FFFFFFF;
    var_s5 = 0x800EE34C;
    sp68 = arg2;
    sp98 = (arg2 - 0x20) & 0xFFF;
    var_s6 = 0xE9;
    sp70 = arg3;
    spA0 = (arg2 + 0x20) & 0xFFF;
    sp60 = arg0;
    sp90 = NULL;
    sp78 = (s32) M2C_FIELD(arg1, s16 *, 0);
    sp80 = (s32) M2C_FIELD(arg1, s16 *, 4);
    sp88 = (s32) M2C_FIELD(arg1, s16 *, 2);
    temp_s7 = M2C_FIELD(((arg3 * 0x2C) + 0x80090000), s16 *, -0x696E);
    var_s3 = (void *)0x800EE34C;
    sp50 = 0;
loop_1:
    if (!(M2C_FIELD(var_s3, s32 *, 4) & 0x40)) {
        goto block_10;
    }
    if (var_s5 == sp60) {
        goto block_10;
    }
    if (var_s5 == M2C_FIELD(sp60, s32 *, 0x24)) {
        goto block_10;
    }
    temp_s1 = M2C_FIELD(var_s3, s16 *, 0x14) - sp78;
    temp_s0 = M2C_FIELD(var_s3, s16 *, 0x16) - sp80;
    temp_s4 = (temp_s1 * temp_s1) + (temp_s0 * temp_s0);
    if (temp_s4 >= var_fp) {
        goto block_10;
    }
    if (temp_s4 == 0) {
        goto block_10;
    }
    temp_v0 = xbuild_8009d5b4(temp_s1, temp_s0);
    var_v0_2 = xbuild_8009d5b4(M2C_FIELD(var_s3, s16 *, 0x1C), auto_leaf_80044584(temp_v0, temp_s1, temp_s0));
    var_a0 = temp_v0 - var_v0_2;
    if (var_v0_2 != 0) {
        goto block_8;
    }
    var_v0_2 = 1;
    var_a0 = temp_v0 - 1;
block_8:
    if (xbuild_800444a8(var_a0 & 0xFFF, (temp_v0 + var_v0_2) & 0xFFF, sp98, spA0) == 0) {
        goto block_10;
    }
    var_fp = temp_s4;
    sp90 = var_s3;
block_10:
    var_s6 -= 1;
    var_s3 += 0x7C;
    var_s5 += 0x7C;
    if (var_s6 != 0) {
        goto loop_1;
    }
    temp_s1_2 = (s32) sp90 & (0 - ((temp_s7 * temp_s7) >= var_fp));
    var_t0 = temp_s7;
    if (temp_s1_2 == 0) {
        goto block_15;
    }
    var_s2 = M2C_FIELD(temp_s1_2, s16 *, 0x14);
    var_s3_2 = M2C_FIELD(temp_s1_2, s16 *, 0x16);
    var_s0 = M2C_FIELD(temp_s1_2, s16 *, 0x18) - (((s32) (M2C_FIELD(temp_s1_2, u16 *, 0x56) << 0x10) >> 0x13) * 5);
    var_t0 = auto_func_800445e8(var_s2 - sp78, var_s3_2 - sp80) - M2C_FIELD(temp_s1_2, s16 *, 0x1C);
    if (var_t0 > 0) {
        goto block_14;
    }
    var_t0 = 1;
block_14:
    sp50 = (s32) ((var_s0 - sp88) << 0x10) / var_t0;
    goto block_16;
block_15:
    var_s0 = sp88;
    var_s2 = sp78 + ((s32) (M2C_FIELD(((sp68 * 4) + 0x80090000), s32 *, -0x6E4) * temp_s7) >> 0x10);
    var_s3_2 = sp80 + ((s32) (M2C_FIELD(((((0x400 - sp68) & 0xFFF) * 4) + 0x80090000), s32 *, -0x6E4) * temp_s7) >> 0x10);
block_16:
    temp_v0_2 = recovered_func_8005e444(sp78, sp80, var_s2, var_s3_2, sp88, var_s0, (s32) M2C_FIELD(sp60, s16 *, 0x12), sp60, &sp50, (s32) var_t0, 1, 0, 0x10, &sp54, &sp58, hit_xyz, temp_s1_2, &sp5C);
    var_v0 = 0x20;
    if (temp_v0_2 == 4) {
        goto block_42;
    }
    var_v0 = 0;
    if (temp_v0_2 == 0) {
        goto block_42;
    }
    if (temp_v0_2 != 1) {
        goto block_20;
    }
    xbuild_8005fb0c(sp78, sp80, &sp58, &sp54);
    goto block_21;
block_20:
    auto_func_8005fd10(sp78, sp80, sp88, sp68, sp50, sp5C, hit_xyz, &sp58);
block_21:
    var_v0 = 1;
    if (sp58 == -1) {
        goto block_25;
    }
    var_a0_2 = 0xC1;
    if (!(game_rand16() & 1)) {
        goto block_24;
    }
    var_a0_2 = 0xC0;
block_24:
    ecd_alloc(var_a0_2, hit_xyz[0], hit_xyz[2], (s16) (hit_xyz[1] + 0xC), (s32) (s16) sp58, 0, 0, -2);
    var_v0 = 1;
block_25:
    if (temp_v0_2 == 1) {
        goto block_42;
    }
    if (sp58 < 0) {
        goto block_34;
    }
    if (!(M2C_FIELD(sp5C, s32 *, 4) & 0x200)) {
        goto block_34;
    }
    temp_v1 = M2C_FIELD(sp5C, u16 *, 0x1A);
    if ((u32) (temp_v1 - 0x5E) < 2U) {
        goto block_31;
    }
    if ((s16) temp_v1 == 0x63) {
        goto block_31;
    }
    if ((s16) temp_v1 != 0x65) {
        goto block_32;
    }
block_31:
    auto_func_8005ff40(sp78, sp80, sp5C, hit_xyz);
    var_a1 = M2C_FIELD(hit_xyz, s16 *, 0);
    var_a2 = M2C_FIELD(hit_xyz, s16 *, 4);
    var_a3 = M2C_FIELD(hit_xyz, s16 *, 2);
    var_a0_3 = 0x12;
    goto block_33;
block_32:
    var_a0_3 = 0x1F;
    var_a1 = hit_xyz[0];
    var_a2 = hit_xyz[2];
    var_a3 = (s16) hit_xyz[1];
block_33:
    entity_fx_runtime_pre_deactivate(var_a0_3, var_a1, var_a2, var_a3, -1, (s32) (s16) sp58, 0);
block_34:
    if ((s16) M2C_FIELD(sp5C, u16 *, 0x1A) != 0) {
        goto block_36;
    }
    split_80037e1c(sp60, (s16) sp70, (s16) arg4);
    return 0x10;
block_36:
    split_80038544((s16) sp68, sp5C, (s16) sp70, (s16) arg4, sp60);
    temp_v1_2 = M2C_FIELD(sp5C, u16 *, 0x1A);
    var_v0 = 8;
    if ((u32) (temp_v1_2 - 0x5E) < 2U) {
        goto block_42;
    }
    if ((s16) temp_v1_2 == 0x63) {
        goto block_39;
    }
    if ((s16) temp_v1_2 != 0x65) {
        goto block_40;
    }
block_39:
    return 8;
block_40:
    var_v0 = 4;
    if (M2C_FIELD(sp5C, s32 *, 4) & 0x200) {
        goto block_42;
    }
    var_v0 = 2;
block_42:
    return var_v0;
}

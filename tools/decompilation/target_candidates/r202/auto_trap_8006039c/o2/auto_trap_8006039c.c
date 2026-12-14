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
extern s32 auto_func_80060150();
extern s32 auto_leaf_80044584();
extern M2C_UNK auto_switch_8005f7ec();
extern M2C_UNK ecd_alloc();
extern M2C_UNK entity_fx_runtime_pre_deactivate();
extern s32 game_rand16();
extern s32 recovered_func_8005e444();
extern M2C_UNK split_80037e1c();
extern M2C_UNK split_80038544();
extern s32 xbuild_800444a8();
extern M2C_UNK xbuild_8005f8e4();
extern M2C_UNK xbuild_8005fb0c();
extern s32 xbuild_8005fe94();
extern s32 xbuild_8009d5b4();

s32 auto_trap_8006039c(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 *arg4, s32 arg5, void *arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11) {
    s16 hit_xyz[4];
    s16 other_hit_xyz[4];
    s32 sp58;
    s32 sp5C;
    s32 sp60;
    s32 sp64;
    s32 sp68;
    s32 sp6C;
    s32 sp70;
    s32 sp74;
    s32 sp78;
    s32 sp80;
    s32 sp88;
    s32 sp90;
    s32 sp98;
    s32 spA0;
    s32 spA8;
    M2C_UNK var_a0_3;
    M2C_UNK var_a0_4;
    s16 temp_s1;
    s16 temp_s2;
    s16 temp_s3;
    s16 var_a1_2;
    s16 var_a2;
    s16 var_a3;
    s32 temp_a2;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s4;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a1;
    s32 var_s0;
    s32 var_s1;
    s32 var_s5;
    s32 var_s6;
    s32 var_s7;
    s32 var_t0;
    s32 var_v0;
    s32 var_v0_2;
    u16 temp_v1;
    u16 temp_v1_2;
    void *var_fp;
    void *var_s3;

    var_s1 = 0;
    sp80 = arg0;
    sp88 = arg1;
    sp90 = arg2;
    sp98 = arg3;
    if (arg9 == 0) {
        goto block_13;
    }
    var_s7 = 0x7FFFFFFF;
    var_fp = NULL;
    var_s5 = 0x800EE34C;
    spA0 = (arg3 - arg7) & 0xFFF;
    var_s6 = 0xE9;
    var_s3 = (void *)0x800EE34C;
    spA8 = (arg3 + arg7) & 0xFFF;
loop_2:
    if (!(M2C_FIELD(var_s3, s32 *, 4) & 0x40)) {
        goto block_11;
    }
    if (var_s5 == arg6) {
        goto block_11;
    }
    if (var_s5 == M2C_FIELD(arg6, s32 *, 0x24)) {
        goto block_11;
    }
    temp_s1 = M2C_FIELD(var_s3, s16 *, 0x14) - sp80;
    temp_s0 = M2C_FIELD(var_s3, s16 *, 0x16) - sp88;
    temp_s4 = (temp_s1 * temp_s1) + (temp_s0 * temp_s0);
    if (temp_s4 >= var_s7) {
        goto block_11;
    }
    if (temp_s4 == 0) {
        goto block_11;
    }
    temp_v0 = xbuild_8009d5b4(temp_s1, temp_s0);
    var_v0_2 = xbuild_8009d5b4(M2C_FIELD(var_s3, s16 *, 0x1C), auto_leaf_80044584(temp_v0, temp_s1, temp_s0));
    var_a0 = temp_v0 - var_v0_2;
    if (var_v0_2 != 0) {
        goto block_9;
    }
    var_v0_2 = 1;
    var_a0 = temp_v0 - 1;
block_9:
    if (xbuild_800444a8(var_a0 & 0xFFF, (temp_v0 + var_v0_2) & 0xFFF, spA0, spA8) == 0) {
        goto block_11;
    }
    var_s7 = temp_s4;
    var_fp = var_s3;
block_11:
    var_s6 -= 1;
    var_s3 += 0x7C;
    var_s5 += 0x7C;
    if (var_s6 != 0) {
        goto loop_2;
    }
    var_s1 = (s32) var_fp & (0 - ((arg8 * arg8) >= var_s7));
block_13:
    if (arg6 != (void *)0x800EE2D0) {
        goto block_22;
    }
    temp_s2 = M2C_FIELD(var_s1, s16 *, 0x14);
    temp_s3 = M2C_FIELD(var_s1, s16 *, 0x16);
    temp_v0_2 = M2C_FIELD(var_s1, u16 *, 0x56) << 0x10;
    temp_a2 = temp_v0_2 >> 0x11;
    temp_s0_2 = (M2C_FIELD(var_s1, s16 *, 0x18) - temp_a2) - (temp_v0_2 >> 0x12);
    var_t0 = auto_func_800445e8(temp_s2 - sp80, temp_s3 - sp88, temp_a2) - M2C_FIELD(var_s1, s16 *, 0x1C);
    if (var_t0 > 0) {
        goto block_16;
    }
    var_t0 = 1;
block_16:
    if (var_t0 < 0xF3D) {
        goto block_18;
    }
    var_a0_2 = 0;
    goto block_20;
block_18:
    sp58 = (s32) ((temp_s0_2 - sp90) << 0x10) / var_t0;
    var_a0_2 = 0;
    if (recovered_func_8005e444(sp80, sp88, temp_s2, temp_s3, sp90, temp_s0_2, (s32) M2C_FIELD((s16 *)0x800EE2E2, s16 *, 0), arg6, &sp58, var_t0, 1, 1, 0x10, &sp5C, &sp60, other_hit_xyz, (void *) var_s1, &sp64) != 2) {
        goto block_20;
    }
    var_a0_2 = sp64 == var_s1;
block_20:
    if (var_a0_2 != 0) {
        goto block_22;
    }
    var_s1 = 0;
block_22:
    if (var_s1 == 0) {
        goto block_24;
    }
    var_s0 = auto_func_80060150((void *) var_s1, sp80, sp88, sp98, &sp68, &sp6C);
    var_a1 = xbuild_8005fe94(sp90, (void *) var_s1);
    M2C_FIELD(arg4, s32 *, 0) = (s32) ((var_a1 - sp90) << 0x10) / var_s0;
    goto block_27;
block_24:
    var_a1 = sp90;
    sp68 = sp80 + ((s32) (M2C_FIELD(((sp98 * 4) + 0x80090000), s32 *, -0x6E4) * arg8) >> 0x10);
    sp6C = sp88 + ((s32) (M2C_FIELD(((((0x400 - sp98) & 0xFFF) * 4) + 0x80090000), s32 *, -0x6E4) * arg8) >> 0x10);
    if (arg9 != 0) {
        goto block_26;
    }
    var_a1 = sp90 + ((s32) (arg8 * M2C_FIELD(arg4, s32 *, 0)) >> 0x10);
block_26:
    var_s0 = arg8;
block_27:
    temp_v0_3 = recovered_func_8005e444(sp80, sp88, (s16) sp68, (s16) sp6C, sp90, var_a1, arg5, arg6, arg4, var_s0, 1, 0, 0x10, &sp70, &sp74, hit_xyz, (void *) var_s1, &sp78);
    var_v0 = 0x20;
    if (temp_v0_3 == 4) {
        goto block_56;
    }
    var_v0 = 0;
    if (temp_v0_3 == 0) {
        goto block_56;
    }
    if (temp_v0_3 != 1) {
        goto block_31;
    }
    xbuild_8005fb0c(sp80, sp88, &sp74, &sp70);
    goto block_32;
block_31:
    auto_func_8005fd10(sp80, sp88, sp90, sp98, M2C_FIELD(arg4, s32 *, 0), sp78, hit_xyz, &sp74);
block_32:
    if (temp_v0_3 != 1) {
        goto block_35;
    }
    if (sp70 >= 4) {
        goto block_35;
    }
    xbuild_8005f8e4(hit_xyz, sp74, sp70);
block_35:
    var_v0 = 1;
    if (sp74 == -1) {
        goto block_39;
    }
    var_a0_3 = 0xC1;
    if (!(game_rand16() & 1)) {
        goto block_38;
    }
    var_a0_3 = 0xC0;
block_38:
    ecd_alloc(var_a0_3, hit_xyz[0], hit_xyz[2], (s16) (hit_xyz[1] + 0xC), (s32) (s16) sp74, 0, 0, -2);
    auto_switch_8005f7ec(hit_xyz, sp74, arg10);
    var_v0 = 1;
block_39:
    if (temp_v0_3 == 1) {
        goto block_56;
    }
    if (sp74 < 0) {
        goto block_48;
    }
    if (!(M2C_FIELD(sp78, s32 *, 4) & 0x200)) {
        goto block_48;
    }
    temp_v1 = M2C_FIELD(sp78, u16 *, 0x1A);
    if ((u32) (temp_v1 - 0x5E) < 2U) {
        goto block_45;
    }
    if ((s16) temp_v1 == 0x63) {
        goto block_45;
    }
    if ((s16) temp_v1 != 0x65) {
        goto block_46;
    }
block_45:
    auto_func_8005ff40(sp80, sp88, sp78, hit_xyz);
    var_a1_2 = M2C_FIELD(hit_xyz, s16 *, 0);
    var_a2 = M2C_FIELD(hit_xyz, s16 *, 4);
    var_a3 = M2C_FIELD(hit_xyz, s16 *, 2);
    var_a0_4 = 0x12;
    goto block_47;
block_46:
    var_a0_4 = 0x1F;
    var_a1_2 = hit_xyz[0];
    var_a2 = hit_xyz[2];
    var_a3 = (s16) hit_xyz[1];
block_47:
    entity_fx_runtime_pre_deactivate(var_a0_4, var_a1_2, var_a2, var_a3, -1, (s32) (s16) sp74, 0);
block_48:
    if ((s16) M2C_FIELD(sp78, u16 *, 0x1A) != 0) {
        goto block_50;
    }
    split_80037e1c(arg6, (s16) arg10, (s16) arg11);
    return 0x10;
block_50:
    split_80038544((s16) sp98, sp78, (s16) arg10, (s16) arg11, arg6);
    temp_v1_2 = M2C_FIELD(sp78, u16 *, 0x1A);
    var_v0 = 8;
    if ((u32) (temp_v1_2 - 0x5E) < 2U) {
        goto block_56;
    }
    if ((s16) temp_v1_2 == 0x63) {
        goto block_53;
    }
    if ((s16) temp_v1_2 != 0x65) {
        goto block_54;
    }
block_53:
    return 8;
block_54:
    var_v0 = 4;
    if (M2C_FIELD(sp78, s32 *, 4) & 0x200) {
        goto block_56;
    }
    var_v0 = 2;
block_56:
    return var_v0;
}

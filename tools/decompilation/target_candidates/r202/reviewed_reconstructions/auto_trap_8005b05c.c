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
extern M2C_UNK SetDrawMode();
extern M2C_UNK auto_func_80045ed0();
extern M2C_UNK auto_func_80046274();
extern M2C_UNK auto_func_80046328();
extern M2C_UNK auto_func_800488d8();
extern M2C_UNK auto_func_80048c94();
extern M2C_UNK auto_func_80069e04();
extern M2C_UNK auto_leaf_80045064();
extern M2C_UNK auto_leaf_800472fc();
extern M2C_UNK auto_leaf_80047398();
extern M2C_UNK drawsync();
extern s32 game_rand16();
extern M2C_UNK xbuild_80044e74();
extern M2C_UNK xbuild_80044fa8();
extern M2C_UNK xbuild_8004507c();
extern M2C_UNK xbuild_800458b4();
extern M2C_UNK xbuild_80047310();
extern M2C_UNK xbuild_800473ac();
extern M2C_UNK xbuild_80047638();
extern M2C_UNK xbuild_80047a14();
extern M2C_UNK xbuild_800483f4();

void auto_trap_8005b05c(s32 arg0) {
    u16 sp20[8];
    s32 sp30;
    s32 sp38;
    s16 *temp_v1_3;
    s32 temp_s0_3;
    s32 temp_s0_4;
    s32 temp_t0;
    s32 var_a0;
    s32 var_s0;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s2;
    s32 var_s2_3;
    s32 var_s2_4;
    s32 var_s2_5;
    s32 var_s2_7;
    s32 var_v0_2;
    u16 *temp_s0_2;
    u16 *temp_v1;
    u16 *temp_v1_2;
    u16 temp_a0_3;
    u16 var_v0;
    u32 temp_hi;
    u32 temp_s6;
    u32 temp_s7;
    u32 var_s2_6;
    u32 var_s7;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_a1;
    void *temp_a2;
    void *temp_s0;
    void *var_s2_2;
    void *var_s3;

    sp30 = arg0;
    xbuild_8004507c(0, 1);
    var_s2 = 0;
loop_1:
    M2C_FIELD(&sp20[var_s2], u16 *, 0) = game_rand16() & 0x1F;
    var_s2 += 1;
    if (var_s2 < 8) {
        goto loop_1;
    }
    sp38 = 0;
    auto_func_80046328(1);
    auto_leaf_80045064(0xC0, 0xC0, 0xC0);
    auto_func_80069e04(4, 4, 1);
    var_s7 = 0;
loop_3:
    temp_s6 = M2C_FIELD(M2C_FIELD((void **)0x8009E78C, void **, 0), u32 *, 0x94);
    auto_leaf_80045064(0x8C, 0x8C, 0x8C);
    xbuild_800483f4(0, 0, 0);
    auto_func_80048c94();
    drawsync(0);
    var_s2_2 = NULL;
    if (sp30 != 0) {
        goto block_7;
    }
    var_s0 = 1;
loop_5:
    xbuild_80047638(var_s0 * 0x28, 0x64, M2C_FIELD((0x8009E920 + (s32) var_s2_2), u8 *, 0) + 0x13F);
    var_s2_2 = (void *) var_s0;
    var_s0 = (s32) (var_s2_2 + 1);
    if ((s32) var_s2_2 < 6) {
        goto loop_5;
    }
    var_s2_2 = NULL;
block_7:
loop_8:
    var_s1 = 0;
    var_s3 = var_s2_2 + var_s7 + 0xD;
loop_9:
    temp_a0 = M2C_FIELD((void **)0x8009E888, void **, 0);
    M2C_FIELD((void *)0x8009E888, void **, 0) = (void *) (temp_a0 + 0x14);
    M2C_FIELD(temp_a0, s8 *, 3) = 4;
    M2C_FIELD(temp_a0, s8 *, 7) = 0x64;
    M2C_FIELD(temp_a0, s8 *, 4) = 0;
    M2C_FIELD(temp_a0, s8 *, 5) = 0x40;
    M2C_FIELD(temp_a0, s8 *, 6) = 0;
    M2C_FIELD(temp_a0, s16 *, 8) = (s16) ((var_s1 * 4) + 0x32);
    M2C_FIELD(temp_a0, s16 *, 0xA) = (s16) (((s32) var_s2_2 * 0x10) + 8);
    M2C_FIELD(temp_a0, s16 *, 0x10) = 4;
    M2C_FIELD(temp_a0, s16 *, 0x12) = 0xA;
    temp_a1 = ((((s32) var_s3 % 10) + 0x1E3) * 0x14) + 0x80101D90;
    M2C_FIELD(temp_a0, s8 *, 0xC) = (s8) M2C_FIELD(temp_a1, u16 *, 0xA);
    M2C_FIELD(temp_a0, s8 *, 0xD) = (s8) M2C_FIELD(temp_a1, u16 *, 0xC);
    M2C_FIELD(temp_a0, u16 *, 0xE) = (u16) M2C_FIELD(temp_a1, u16 *, 6);
    temp_a2 = M2C_FIELD((void *)0x8009E78C, void **, 0);
    M2C_FIELD(temp_a0, s32 *, 0) = (s32) ((M2C_FIELD(temp_a0, s32 *, 0) & 0xFF000000) | (M2C_FIELD(temp_a2, s32 *, 0x80) & 0xFFFFFF));
    M2C_FIELD(temp_a2, s32 *, 0x80) = (s32) ((M2C_FIELD(temp_a2, s32 *, 0x80) & 0xFF000000) | ((s32) temp_a0 & 0xFFFFFF));
    temp_s0 = M2C_FIELD((void *)0x8009E888, void **, 0);
    M2C_FIELD((void *)0x8009E888, void **, 0) = (void *) (temp_s0 + 0xC);
    SetDrawMode(temp_s0, 0, 1, M2C_FIELD(temp_a1, u16 *, 8), 0);
    temp_a0_2 = M2C_FIELD((void *)0x8009E78C, void **, 0);
    M2C_FIELD(temp_s0, s32 *, 0) = (s32) ((M2C_FIELD(temp_s0, s32 *, 0) & 0xFF000000) | (M2C_FIELD(temp_a0_2, s32 *, 0x80) & 0xFFFFFF));
    M2C_FIELD(temp_a0_2, s32 *, 0x80) = (s32) ((M2C_FIELD(temp_a0_2, s32 *, 0x80) & 0xFF000000) | ((s32) temp_s0 & 0xFFFFFF));
    var_s1 += 1;
    var_s3 += 0xD;
    if (var_s1 < 0xF) {
        goto loop_9;
    }
    var_s2_2 += 1;
    if ((s32) var_s2_2 < 0xE) {
        goto loop_8;
    }
    auto_leaf_80047398(0, 0x80, 0);
    var_s2_3 = 0;
    var_s1_2 = 0 << 5;
loop_12:
    temp_s0_2 = &sp20[var_s2_3];
    xbuild_800473ac(var_s1_2 + 0x24, temp_s6, 8, 0 - ((s32) (M2C_FIELD(temp_s0_2, u16 *, 0) << 0x10) >> 0x12));
    xbuild_800473ac(0x11C - var_s1_2, temp_s6, -8, 0 - ((s32) (M2C_FIELD(temp_s0_2, u16 *, 8) << 0x10) >> 0x12));
    var_s2_3 += 1;
    var_s1_2 = var_s2_3 << 5;
    if (var_s2_3 < 4) {
        goto loop_12;
    }
    var_s2_4 = 0;
loop_14:
    temp_s0_3 = game_rand16();
    temp_v1 = &sp20[var_s2_4];
    temp_a0_3 = M2C_FIELD(temp_v1, u16 *, 0) + ((temp_s0_3 & 0x1F) - (game_rand16() & 0x1F));
    M2C_FIELD(temp_v1, u16 *, 0) = temp_a0_3;
    if (!(var_s7 & 0x40)) {
        goto block_16;
    }
    var_v0 = temp_a0_3 + 1;
    goto block_17;
block_16:
    var_v0 = M2C_FIELD(&sp20[var_s2_4], u16 *, 0) - 1;
block_17:
    M2C_FIELD(&sp20[var_s2_4], u16 *, 0) = var_v0;
    temp_v1_2 = &sp20[var_s2_4];
    var_v0_2 = var_s2_4 * 2;
    if ((s16) M2C_FIELD(temp_v1_2, u16 *, 0) < 0x80) {
        goto block_19;
    }
    M2C_FIELD(temp_v1_2, u16 *, 0) = 0x7F;
    var_v0_2 = var_s2_4 * 2;
block_19:
    temp_v1_3 = (s16 *)((u8 *)sp20 + var_v0_2);
    if (M2C_FIELD(temp_v1_3, s16 *, 0) >= 0) {
        goto block_21;
    }
    M2C_FIELD(temp_v1_3, s16 *, 0) = 0;
block_21:
    var_s2_4 += 1;
    if (var_s2_4 < 8) {
        goto loop_14;
    }
    sp20[2] = game_rand16(temp_a0_3) & 0x7F;
    xbuild_80047a14(0xAA, 0xAC, 0x29C, 1, 0, 0x48, 0);
    xbuild_80047a14(0x10C, 0xA2, 0x29D, 1, 0, 0x48, 0);
    auto_leaf_800472fc(0, 0x40, 0);
    var_s2_5 = 0;
    var_a0 = 0;
loop_23:
    xbuild_80047310(var_a0, 0U, var_s2_5, temp_s6);
    var_s2_5 += 0x10;
    var_a0 = var_s2_5;
    if (var_s2_5 < 0x140) {
        goto loop_23;
    }
    var_s2_6 = 0;
    if (temp_s6 == 0) {
        goto block_27;
    }
loop_26:
    xbuild_80047310(0, var_s2_6, 0x140, var_s2_6);
    var_s2_6 += 0x10;
    if (var_s2_6 < temp_s6) {
        goto loop_26;
    }
block_27:
    auto_leaf_800472fc(0, 0x40, 0);
    temp_hi = var_s7 % temp_s6;
    temp_s7 = var_s7 / temp_s6;
    xbuild_80047310(0, temp_hi, 0x140, temp_hi);
    auto_leaf_800472fc(0, 0x48, 0);
    temp_t0 = sp38 + (game_rand16() & 0x3F);
    sp38 = temp_t0;
    temp_s0_4 = temp_t0 >> 2;
    xbuild_80047310(0xBA, (u32) temp_s0_4, 0x140, (u32) temp_s0_4);
    if (temp_s6 >= (u32) temp_s0_4) {
        goto block_29;
    }
    sp38 = 0;
block_29:
    auto_func_80048c94();
    drawsync(0);
    var_s2_7 = 0;
    if (sp30 != 0) {
        goto block_33;
    }
loop_31:
    xbuild_80044fa8(M2C_FIELD(((var_s2_7 * 4) + ((M2C_FIELD((s32 *)0x8009D204, s32 *, 0) * 0x10) + 0x8008B918)), s32 *, 0));
    xbuild_80044e74(0x14, (var_s2_7 * 0x10) + 0x14);
    var_s2_7 += 1;
    auto_func_80045ed0();
    if (var_s2_7 >= 4) {
        goto block_35;
    }
    goto loop_31;
block_33:
loop_34:
    xbuild_80044fa8(M2C_FIELD(((var_s2_7 * 4) + ((M2C_FIELD((void *)0x8009D204, s32 *, 0) << 5) + 0x8008B928)), s32 *, 0));
    xbuild_80044e74(0x14, (var_s2_7 * 0x10) + 0x14);
    var_s2_7 += 1;
    auto_func_80045ed0();
    if (var_s2_7 < 8) {
        goto loop_34;
    }
block_35:
    xbuild_80044fa8(M2C_FIELD(((M2C_FIELD((void *)0x8009D204, s32 *, 0) * 4) + 0x800A0000), s32 *, -0x2D38));
    auto_func_80046274(0x96);
    auto_func_80045ed0();
    xbuild_800458b4();
    auto_func_80048c94();
    auto_func_800488d8();
    if (temp_s7 < 0x3DU) {
        goto block_37;
    }
    if (M2C_FIELD((u16 *)0x80176218, u16 *, 0) & 0x20) {
        goto block_38;
    }
block_37:
    var_s7 = temp_s7 + 1;
    goto loop_3;
block_38:
    auto_func_80046328(1);
    return;
}

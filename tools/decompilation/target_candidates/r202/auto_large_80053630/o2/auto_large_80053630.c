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
extern M2C_UNK LoadImage();
extern M2C_UNK SetDrawMode();
extern s32 auto_func_800199d8();
extern M2C_UNK auto_func_80019ac8();
extern s32 auto_func_8001a0bc();
extern M2C_UNK auto_func_80044acc();
extern M2C_UNK auto_func_80045ed0();
extern M2C_UNK auto_func_80046274();
extern M2C_UNK auto_func_80046c08();
extern M2C_UNK auto_func_80048b30();
extern M2C_UNK auto_func_80048c94();
extern s32 auto_func_80049984();
extern M2C_UNK auto_func_800524e8();
extern M2C_UNK auto_func_80055a50();
extern M2C_UNK auto_func_80055a88();
extern M2C_UNK auto_func_8005b9d8();
extern M2C_UNK auto_func_8006849c();
extern M2C_UNK auto_leaf_80045064();
extern M2C_UNK auto_unusual_80045fc0();
extern M2C_UNK drawsync();
extern M2C_UNK libapi_printf();
extern s32 xbuild_8001b448();
extern M2C_UNK xbuild_80044e74();
extern M2C_UNK xbuild_80044ec8();
extern M2C_UNK xbuild_80044fa8();
extern M2C_UNK xbuild_8004507c();
extern M2C_UNK xbuild_800458b4();
extern M2C_UNK xbuild_80048bf8();
extern M2C_UNK xbuild_80048c24();
extern M2C_UNK xbuild_80049028();
extern M2C_UNK xbuild_80049080();

void auto_large_80053630(void) {
    M2C_UNK sp20;
    s16 sp1020;
    s16 sp1022;
    s16 sp1024;
    s16 sp1026;
    M2C_UNK sp1028;
    M2C_UNK sp1050;
    s32 sp1078;
    s32 sp107C;
    s32 sp1080;
    s32 sp1088;
    s32 sp1090;
    s32 sp1098;
    s32 sp10A0;
    s32 sp10A8;
    s32 sp10B0;
    s32 sp10B8;
    s32 sp10C0;
    s32 sp10C8;
    s32 sp10D0;
    M2C_UNK *sp10D8;
    M2C_UNK *var_a1_4;
    M2C_UNK *var_a1_5;
    s16 temp_a2_6;
    s32 temp_a2_5;
    s32 temp_s0;
    s32 temp_s0_4;
    s32 temp_t1_2;
    s32 temp_t5;
    s32 temp_v0_3;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a0_4;
    s32 var_a1_2;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s1_4;
    s32 var_s1_5;
    s32 var_s4;
    s32 var_s5;
    s32 var_v0;
    s32 var_v1;
    u16 *var_v1_2;
    u16 temp_t1;
    u16 temp_v0;
    u16 temp_v0_2;
    u16 temp_v1_3;
    u16 temp_v1_4;
    u16 var_a1;
    u16 var_a1_3;
    u32 temp_v1;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_a0_3;
    void *temp_a0_4;
    void *temp_a0_5;
    void *temp_a0_6;
    void *temp_a1;
    void *temp_a2;
    void *temp_a2_2;
    void *temp_a2_3;
    void *temp_a2_4;
    void *temp_a3;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_v1_2;

    sp10B0 = 1;
    sp10A8 = 1;
    sp10A0 = 1;
    sp1090 = 0;
    sp1088 = 0;
    sp1098 = 1;
    M2C_FIELD((s32 *)0x8009E738, s32 *, 0) = 0;
    xbuild_8004507c(M2C_FIELD((s32 *)0x8008B110, s32 *, 0), 0x12);
loop_1:
    auto_func_80055a50();
    auto_func_80019ac8(0, 0, 1);
    var_a0 = -2;
    if (M2C_FIELD((s32 *)0x800874C4, s32 *, 0) == 0) {
        goto block_4;
    }
    var_a0 = -1;
    if (M2C_FIELD((s32 *)0x800874D0, s32 *, 0) != 0) {
        goto block_4;
    }
    var_a0 = -3;
    if (M2C_FIELD((s32 *)0x800874C8, s32 *, 0) == 0) {
        goto block_5;
    }
block_4:
    auto_func_800524e8(var_a0, 0);
block_5:
    if (M2C_FIELD((void *)0x800874C4, s32 *, 0) == 0) {
        goto block_8;
    }
    if (M2C_FIELD((void *)0x800874D0, s32 *, 0) != 0) {
        goto block_8;
    }
    if (M2C_FIELD((void *)0x800874C8, s32 *, 0) == 0) {
        goto loop_11;
    }
block_8:
    auto_func_80055a88();
    return;
block_9:
    var_a0_2 = -2;
    goto block_22;
block_10:
    libapi_printf(0x80013B2C);
loop_11:
    auto_func_80055a50();
    sp1080 = xbuild_8001b448(0, 0, &sp20, &sp1078);
    auto_func_80055a88();
    libapi_printf(0x80013B10, sp1080, sp1078);
    if (sp1078 < 0x10) {
        goto block_13;
    }
    sp1078 = 0xF;
block_13:
    sp10B8 = (sp1080 + 0xF) - sp1078;
    sp10C8 = 0xF - sp1078;
    if (sp10B8 < 0x10) {
        goto block_15;
    }
    sp10B8 = 0xF;
block_15:
    sp10D0 = 0;
    temp_v1 = 0x140 - (sp10B8 * 0x11);
    sp10C0 = (s32) (temp_v1 + (temp_v1 >> 0x1F)) >> 1;
    var_s5 = sp1080 - 1;
    sp10D8 = &sp20;
loop_16:
    auto_func_80055a50();
    temp_s0 = auto_func_800199d8(0, 0);
    auto_func_80055a88();
    var_a0_2 = -2;
    if (temp_s0 != 0) {
        goto block_22;
    }
    if (sp10D0 < 0x40) {
        goto block_23;
    }
    auto_func_80019ac8(0, 0, 0);
    sp10D0 = 0;
    if (M2C_FIELD((void *)0x800874C4, s32 *, 0) == 0) {
        goto block_9;
    }
    var_a0_2 = -1;
    if (M2C_FIELD((void *)0x800874D0, s32 *, 0) != 0) {
        goto block_22;
    }
    var_a0_2 = -3;
    if (M2C_FIELD((void *)0x800874C8, s32 *, 0) != 0) {
        goto block_22;
    }
    if (M2C_FIELD((s32 *)0x800874D4, s32 *, 0) != 0) {
        goto block_23;
    }
block_22:
    auto_func_800524e8(var_a0_2, 0);
    return;
block_23:
    M2C_FIELD((void *)0x8009E738, s32 *, 0) = 0;
    temp_t5 = sp1088 + 1;
    sp1088 = temp_t5;
    if (temp_t5 < 3) {
        goto block_25;
    }
    sp1088 = 0;
    sp1090 = sp1090 == 0;
block_25:
    auto_func_80046c08(0);
    if (M2C_FIELD((s32 *)0x800ED0D4, s32 *, 0) == 0) {
        goto block_27;
    }
    auto_func_8005b9d8(0, 1);
block_27:
    auto_leaf_80045064(0xC4, 0xC4, 0xC4);
    xbuild_80044fa8(M2C_FIELD((0x8008C058 + (M2C_FIELD((s32 *)0x8009D204, s32 *, 0) * 0x14)), s32 *, 0));
    auto_func_80046274(0x1E);
    auto_func_80045ed0();
    xbuild_80044fa8(M2C_FIELD(((M2C_FIELD((void *)0x8009D204, s32 *, 0) * 0x14) + 0x8008C058), s32 *, 4));
    xbuild_80044e74(0x18, 0x4C);
    auto_func_80045ed0();
    xbuild_80044fa8(M2C_FIELD(((sp10C8 * 4) + ((M2C_FIELD((void *)0x8009D204, s32 *, 0) << 6) + 0x8008BFDC)), s32 *, 0));
    auto_unusual_80045fc0(&sp107C, 0);
    xbuild_80044e74(0x128 - sp107C, 0x4C);
    auto_func_80045ed0();
    if (var_s5 < 0) {
        goto block_29;
    }
    xbuild_80044fa8(M2C_FIELD(((M2C_FIELD((sp10D8 + (var_s5 << 8)), s32 *, 0xFC) * 4) + ((M2C_FIELD((void *)0x8009D204, s32 *, 0) * 0x3C) + 0x8008C01C)), s32 *, -4));
    auto_unusual_80045fc0(&sp107C, 0);
    xbuild_80044e74(0x128 - sp107C, 0x6F);
    auto_func_80045ed0();
    auto_leaf_80045064(0x80, 0x80, 0x80);
    xbuild_80044fa8(M2C_FIELD(((M2C_FIELD((void *)0x8009D204, s32 *, 0) * 0x14) + 0x8008C058), s32 *, 8));
    auto_func_80046274(0xB6);
    auto_func_80045ed0();
block_29:
    xbuild_80044fa8(M2C_FIELD(((M2C_FIELD((void *)0x8009D204, s32 *, 0) * 0x14) + 0x8008C058), s32 *, 0xC));
    auto_func_80046274(0xC8);
    auto_func_80045ed0();
    if (var_s5 < 0) {
        goto block_35;
    }
    if (sp1090 == 0) {
        goto block_35;
    }
    var_s1 = 0;
    var_a1 = 0x5C;
    temp_t1 = sp10C0 + (var_s5 * 0x11);
loop_32:
    temp_a2 = M2C_FIELD((void **)0x8009E888, void **, 0);
    var_s1 += 1;
    M2C_FIELD((void *)0x8009E888, void **, 0) = (void *) (temp_a2 + 0x10);
    M2C_FIELD(temp_a2, s8 *, 3) = 3;
    M2C_FIELD(temp_a2, s8 *, 7) = 0x40;
    M2C_FIELD(temp_a2, s8 *, 4) = 0xFF;
    M2C_FIELD(temp_a2, s8 *, 5) = 0xFF;
    M2C_FIELD(temp_a2, s8 *, 6) = 0xFF;
    temp_a0 = M2C_FIELD((void **)0x8009E78C, void **, 0);
    M2C_FIELD(temp_a2, u16 *, 8) = temp_t1;
    M2C_FIELD(temp_a2, u16 *, 0xC) = (u16) (temp_t1 + 0x11);
    M2C_FIELD(temp_a2, u16 *, 0xE) = var_a1;
    M2C_FIELD(temp_a2, u16 *, 0xA) = var_a1;
    M2C_FIELD(temp_a2, s32 *, 0) = (s32) ((M2C_FIELD(temp_a2, s32 *, 0) & 0xFF000000) | (M2C_FIELD(temp_a0, s32 *, 0x80) & 0xFFFFFF));
    M2C_FIELD(temp_a0, s32 *, 0x80) = (s32) ((M2C_FIELD(temp_a0, s32 *, 0x80) & 0xFF000000) | ((s32) temp_a2 & 0xFFFFFF));
    var_a1 += 0x11;
    if (var_s1 < 2) {
        goto loop_32;
    }
    var_s1_2 = 0;
    var_v1 = var_s5;
loop_34:
    temp_a2_2 = M2C_FIELD((void *)0x8009E888, void **, 0);
    var_s1_2 += 1;
    M2C_FIELD((void *)0x8009E888, void **, 0) = (void *) (temp_a2_2 + 0x10);
    M2C_FIELD(temp_a2_2, s8 *, 3) = 3;
    M2C_FIELD(temp_a2_2, s8 *, 7) = 0x40;
    M2C_FIELD(temp_a2_2, s8 *, 4) = 0xFF;
    M2C_FIELD(temp_a2_2, s8 *, 5) = 0xFF;
    M2C_FIELD(temp_a2_2, s8 *, 6) = 0xFF;
    temp_a1 = M2C_FIELD((void *)0x8009E78C, void **, 0);
    M2C_FIELD(temp_a2_2, u16 *, 0xA) = 0x5CU;
    M2C_FIELD(temp_a2_2, u16 *, 0xE) = 0x6DU;
    temp_v0 = sp10C0 + (var_v1 * 0x11);
    M2C_FIELD(temp_a2_2, u16 *, 0xC) = temp_v0;
    M2C_FIELD(temp_a2_2, u16 *, 8) = temp_v0;
    M2C_FIELD(temp_a2_2, s32 *, 0) = (s32) ((M2C_FIELD(temp_a2_2, s32 *, 0) & 0xFF000000) | (M2C_FIELD(temp_a1, s32 *, 0x80) & 0xFFFFFF));
    M2C_FIELD(temp_a1, s32 *, 0x80) = (s32) ((M2C_FIELD(temp_a1, s32 *, 0x80) & 0xFF000000) | ((s32) temp_a2_2 & 0xFFFFFF));
    var_v1 = var_s5 + var_s1_2;
    if (var_s1_2 < 2) {
        goto loop_34;
    }
block_35:
    temp_t1_2 = sp10B8 + 1;
    var_s1_3 = 0;
    if (temp_t1_2 <= 0) {
        goto block_38;
    }
    var_a1_2 = sp10C0;
loop_37:
    temp_a2_3 = M2C_FIELD((void *)0x8009E888, void **, 0);
    var_s1_3 += 1;
    M2C_FIELD((void *)0x8009E888, void **, 0) = (void *) (temp_a2_3 + 0x10);
    M2C_FIELD(temp_a2_3, s8 *, 3) = 3;
    M2C_FIELD(temp_a2_3, s8 *, 7) = 0x40;
    M2C_FIELD(temp_a2_3, s8 *, 4) = 0x40;
    M2C_FIELD(temp_a2_3, s8 *, 5) = 0x40;
    M2C_FIELD(temp_a2_3, s8 *, 6) = 0x40;
    M2C_FIELD(temp_a2_3, u16 *, 0xC) = (u16) var_a1_2;
    M2C_FIELD(temp_a2_3, u16 *, 8) = (u16) var_a1_2;
    M2C_FIELD(temp_a2_3, u16 *, 0xA) = 0x5CU;
    M2C_FIELD(temp_a2_3, u16 *, 0xE) = 0x6DU;
    temp_a0_2 = M2C_FIELD((void *)0x8009E78C, void **, 0);
    M2C_FIELD(temp_a2_3, s32 *, 0) = (s32) ((M2C_FIELD(temp_a2_3, s32 *, 0) & 0xFF000000) | (M2C_FIELD(temp_a0_2, s32 *, 0x80) & 0xFFFFFF));
    M2C_FIELD(temp_a0_2, s32 *, 0x80) = (s32) ((M2C_FIELD(temp_a0_2, s32 *, 0x80) & 0xFF000000) | ((s32) temp_a2_3 & 0xFFFFFF));
    var_a1_2 += 0x11;
    if (var_s1_3 < temp_t1_2) {
        goto loop_37;
    }
block_38:
    var_s1_4 = 0;
    var_a1_3 = 0x5C;
loop_39:
    temp_a2_4 = M2C_FIELD((void *)0x8009E888, void **, 0);
    var_s1_4 += 1;
    M2C_FIELD((void *)0x8009E888, void **, 0) = (void *) (temp_a2_4 + 0x10);
    M2C_FIELD(temp_a2_4, s8 *, 3) = 3;
    M2C_FIELD(temp_a2_4, s8 *, 7) = 0x40;
    M2C_FIELD(temp_a2_4, s8 *, 4) = 0x40;
    M2C_FIELD(temp_a2_4, s8 *, 5) = 0x40;
    M2C_FIELD(temp_a2_4, s8 *, 6) = 0x40;
    temp_a0_3 = M2C_FIELD((void *)0x8009E78C, void **, 0);
    M2C_FIELD(temp_a2_4, u16 *, 0xC) = (u16) (sp10C0 + (sp10B8 * 0x11));
    M2C_FIELD(temp_a2_4, u16 *, 0xE) = var_a1_3;
    M2C_FIELD(temp_a2_4, u16 *, 0xA) = var_a1_3;
    M2C_FIELD(temp_a2_4, u16 *, 8) = (u16) sp10C0;
    M2C_FIELD(temp_a2_4, s32 *, 0) = (s32) ((M2C_FIELD(temp_a2_4, s32 *, 0) & 0xFF000000) | (M2C_FIELD(temp_a0_3, s32 *, 0x80) & 0xFFFFFF));
    M2C_FIELD(temp_a0_3, s32 *, 0x80) = (s32) ((M2C_FIELD(temp_a0_3, s32 *, 0x80) & 0xFF000000) | ((s32) temp_a2_4 & 0xFFFFFF));
    var_a1_3 += 0x11;
    if (var_s1_4 < 2) {
        goto loop_39;
    }
    temp_v1_2 = M2C_FIELD((void *)0x8009E888, void **, 0);
    M2C_FIELD((void *)0x8009E888, void **, 0) = (void *) (temp_v1_2 + 0x18);
    M2C_FIELD(temp_v1_2, s8 *, 3) = 5;
    M2C_FIELD(temp_v1_2, s8 *, 7) = 0x28;
    M2C_FIELD(temp_v1_2, s8 *, 4) = 0x20;
    M2C_FIELD(temp_v1_2, s8 *, 5) = 0x20;
    M2C_FIELD(temp_v1_2, s8 *, 6) = 0x20;
    M2C_FIELD(temp_v1_2, u16 *, 0xA) = 0x5CU;
    M2C_FIELD(temp_v1_2, u16 *, 8) = (u16) sp10C0;
    M2C_FIELD(temp_v1_2, u16 *, 0xE) = 0x5CU;
    temp_v0_2 = sp10C0 + (sp10B8 * 0x11);
    M2C_FIELD(temp_v1_2, u16 *, 0xC) = temp_v0_2;
    M2C_FIELD(temp_v1_2, s16 *, 0x12) = 0x6D;
    M2C_FIELD(temp_v1_2, s16 *, 0x16) = 0x6D;
    temp_a0_4 = M2C_FIELD((void *)0x8009E78C, void **, 0);
    M2C_FIELD(temp_v1_2, u16 *, 0x14) = temp_v0_2;
    M2C_FIELD(temp_v1_2, u16 *, 0x10) = (u16) sp10C0;
    temp_a2_5 = (M2C_FIELD(temp_v1_2, s32 *, 0) & 0xFF000000) | (M2C_FIELD(temp_a0_4, s32 *, 0x80) & 0xFFFFFF);
    M2C_FIELD(temp_v1_2, s32 *, 0) = temp_a2_5;
    M2C_FIELD(temp_a0_4, s32 *, 0x80) = (s32) ((M2C_FIELD(temp_a0_4, s32 *, 0x80) & 0xFF000000) | ((s32) temp_v1_2 & 0xFFFFFF));
    auto_func_80048c94(temp_a0_4, 0xFF000000, temp_a2_5, 0xFFFFFF);
    var_s1_5 = 0;
    if (sp1080 <= 0) {
        goto block_43;
    }
    var_s4 = 1;
loop_42:
    sp1024 = 4;
    sp1026 = 0x10;
    temp_v1_3 = M2C_FIELD((void *)0x8010559C, u16 *, 0);
    temp_s0_2 = sp10D8 + (var_s1_5 << 8);
    temp_a2_6 = ((u16) M2C_FIELD((void *)0x8010559C, u16 *, 2) >> 2) + ((temp_v1_3 & 0xF) << 6);
    sp1020 = temp_a2_6;
    sp1022 = M2C_FIELD((void *)0x8010559C, u16 *, 4) + ((temp_v1_3 & 0x10) * 0x10);
    LoadImage(&sp1020, temp_s0_2, temp_a2_6);
    drawsync(0);
    sp1024 = 0x10;
    temp_v1_4 = M2C_FIELD((void *)0x8010559C, u16 *, -2);
    sp1026 = 1;
    sp1020 = (temp_v1_4 & 0x3F) * 0x10;
    sp1022 = (temp_v1_4 >> 6) & 0x1FF;
    LoadImage(&sp1020, temp_s0_2 + 0x80);
    drawsync(0);
    temp_a0_5 = M2C_FIELD((void *)0x8009E888, void **, 0);
    M2C_FIELD((void *)0x8009E888, void **, 0) = (void *) (temp_a0_5 + 0x14);
    M2C_FIELD(temp_a0_5, s8 *, 3) = 4;
    M2C_FIELD(temp_a0_5, s8 *, 7) = 0x65;
    M2C_FIELD(temp_a0_5, u16 *, 0x10) = 0x10U;
    M2C_FIELD(temp_a0_5, s16 *, 0x12) = 0x10;
    M2C_FIELD(temp_a0_5, u16 *, 8) = (u16) (sp10C0 + var_s4);
    M2C_FIELD(temp_a0_5, u16 *, 0xA) = 0x5DU;
    M2C_FIELD(temp_a0_5, u16 *, 0xC) = (s8) M2C_FIELD((void *)0x8010559C, u16 *, 2);
    var_s1_5 += 1;
    M2C_FIELD(temp_a0_5, s8 *, 0xD) = (s8) M2C_FIELD((void *)0x8010559C, u16 *, 4);
    M2C_FIELD(temp_a0_5, u16 *, 0xE) = (u16) M2C_FIELD((void *)0x8010559C, u16 *, -2);
    temp_a3 = M2C_FIELD((void *)0x8009E78C, void **, 0);
    M2C_FIELD(temp_a0_5, s32 *, 0) = (s32) ((M2C_FIELD(temp_a0_5, s32 *, 0) & 0xFF000000) | (M2C_FIELD(temp_a3, s32 *, 0x80) & 0xFFFFFF));
    M2C_FIELD(temp_a3, s32 *, 0x80) = (s32) ((M2C_FIELD(temp_a3, s32 *, 0x80) & 0xFF000000) | ((s32) temp_a0_5 & 0xFFFFFF));
    temp_s0_3 = M2C_FIELD((void *)0x8009E888, void **, 0);
    M2C_FIELD((void *)0x8009E888, void **, 0) = (void *) (temp_s0_3 + 0xC);
    SetDrawMode(temp_s0_3, 0, 1, M2C_FIELD((void *)0x8010559C, u16 *, 0), 0);
    temp_a0_6 = M2C_FIELD((void *)0x8009E78C, void **, 0);
    M2C_FIELD(temp_s0_3, s32 *, 0) = (s32) ((M2C_FIELD(temp_s0_3, s32 *, 0) & 0xFF000000) | (M2C_FIELD(temp_a0_6, s32 *, 0x80) & 0xFFFFFF));
    M2C_FIELD(temp_a0_6, s32 *, 0x80) = (s32) ((M2C_FIELD(temp_a0_6, s32 *, 0x80) & 0xFF000000) | ((s32) temp_s0_3 & 0xFFFFFF));
    auto_func_80048c94(temp_a0_6);
    var_s4 += 0x11;
    if (var_s1_5 < sp1080) {
        goto loop_42;
    }
block_43:
    auto_func_80044acc(0x1E, 0x80, 0x104, 0x28, 0x18, 0x18, 0x18, 0x80);
    auto_func_80048c94();
    if (var_s5 < 0) {
        goto block_51;
    }
    var_a0_3 = 0;
    var_a1_4 = sp10D8;
    var_v1_2 = sp10D8 + (var_s5 << 8) + 0xA0;
loop_45:
    M2C_FIELD(var_a1_4, u16 *, 0x1008) = (u16) M2C_FIELD(var_v1_2, u16 *, 0);
    var_a0_3 += 1;
    if (M2C_FIELD(var_v1_2, u16 *, 0) == 0) {
        goto block_47;
    }
    var_v1_2 += 2;
    var_a1_4 += 2;
    if (var_a0_3 < 0x10) {
        goto loop_45;
    }
block_47:
    var_a0_4 = 0;
    var_a1_5 = sp10D8;
loop_48:
    M2C_FIELD(var_a1_5, u16 *, 0x1030) = (u16) M2C_FIELD(var_v1_2, u16 *, 0);
    var_v1_2 += 2;
    if (M2C_FIELD(var_v1_2, u16 *, 0) == 0) {
        goto block_50;
    }
    var_a0_4 += 1;
    var_a1_5 += 2;
    if (var_a0_4 < 0x10) {
        goto loop_48;
    }
block_50:
    M2C_FIELD((void *)0x8009E738, s32 *, 0) = 1;
    auto_leaf_80045064(0xC4, 0xC4, 0xC4);
    xbuild_80044e74(0x20, 0x82);
    xbuild_80044ec8(&sp1028);
    auto_func_80045ed0();
    xbuild_80044e74(0x20, 0x93);
    xbuild_80044ec8(&sp1050);
    auto_func_80045ed0();
    xbuild_800458b4();
    auto_func_80048c94();
    drawsync(0);
block_51:
    M2C_FIELD((void *)0x8009E738, s32 *, 0) = 0;
    auto_func_80048b30(4);
    if (var_s5 < 0) {
        goto block_57;
    }
    if (!(M2C_FIELD((u16 *)0x80176218, u16 *, 0) & 0x20)) {
        goto block_57;
    }
    if (sp10A8 != 0) {
        goto block_58;
    }
    xbuild_80049028();
    xbuild_80048bf8();
    sp10A8 = 1;
    temp_s0_4 = auto_func_80049984(M2C_FIELD(((M2C_FIELD((void *)0x8009D204, s32 *, 0) * 0x14) + 0x8008C058), s32 *, 0x10));
    xbuild_80048c24();
    xbuild_80049080();
    if (temp_s0_4 == 0) {
        goto block_58;
    }
    temp_v0_3 = auto_func_8001a0bc(0, 0, sp10D8 + (var_s5 << 8) + 0xE4);
    if (temp_v0_3 == 0) {
        goto block_10;
    }
    auto_func_800524e8(temp_v0_3, 7);
    goto loop_1;
block_57:
    sp10A8 = 0;
block_58:
    if (!(M2C_FIELD((void *)0x80176218, u16 *, 0) & 0x40)) {
        goto block_61;
    }
    if (sp10B0 == 0) {
        goto block_77;
    }
    goto block_62;
block_61:
    sp10B0 = 0;
block_62:
    if (!(M2C_FIELD((void *)0x80176218, u16 *, 0) & 0x8000)) {
        goto block_68;
    }
    if (sp1098 != 0) {
        goto block_69;
    }
    var_s5 -= 1;
    sp1098 = 1;
    if (var_s5 >= 0) {
        goto block_66;
    }
    var_s5 = sp1080 - 1;
block_66:
    if (sp1080 < 2) {
        goto block_69;
    }
    auto_func_8006849c(4, 0xE0);
    goto block_69;
block_68:
    sp1098 = 0;
block_69:
    if (!(M2C_FIELD((void *)0x80176218, u16 *, 0) & 0x2000)) {
        goto block_75;
    }
    if (sp10A0 != 0) {
        goto block_76;
    }
    sp10A0 = 1;
    var_s5 += 1;
    var_v0 = sp1080 < 2;
    if (var_s5 < sp1080) {
        goto block_73;
    }
    var_s5 = 0;
    var_v0 = sp1080 < 2;
block_73:
    if (var_v0 != 0) {
        goto block_76;
    }
    auto_func_8006849c(4, 0xE0);
    goto block_76;
block_75:
    sp10A0 = 0;
block_76:
    sp10D0 += 1;
    goto loop_16;
block_77:
    return;
}

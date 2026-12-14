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
extern M2C_UNK auto_func_80046328();
extern M2C_UNK auto_func_80046c08();
extern M2C_UNK auto_func_800491ac();
extern M2C_UNK auto_func_80053450();
extern M2C_UNK auto_func_8005a27c();
extern M2C_UNK auto_func_8005a8a4();
extern M2C_UNK auto_func_8005b754();
extern M2C_UNK auto_func_8005be58();
extern s32 auto_func_800677b0();
extern M2C_UNK auto_func_80067a4c();
extern M2C_UNK auto_func_80067c80();
extern s32 auto_func_80067d84();
extern M2C_UNK auto_func_8006a1e0();
extern M2C_UNK auto_func_8006ae08();
extern M2C_UNK auto_func_8006ba20();
extern M2C_UNK auto_leaf_8001b6f4();
extern M2C_UNK auto_switch_8002904c();
extern s32 func_80046bcc();
extern M2C_UNK init_mainman_player_ecd();
extern M2C_UNK libapi_printf();
extern M2C_UNK libapi_strcpy();
extern M2C_UNK load_level_resources();
extern M2C_UNK muf_loader();
extern s32 split_80047238();
extern M2C_UNK sprintf();
extern M2C_UNK xbuild_8004849c();
extern M2C_UNK xbuild_8006a0b8();

s32 auto_func_80043148(void) {
    u32 filename_words[16];
    u32 text_words[16];
    M2C_UNK var_s2;
    s16 temp_a0;
    s16 temp_a3;
    s16 var_a0;
    s32 *var_a1;
    s32 temp_a0_2;
    s32 var_s3;
    s32 var_v0;
    s32 var_v0_3;
    s32 var_v1;
    u16 temp_v0;
    u32 var_v0_2;
    void *var_a1_2;

    var_s2 = 0;
    M2C_FIELD((u16 *)0x8009E79A, u16 *, 0) = -1U;
    M2C_FIELD(saved_reg_gp, u16 *, 0x1860) = 0U;
    var_s3 = 1;
    auto_func_80067c80();
    filename_words[0] = M2C_FIELD((void *)0x80012690, s32 *, 0);
    filename_words[1] = M2C_FIELD((void *)0x80012690, s32 *, 4);
    M2C_FIELD(filename_words, s16 *, 8) = M2C_FIELD((void *)0x80012690, s16 *, 8);
    M2C_FIELD(filename_words, s8 *, 10) = M2C_FIELD((void *)0x80012690, s8 *, 0xA);
    M2C_FIELD(filename_words, u8 *, 9) = M2C_FIELD((u8 *)0x8009E8CE, u8 *, 0) + 0x30;
loop_1:
    if ((auto_func_80067d84(filename_words) << 0x10) == 0) {
        goto block_3;
    }
    libapi_printf(0x8001269C, filename_words);
    auto_func_8005b754(1, 0x800126BC);
    goto loop_1;
block_3:
    auto_func_80067c80();
loop_4:
    M2C_FIELD((s32 *)0x801010C0, s32 *, 0) = 0;
    if (M2C_FIELD((s16 *)0x8009E906, s16 *, 0) == 0) {
        goto loop_7;
    }
loop_5:
    if ((auto_func_800677b0(M2C_FIELD((s32 *)0x8008A3B8, s32 *, 0)) << 0x10) == 0) {
        goto block_9;
    }
    libapi_printf(0x800126C8, (s32 *) M2C_FIELD((s16 *)0x8009E824, s16 *, 0));
    auto_func_8005b754(1, 0x800126F0);
    goto loop_5;
loop_7:
    if ((auto_func_800677b0(M2C_FIELD(((M2C_FIELD((void *)0x8009E824, s16 *, 0) * 0x18) + 0x8008A2BC), s32 *, 0xC)) << 0x10) == 0) {
        goto block_9;
    }
    libapi_printf(0x80012704, (s32 *) M2C_FIELD((void *)0x8009E824, s16 *, 0));
    auto_func_8005b754(1, 0x80012730);
    goto loop_7;
block_9:
    auto_func_80067a4c();
    if (M2C_FIELD((void *)0x8009E906, s16 *, 0) != 0) {
        goto block_16;
    }
    if (var_s3 == 0) {
        goto block_16;
    }
    var_a1 = ((s16) M2C_FIELD((void *)0x8009E8CE, u8 *, 0) * 8) + ((M2C_FIELD((void *)0x8009E824, s16 *, 0) << 5) + 0x8008AA34);
    if (M2C_FIELD((s32 *)0x8009E96C, s32 *, 0) == 0) {
        goto block_13;
    }
    var_a1 += 4;
block_13:
    libapi_strcpy(filename_words, M2C_FIELD(var_a1, s32 *, 0));
    if (M2C_FIELD(M2C_FIELD((void **)0x8009E78C, void **, 0), s32 *, 0x94) == 0xF0) {
        goto block_15;
    }
    M2C_FIELD(filename_words, u8 *, 7) = 0x50;
block_15:
    M2C_FIELD((s32 *)0x8009E738, s32 *, 0) = 1;
    temp_a3 = M2C_FIELD((void *)0x8009E824, s16 *, 0);
    sprintf(text_words, 0x80012740, temp_a3, temp_a3, (s32) (s16) M2C_FIELD((void *)0x8009E8CE, u8 *, 0));
    auto_func_8005a27c(filename_words, text_words);
    goto block_17;
block_16:
    auto_func_80046328(1);
block_17:
    load_level_resources(M2C_FIELD((void *)0x8009E824, s16 *, 0), var_s2);
    var_s2 = 0;
    init_mainman_player_ecd();
    auto_func_80046328(1);
    auto_switch_8002904c();
    if (M2C_FIELD((void *)0x8009E906, s16 *, 0) == 0) {
        goto block_21;
    }
loop_18:
    if ((func_80046bcc((s32 *)0x80012758) << 0x10) == 0) {
        goto block_20;
    }
    auto_func_8005b754(1, 0x8001276C);
    goto loop_18;
block_20:
    auto_func_80046328(1);
    auto_func_800491ac(0x280);
    goto block_32;
block_21:
    if (M2C_FIELD((s32 *)0x80156D88, s32 *, 0) == 0) {
        goto block_25;
    }
    if (M2C_FIELD((void *)0x801010C0, s32 *, 0) != 0) {
        goto block_25;
    }
    temp_v0 = M2C_FIELD(saved_reg_gp, u16 *, 0x1860) + 1;
    M2C_FIELD(saved_reg_gp, u16 *, 0x1860) = temp_v0;
    if ((s16) temp_v0 < 5) {
        goto block_26;
    }
    M2C_FIELD((void *)0x8009E79A, u16 *, 0) = -1U;
    M2C_FIELD((s16 *)0x8009E8C8, s16 *, 0) = 1;
    goto block_26;
block_25:
    M2C_FIELD(saved_reg_gp, u16 *, 0x1860) = 0U;
block_26:
    if (M2C_FIELD((void *)0x8009E8C8, s16 *, 0) == 0) {
        goto block_33;
    }
    libapi_strcpy(filename_words, M2C_FIELD((((s16) M2C_FIELD((void *)0x8009E8CE, u8 *, 0) * 4) + 0x80090000), s32 *, -0x53C4));
    if (M2C_FIELD(M2C_FIELD((void *)0x8009E78C, void **, 0), s32 *, 0x94) == 0xF0) {
        goto loop_29;
    }
    M2C_FIELD(filename_words, u8 *, 7) = 0x50;
loop_29:
    if ((func_80046bcc(filename_words) << 0x10) == 0) {
        goto block_31;
    }
    auto_func_8005b754(1, 0x80012778);
    goto loop_29;
block_31:
    auto_func_80046328(1);
    auto_func_800491ac(0x280);
    xbuild_8004849c(0, 0, 0);
block_32:
    auto_func_80046c08(1);
    return 0;
block_33:
    if (M2C_FIELD((void *)0x80156D88, s32 *, 0) == 0) {
        goto block_35;
    }
    var_s3 = 0;
    auto_func_8006ba20(1, (s16) M2C_FIELD((void *)0x8009E8CE, u8 *, 0));
    M2C_FIELD((void *)0x8009E79A, u16 *, 0) = (u16) M2C_FIELD((void *)0x8009E824, s16 *, 0);
    var_s2 = 1;
    goto block_66;
block_35:
    var_v1 = 0;
    if ((s16) M2C_FIELD((void *)0x8009E79A, u16 *, 0) >= 0) {
        goto block_65;
    }
    var_s3 = 1;
    var_a1_2 = (void *)0x8008AA14;
    temp_a0 = M2C_FIELD((void *)0x8009E824, s16 *, 0);
    var_v0 = 0 * 2;
loop_37:
    var_v0_2 = var_v1 - 7;
    if (temp_a0 == M2C_FIELD((0x8008AA14 + var_v0), s16 *, 0)) {
        goto block_40;
    }
    var_v1 += 1;
    var_v0 = var_v1 * 2;
    if (var_v1 < 8) {
        goto loop_37;
    }
    var_v0_2 = var_v1 - 7;
block_40:
    if (var_v0_2 >= 2U) {
        goto block_54;
    }
    if (M2C_FIELD((void *)0x8009E824, s16 *, 0) == 9) {
        goto block_44;
    }
    if ((M2C_FIELD((void *)0x8009E96C, s32 *, 0) | (1 << (s16) M2C_FIELD((void *)0x8009E8CE, u8 *, 0))) != 0x1F) {
        goto block_44;
    }
    M2C_FIELD((void *)0x8009E824, s16 *, 0) = 9;
    goto block_57;
block_44:
    M2C_FIELD((void *)0x8009E738, s32 *, 0) = 1;
    M2C_FIELD((void *)0x8009E824, s16 *, 0) = 0xF;
    M2C_FIELD((void *)0x800DA578, s8 *, 0x13) = 0xF;
    auto_leaf_8001b6f4(temp_a0, 0x8008AA14);
    auto_func_80053450(M2C_FIELD((void *)0x8009E824, s16 *, 0), 0x800DA578);
    M2C_FIELD((void *)0x8009E738, s32 *, 0) = 0;
    if (M2C_FIELD((s32 *)0x8009E8C0, s32 *, 0) != 0) {
        goto block_53;
    }
loop_45:
    muf_loader();
    if (split_80047238(0x80012784) == 0) {
        goto loop_47;
    }
    auto_func_8005b754(1, 0x80012798);
    goto loop_45;
loop_47:
    if ((func_80046bcc((s32 *)0x800127A4) << 0x10) == 0) {
        goto block_49;
    }
    auto_func_8005b754(1, 0x800127B8);
    goto loop_47;
block_49:
    M2C_FIELD((void *)0x8009E738, s32 *, 0) = 0;
    xbuild_8006a0b8(0x800EB4B0, M2C_FIELD((((s16) M2C_FIELD((void *)0x8009E8CE, u8 *, 0) * 4) + 0x80090000), s32 *, -0x55DC));
    auto_func_8005a8a4(-2, 0x800EB4B0);
    if (M2C_FIELD((void *)0x8009E96C, s32 *, 0) != 0x1F) {
        goto block_51;
    }
    xbuild_8006a0b8(0x800EB4B0, M2C_FIELD(saved_reg_gp, s32 *, 0xAC));
    auto_func_8005a8a4(-3, 0x800EB4B0);
block_51:
    if (M2C_FIELD((s16 *)0x8009E764, s16 *, 0) != 2) {
        goto block_53;
    }
    xbuild_8006a0b8(0x800EB4B0, M2C_FIELD(saved_reg_gp, s32 *, 0xA8));
    auto_func_8005a8a4(-5, 0x800EB4B0);
block_53:
    auto_func_8005be58(M2C_FIELD((s32 *)0x80156DC4, s32 *, 0));
    M2C_FIELD(saved_reg_gp, s16 *, 0x1760) = 0;
    return 0;
block_54:
    var_a1_2 = (void *)0x8009E824;
    temp_a0_2 = var_v1 + 1;
    var_v0_3 = temp_a0_2;
    if (temp_a0_2 >= 0) {
        goto block_56;
    }
    var_v0_3 = var_v1 + 8;
block_56:
    M2C_FIELD((void *)0x8009E824, s16 *, 0) = (s16) M2C_FIELD((((temp_a0_2 - ((var_v0_3 >> 3) * 8)) * 2) + 0x80090000), u16 *, -0x55EC);
block_57:
    auto_func_8006ae08(0x800DA578, var_a1_2);
    auto_func_8006a1e0(0x800DA578, 0x800EB468);
    M2C_FIELD((void *)0x8009E738, s32 *, 0) = 1;
    auto_leaf_8001b6f4();
    auto_func_80053450(M2C_FIELD((void *)0x8009E824, s16 *, 0), 0x800DA578);
    M2C_FIELD((void *)0x8009E738, s32 *, 0) = 0;
loop_58:
    muf_loader();
    if (split_80047238(0x80012784) == 0) {
        goto loop_60;
    }
    auto_func_8005b754(1, 0x80012798);
    goto loop_58;
loop_60:
    if ((func_80046bcc((s32 *)0x800127A4) << 0x10) == 0) {
        goto block_62;
    }
    auto_func_8005b754(1, 0x800127B8);
    goto loop_60;
block_62:
    var_a0 = -4;
    if (M2C_FIELD((void *)0x8009E8C0, s32 *, 0) != 0) {
        goto block_64;
    }
    var_a0 = M2C_FIELD((void *)0x8009E824, s16 *, 0);
block_64:
    auto_func_8005a8a4(var_a0, 0x800EB468);
    M2C_FIELD(saved_reg_gp, s16 *, 0x1760) = 1;
    goto block_66;
block_65:
    M2C_FIELD((void *)0x8009E824, s16 *, 0) = (s16) M2C_FIELD((void *)0x8009E79A, u16 *, 0);
block_66:
    if ((s16) M2C_FIELD((void *)0x8009E79A, u16 *, 0) < 0) {
        goto block_68;
    }
    M2C_FIELD((void *)0x8009E79A, u16 *, 0) = -1U;
    goto loop_4;
block_68:
    if (M2C_FIELD((void *)0x8009E824, s16 *, 0) < 9) {
        goto loop_4;
    }
    M2C_FIELD((void *)0x8009E824, s16 *, 0) = 0;
    goto loop_4;
}

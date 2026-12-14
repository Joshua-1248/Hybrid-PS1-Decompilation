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
extern s32 auto_func_8004cf20();
extern M2C_UNK auto_large_800285b4();
extern M2C_UNK iq_reset_slots();
extern M2C_UNK libapi_printf();
extern M2C_UNK split_8003a6c8();
extern M2C_UNK split_8003a6f4();
extern M2C_UNK split_8003b60c();
extern s32 stream_read_le32_0();
extern s16 stream_read_s16le();
extern s16 stream_read_u16le();

s32 evt_module_pre_nop_pre_p37_000(s32 arg0) {
    M2C_UNK sp10;
    s32 sp410;
    s16 sp418;
    s16 sp420;
    M2C_UNK var_a0_2;
    s16 *var_a0;
    s16 *var_s0;
    s16 temp_a0_10;
    s16 temp_a0_3;
    s16 temp_a3;
    s16 temp_fp;
    s16 temp_s0;
    s16 temp_s2;
    s16 temp_s5;
    s16 temp_s5_2;
    s16 temp_s6;
    s16 temp_s7;
    s16 temp_t1;
    s16 temp_v0;
    s16 temp_v0_14;
    s16 temp_v0_15;
    s16 temp_v0_16;
    s16 temp_v0_17;
    s16 temp_v0_18;
    s16 temp_v0_21;
    s16 temp_v0_22;
    s16 temp_v0_23;
    s16 temp_v0_24;
    s16 temp_v0_25;
    s16 temp_v0_28;
    s16 temp_v0_2;
    s16 temp_v0_3;
    s16 temp_v0_6;
    s16 temp_v0_7;
    s16 temp_v1_11;
    s16 temp_v1_12;
    s16 temp_v1_13;
    s16 temp_v1_14;
    s16 temp_v1_15;
    s16 temp_v1_7;
    s16 temp_v1_8;
    s16 temp_v1_9;
    s16 var_a1_3;
    s16 var_a1_4;
    s16 var_s1;
    s16 var_s1_2;
    s16 var_s1_3;
    s16 var_s1_4;
    s16 var_s1_5;
    s16 var_s1_6;
    s16 var_s2;
    s16 var_s3;
    s16 var_s3_10;
    s16 var_s3_11;
    s16 var_s3_2;
    s16 var_s3_3;
    s16 var_s3_4;
    s16 var_s3_5;
    s16 var_s3_6;
    s16 var_s3_7;
    s16 var_s3_8;
    s16 var_s3_9;
    s16 var_v0_10;
    s16 var_v1_3;
    s16 var_v1_4;
    s32 *temp_a0_2;
    s32 temp_a0;
    s32 temp_a0_4;
    s32 temp_a0_5;
    s32 temp_a0_6;
    s32 temp_a0_8;
    s32 temp_a0_9;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a1_3;
    s32 temp_t2;
    s32 temp_v0_10;
    s32 temp_v0_12;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_8;
    s32 temp_v1;
    s32 temp_v1_10;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 var_a1_2;
    s32 var_a2;
    s32 var_a2_2;
    s32 var_v0;
    s32 var_v0_11;
    s32 var_v0_12;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_5;
    s32 var_v0_6;
    s32 var_v0_7;
    s32 var_v0_8;
    s32 var_v0_9;
    s32 var_v1_2;
    s8 temp_v0_19;
    s8 temp_v0_20;
    u32 temp_s2_2;
    u32 var_v1;
    u8 *temp_v0_26;
    u8 *var_v1_5;
    u8 temp_v1_6;
    void *temp_a0_7;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_s0_4;
    void *temp_s0_5;
    void *temp_s0_6;
    void *temp_s0_7;
    void *temp_s0_8;
    void *temp_s0_9;
    void *temp_t0;
    void *temp_v0_11;
    void *temp_v0_13;
    void *temp_v0_27;
    void *temp_v0_9;
    void *temp_v1_2;
    void *temp_v1_5;
    void *var_a1;
    void *var_v0_4;

    var_s3 = 0;
    var_v0 = 0 << 0x10;
loop_1:
    M2C_FIELD((0x80151548 + (var_v0 >> 0xF)), s16 *, 0) = 0;
    temp_v0 = var_s3 + 1;
    var_s3 = temp_v0;
    var_v0 = var_s3 << 0x10;
    if (temp_v0 < 8) {
        goto loop_1;
    }
    var_s3_2 = 0;
    var_v0_2 = 0 << 0x10;
loop_3:
    M2C_FIELD((0x800F8FC8 + (var_v0_2 >> 0xF)), s16 *, 0) = 0x3B;
    temp_v0_2 = var_s3_2 + 1;
    var_s3_2 = temp_v0_2;
    var_v0_2 = var_s3_2 << 0x10;
    if (temp_v0_2 < 6) {
        goto loop_3;
    }
    var_s3_3 = 0;
    var_v0_3 = 0 << 0x10;
loop_5:
    M2C_FIELD((0x800DB648 + (var_v0_3 >> 0x10)), s8 *, 0) = 0;
    temp_v0_3 = var_s3_3 + 1;
    var_s3_3 = temp_v0_3;
    var_v0_3 = var_s3_3 << 0x10;
    if (temp_v0_3 < 0x80) {
        goto loop_5;
    }
    temp_v1 = M2C_FIELD((s16 *)0x8009E824, s16 *, 0) * 0xC;
    temp_a0 = M2C_FIELD((s16 *)0x8009E764, s16 *, 0) * 4;
    M2C_FIELD((s16 *)0x80089474, s16 *, 0) = (s16) M2C_FIELD((temp_a0 + (temp_v1 + 0x8008A4E4)), s32 *, 0);
    M2C_FIELD((s16 *)0x80089450, s16 *, 0) = (s16) M2C_FIELD((temp_a0 + (temp_v1 + 0x8008A568)), s32 *, 0);
    M2C_FIELD((s16 *)0x8008939C, s16 *, 0) = (s16) M2C_FIELD((temp_a0 + (temp_v1 + 0x8008A5EC)), s32 *, 0);
    temp_a0_2 = temp_a0 + (temp_v1 + 0x8008A460);
    M2C_FIELD((s16 *)0x8009E7AA, s16 *, 0) = 0;
    M2C_FIELD((s16 *)0x8009E74C, s16 *, 0) = 0;
    M2C_FIELD((s16 *)0x8008966C, s16 *, 0) = (s16) M2C_FIELD(temp_a0_2, s32 *, 0);
    split_8003a6c8(temp_a0_2);
    var_v1 = 0;
    var_a1 = (void *)0x800EE2D0;
    var_a0 = (s16 *)0x800A09C0;
    M2C_FIELD(saved_reg_gp, s32 *, 0x1590) = 0;
    M2C_FIELD(saved_reg_gp, s32 *, 0x1574) = 0xEA;
loop_7:
    M2C_FIELD(var_a0, s16 *, 0) = 0xE9 - var_v1;
    M2C_FIELD(var_a1, s32 *, 4) = 0;
    var_a1 += 0x7C;
    var_v1 += 1;
    var_a0 += 2;
    if (var_v1 < 0xEAU) {
        goto loop_7;
    }
    var_v1_2 = 0x8C;
    var_v0_4 = (void *)0x800EBD20;
loop_9:
    var_v1_2 -= 4;
    M2C_FIELD(var_v0_4, s8 *, 4) = 0;
    M2C_FIELD(var_v0_4, s8 *, 0x28) = 0;
    M2C_FIELD(var_v0_4, s8 *, 0x4C) = 0;
    M2C_FIELD(var_v0_4, s8 *, 0x70) = 0;
    var_v0_4 += 0x90;
    if (var_v1_2 != 0) {
        goto loop_9;
    }
    var_s3_4 = 0;
    split_8003b60c(var_a0, var_a1, 0xE9);
    iq_reset_slots();
    M2C_FIELD(saved_reg_gp, s32 *, 0x1568) = 0;
    M2C_FIELD(saved_reg_gp, s32 *, 0x156C) = 0;
    M2C_FIELD(saved_reg_gp, s32 *, 0x1570) = 0;
    M2C_FIELD(saved_reg_gp, s16 *, 0x1768) = 0;
loop_11:
    temp_v0_4 = var_s3_4 << 0x10;
    temp_a0_3 = var_s3_4 + 1;
    var_s3_4 = temp_a0_3;
    temp_v1_2 = ((temp_v0_4 >> 0x10) * 0x68) + 0x801575A0;
    M2C_FIELD(temp_v1_2, s16 *, 0x4E) = -1;
    M2C_FIELD(temp_v1_2, s32 *, 0x50) = 0;
    M2C_FIELD(temp_v1_2, s32 *, 0x54) = 0;
    M2C_FIELD(temp_v1_2, s32 *, 0x58) = 0;
    M2C_FIELD(temp_v1_2, s32 *, 0x5C) = 0;
    M2C_FIELD(temp_v1_2, s32 *, 0x60) = 0;
    if (temp_a0_3 < 0x400) {
        goto loop_11;
    }
    M2C_FIELD((s16 *)0x8009E790, s16 *, 0) = 0;
    M2C_FIELD(saved_reg_gp, s32 *, 0x1578) = 0;
    M2C_FIELD((s16 *)0x8009E86C, s16 *, 0) = 0;
    M2C_FIELD((s16 *)0x8009E7E4, s16 *, 0) = 0;
    temp_v0_5 = auto_func_8004cf20(arg0, -1, 0x801575A0);
    sp410 = temp_v0_5;
    if (temp_v0_5 == 0) {
        goto block_16;
    }
    if (stream_read_s16le(&sp410) == 0x5001) {
        goto block_17;
    }
    return -1;
block_15:
    libapi_printf(0x80011F40, var_s3_5);
block_16:
    return -1;
block_17:
    temp_v0_6 = stream_read_s16le(&sp410);
    sp420 = temp_v0_6;
    M2C_FIELD((s32 *)0x8009E984, s32 *, 0) = 0;
    M2C_FIELD((s32 *)0x8009E768, s32 *, 0) = 0;
    M2C_FIELD((s32 *)0x8009E8A0, s32 *, 0) = 0;
    M2C_FIELD((s32 *)0x8009E8E8, s32 *, 0) = 0;
    M2C_FIELD((s32 *)0x8009E818, s32 *, 0) = 0;
    M2C_FIELD((s32 *)0x8009E884, s32 *, 0) = 0;
    M2C_FIELD((s32 *)0x8009E898, s32 *, 0) = 0;
    var_s3_6 = 0;
    if ((temp_v0_6 << 0x10) <= 0) {
        goto block_52;
    }
loop_19:
    temp_fp = stream_read_s16le(&sp410);
    temp_s0 = stream_read_s16le(&sp410) + 1;
    temp_s6 = stream_read_s16le(&sp410);
    temp_s7 = stream_read_s16le(&sp410);
    temp_s5 = stream_read_s16le(&sp410);
    temp_s2 = stream_read_s16le(&sp410);
    temp_v0_7 = stream_read_s16le(&sp410);
    temp_v1_3 = temp_v0_7 & M2C_FIELD((u16 *)0x8009E7D0, u16 *, 0);
    if (!(temp_v1_3 & 7)) {
        goto block_50;
    }
    var_v1_3 = var_s3_6 + 1;
    if (!(temp_v1_3 & 0x78)) {
        goto block_51;
    }
    if (temp_s0 != 0x50) {
        goto block_25;
    }
    var_a1_2 = M2C_FIELD(saved_reg_gp, s32 *, 0x1590);
    if (var_a1_2 >= 8) {
        goto block_24;
    }
    temp_v0_8 = var_a1_2 * 0xC;
    temp_v0_9 = temp_v0_8 + 0x800A4884;
    M2C_FIELD((0x800A4884 + temp_v0_8), s16 *, 0) = temp_s6;
    M2C_FIELD(temp_v0_9, s16 *, 2) = temp_s5;
    M2C_FIELD(temp_v0_9, s16 *, 4) = temp_s2;
    M2C_FIELD(temp_v0_9, s16 *, 6) = 0;
    M2C_FIELD(temp_v0_9, s16 *, 8) = 1;
    goto block_28;
block_24:
    var_a0_2 = 0x80011ED4;
    goto block_49;
block_25:
    if (temp_s0 != 0x51) {
        goto block_30;
    }
    var_a1_2 = M2C_FIELD(saved_reg_gp, s32 *, 0x1590);
    if (var_a1_2 >= 8) {
        goto block_29;
    }
    temp_v0_10 = var_a1_2 * 0xC;
    temp_v0_11 = temp_v0_10 + 0x800A4884;
    M2C_FIELD((0x800A4884 + temp_v0_10), s16 *, 0) = temp_s6;
    M2C_FIELD(temp_v0_11, s16 *, 2) = temp_s5;
    M2C_FIELD(temp_v0_11, s16 *, 4) = temp_s2;
    M2C_FIELD(temp_v0_11, s16 *, 6) = 0;
    M2C_FIELD(temp_v0_11, s16 *, 8) = 0;
block_28:
    M2C_FIELD(saved_reg_gp, s32 *, 0x1590) = (s32) (var_a1_2 + 1);
    var_v1_3 = var_s3_6 + 1;
    goto block_51;
block_29:
    var_a0_2 = 0x80011ED4;
    goto block_49;
block_30:
    temp_a0_4 = (s32) (temp_v0_7 << 0x10) >> 0x17;
    var_a2 = temp_a0_4;
    if (!(M2C_FIELD(((temp_s0 * 0x24) + 0x80080000), s32 *, 0x78F4) & 0x200)) {
        goto block_34;
    }
    if (temp_s0 == 0x66) {
        goto block_34;
    }
    var_v0_5 = temp_s0 << 0x10;
    if ((temp_a0_4 >> 7) & 0x100) {
        goto block_35;
    }
    M2C_FIELD((void *)0x8009E984, s32 *, 0) = (s32) (M2C_FIELD((void *)0x8009E984, s32 *, 0) + 1);
block_34:
    var_v0_5 = temp_s0 << 0x10;
block_35:
    temp_a1 = var_v0_5 >> 0x10;
    temp_v0_12 = temp_a1 * 0x24;
    if (!(M2C_FIELD((0x800878F4 + temp_v0_12), s32 *, 0) & 0x20)) {
        goto block_37;
    }
    M2C_FIELD((void *)0x8009E8A0, s32 *, 0) = (s32) (M2C_FIELD((void *)0x8009E8A0, s32 *, 0) + 1);
block_37:
    if (M2C_FIELD((0x800878F4 + temp_v0_12), s32 *, 0) & 0x1424000A) {
        goto block_39;
    }
    var_a2 |= 0x200;
block_39:
    if (temp_a1 == 6) {
        goto block_43;
    }
    if ((u32) ((temp_s0 - 0x54) & 0xFFFF) < 2U) {
        goto block_43;
    }
    if (temp_a1 == 0x56) {
        goto block_43;
    }
    if (temp_a1 != 0xB1) {
        goto block_44;
    }
block_43:
    var_a2 |= 0x200;
block_44:
    temp_a0_5 = M2C_FIELD(saved_reg_gp, s32 *, 0x1578);
    var_a1_3 = (s16) temp_a0_5;
    if (var_a1_3 != 0x514) {
        goto block_46;
    }
    libapi_printf(0x80011E70, var_a1_3, (s16) var_a2, temp_a0_5);
    var_a1_3 = -1;
    goto block_47;
block_46:
    M2C_FIELD(saved_reg_gp, s32 *, 0x1578) = (s32) (temp_a0_5 + 1);
    temp_a0_6 = var_a1_3 * 0xC;
    temp_a0_7 = temp_a0_6 + 0x800A0B94;
    M2C_FIELD(temp_a0_7, s8 *, 1) = (s8) ((u32) temp_s2 >> 5);
    temp_v0_13 = (temp_fp * 0x68) + 0x801575A0;
    M2C_FIELD((0x800A0B94 + temp_a0_6), s8 *, 0) = (s8) temp_s0;
    M2C_FIELD(temp_a0_7, s16 *, 2) = temp_s6;
    M2C_FIELD(temp_a0_7, s16 *, 6) = temp_s7;
    M2C_FIELD(temp_a0_7, s16 *, 4) = temp_s5;
    M2C_FIELD(temp_a0_7, s16 *, 8) = (s16) var_a2;
    M2C_FIELD(temp_a0_7, u16 *, 0xA) = (u16) M2C_FIELD(temp_v0_13, u16 *, 0x4E);
    M2C_FIELD(temp_v0_13, u16 *, 0x4E) = (u16) temp_a0_5;
block_47:
    var_v1_3 = var_s3_6 + 1;
    if (!(var_a1_3 & 0x8000)) {
        goto block_51;
    }
    var_a0_2 = 0x80011EF4;
    var_a1_2 = 0;
block_49:
    auto_large_800285b4(var_a0_2, (s16) var_a1_2);
block_50:
    var_v1_3 = var_s3_6 + 1;
block_51:
    var_s3_6 = var_v1_3;
    if (var_v1_3 < (s16) (u16) sp420) {
        goto loop_19;
    }
block_52:
    temp_v0_14 = stream_read_s16le(&sp410);
    sp418 = temp_v0_14;
    var_s3_7 = 0;
    if ((temp_v0_14 << 0x10) <= 0) {
        goto block_73;
    }
loop_54:
    temp_s0_2 = (var_s3_7 * 0x68) + 0x801575A0;
    M2C_FIELD(temp_s0_2, s16 *, 0x4C) = stream_read_s16le(&sp410);
    temp_v0_15 = stream_read_s16le(&sp410) | 0x400;
    temp_v1_4 = temp_v0_15 & 0xFF;
    M2C_FIELD(temp_s0_2, s16 *, 0x46) = temp_v0_15;
    var_v0_6 = var_s3_7 << 0x10;
    if ((u32) (temp_v1_4 - 0x45) < 2U) {
        goto block_57;
    }
    var_v0_6 = var_s3_7 << 0x10;
    if ((u32) (temp_v1_4 - 0x47) < 2U) {
        goto block_57;
    }
    var_v0_6 = var_s3_7 << 0x10;
    if ((u32) (temp_v1_4 - 0x49) >= 2U) {
        goto block_58;
    }
block_57:
    temp_v1_5 = ((var_v0_6 >> 0x10) * 0x68) + 0x801575A0;
    M2C_FIELD(temp_v1_5, u16 *, 0x46) = (u16) (M2C_FIELD(temp_v1_5, u16 *, 0x46) | 0x4000);
block_58:
    temp_v1_6 = M2C_FIELD(((var_s3_7 * 0x68) + 0x801575A0), u8 *, 0x46);
    if (temp_v1_6 == 0x38) {
        goto block_60;
    }
    if (temp_v1_6 != 0x3B) {
        goto block_61;
    }
block_60:
    M2C_FIELD((void *)0x8009E818, s32 *, 0) = (s32) (M2C_FIELD((void *)0x8009E818, s32 *, 0) + 1);
block_61:
    temp_s0_3 = (var_s3_7 * 0x68) + 0x801575A0;
    M2C_FIELD(temp_s0_3, s16 *, 0x48) = stream_read_s16le(&sp410);
    M2C_FIELD(temp_s0_3, s16 *, 0x4A) = stream_read_s16le(&sp410);
    temp_v0_16 = stream_read_s16le(&sp410);
    var_s1 = 0;
    if (temp_v0_16 <= 0) {
        goto block_64;
    }
loop_63:
    temp_s0_4 = &sp10 + ((s32) (var_s1 << 0x10) >> 0xE);
    M2C_FIELD(temp_s0_4, s16 *, 0) = stream_read_s16le(&sp410);
    temp_v1_7 = var_s1 + 1;
    var_s1 = temp_v1_7;
    M2C_FIELD(temp_s0_4, s16 *, 2) = stream_read_s16le(&sp410);
    if (temp_v1_7 < temp_v0_16) {
        goto loop_63;
    }
block_64:
    var_s2 = -1;
loop_65:
    var_a1_4 = -1;
    var_s1_2 = 0;
    if ((temp_v0_16 << 0x10) <= 0) {
        goto block_70;
    }
    var_v0_7 = 0 << 0x10;
loop_67:
    temp_v1_8 = M2C_FIELD((&sp10 + (var_v0_7 >> 0xE)), s16 *, 0);
    if (var_a1_4 >= temp_v1_8) {
        goto block_69;
    }
    var_a1_4 = temp_v1_8;
    var_s2 = var_s1_2;
block_69:
    temp_v0_17 = var_s1_2 + 1;
    var_s1_2 = temp_v0_17;
    var_v0_7 = var_s1_2 << 0x10;
    if (temp_v0_17 < temp_v0_16) {
        goto loop_67;
    }
block_70:
    if (var_a1_4 == -1) {
        goto block_72;
    }
    temp_s0_5 = &sp10 + ((s32) (var_s2 << 0x10) >> 0xE);
    split_8003a6f4(var_s3_7, M2C_FIELD(temp_s0_5, s16 *, 2), var_a1_4);
    M2C_FIELD(temp_s0_5, s16 *, 0) = -1;
    goto loop_65;
block_72:
    temp_v1_9 = var_s3_7 + 1;
    var_s3_7 = temp_v1_9;
    if (temp_v1_9 < (s16) (u16) sp418) {
        goto loop_54;
    }
block_73:
    temp_v0_18 = stream_read_s16le(&sp410);
    if (temp_v0_18 < 0x169) {
        goto block_75;
    }
    libapi_printf(0x80011F14, temp_v0_18);
    auto_large_800285b4(0x80011F30, temp_v0_18);
block_75:
    var_s3_8 = 0;
    if (temp_v0_18 <= 0) {
        goto block_86;
    }
loop_77:
    temp_s5_2 = stream_read_s16le(&sp410);
    temp_v1_10 = temp_s5_2 * 0x2C;
    temp_s0_6 = temp_v1_10 + 0x80171938;
    M2C_FIELD((0x80171938 + temp_v1_10), u8 *, 0) = stream_read_s16le(&sp410);
    M2C_FIELD(temp_s0_6, s8 *, 1) = (s8) (stream_read_s16le(&sp410, temp_s5_2) >> 5);
    M2C_FIELD(temp_s0_6, s8 *, 2) = (s8) (stream_read_s16le(&sp410) >> 5);
    M2C_FIELD(temp_s0_6, s8 *, 0xC) = stream_read_s16le(&sp410);
    M2C_FIELD(temp_s0_6, s8 *, 0xD) = stream_read_s16le(&sp410);
    M2C_FIELD(temp_s0_6, s16 *, 6) = stream_read_s16le(&sp410);
    M2C_FIELD(temp_s0_6, s16 *, 8) = stream_read_s16le(&sp410);
    M2C_FIELD(temp_s0_6, s16 *, 0xA) = stream_read_s16le(&sp410);
    if (M2C_FIELD(temp_s0_6, s16 *, 6) != -1) {
        goto block_79;
    }
    M2C_FIELD(temp_s0_6, s16 *, 6) = 0;
    M2C_FIELD((0x80171938 + temp_v1_10), u8 *, 0) = (u8) (M2C_FIELD((0x80171938 + temp_v1_10), u8 *, 0) | 0x20);
block_79:
    temp_v0_19 = stream_read_s16le(&sp410);
    M2C_FIELD(temp_s0_6, s8 *, 0xE) = temp_v0_19;
    if (temp_v0_19 < 0) {
        goto block_81;
    }
    M2C_FIELD(temp_s0_6, s8 *, 0xE) = (s8) M2C_FIELD((0x8008A404 + (temp_v0_19 * 2)), u16 *, 0);
block_81:
    temp_v0_20 = stream_read_s16le(&sp410);
    M2C_FIELD(temp_s0_6, s8 *, 0xF) = temp_v0_20;
    if (temp_v0_20 < 0) {
        goto block_83;
    }
    M2C_FIELD(temp_s0_6, s8 *, 0xF) = (s8) M2C_FIELD((0x8008A404 + (temp_v0_20 * 2)), u16 *, 0);
block_83:
    var_s1_3 = 0;
loop_84:
    temp_s0_7 = ((s32) (var_s1_3 << 0x10) >> 0xF) + temp_s0_6;
    M2C_FIELD(temp_s0_7, s16 *, 0x10) = stream_read_s16le(&sp410);
    temp_v1_11 = var_s1_3 + 1;
    var_s1_3 = temp_v1_11;
    M2C_FIELD(temp_s0_7, s16 *, 0x18) = stream_read_s16le(&sp410);
    if (temp_v1_11 < 4) {
        goto loop_84;
    }
    temp_s0_8 = (temp_s5_2 * 0x2C) + 0x80171938;
    M2C_FIELD(temp_s0_8, s32 *, 0x20) = (s32) M2C_FIELD((((s32) (stream_read_s16le(&sp410) << 0x10) >> 0xE) + 0x80090000), s32 *, -0x578C);
    M2C_FIELD(temp_s0_8, s16 *, 0x24) = stream_read_s16le(&sp410);
    M2C_FIELD(temp_s0_8, s16 *, 0x26) = stream_read_s16le(&sp410);
    temp_v1_12 = var_s3_8 + 1;
    var_s3_8 = temp_v1_12;
    M2C_FIELD(temp_s0_8, s32 *, 0x28) = stream_read_le32_0(&sp410);
    if (temp_v1_12 < temp_v0_18) {
        goto loop_77;
    }
block_86:
    temp_v0_21 = stream_read_s16le(&sp410);
    M2C_FIELD((s16 *)0x8009E95C, s16 *, 0) = temp_v0_21;
    var_s0 = (s16 *)0x80151560;
    var_s3_5 = 0;
    if (!(temp_v0_21 & 0xFFFF)) {
        goto block_92;
    }
loop_88:
    temp_v0_22 = stream_read_u16le(&sp410);
    temp_s2_2 = (u32) (temp_v0_22 & 0x3C00) >> 0xA;
    if (temp_s2_2 == 0) {
        goto block_15;
    }
    M2C_FIELD((((s32) (var_s3_5 << 0x10) >> 0xF) + 0x800E0000), s16 *, -0x4938) = (s16) ((s32) (var_s0 - 0x80151560) >> 1);
    M2C_FIELD(var_s0, s16 *, 0) = temp_v0_22 & 0xC3FF;
    temp_s0_9 = var_s0 + 2;
    M2C_FIELD(var_s0, s16 *, 2) = stream_read_s16le(&sp410);
    M2C_FIELD(temp_s0_9, s16 *, 2) = stream_read_s16le(&sp410);
    var_s0 = temp_s0_9 + 2 + 2;
    var_s1_4 = 0;
    if (temp_s2_2 == 0) {
        goto block_91;
    }
loop_90:
    M2C_FIELD(var_s0, s16 *, 0) = stream_read_u16le(&sp410);
    temp_v0_23 = var_s1_4 + 1;
    var_s1_4 = temp_v0_23;
    var_s0 += 2;
    if (temp_v0_23 < (s32) temp_s2_2) {
        goto loop_90;
    }
block_91:
    temp_v0_24 = var_s3_5 + 1;
    var_s3_5 = temp_v0_24;
    if (temp_v0_24 < (s32) (u16) M2C_FIELD((void *)0x8009E95C, s16 *, 0)) {
        goto loop_88;
    }
block_92:
    var_s3_9 = 0;
loop_93:
    temp_a0_8 = (M2C_FIELD((s32 *)0x8009D5A8, s32 *, 0) * 0xDB) % 32749;
    M2C_FIELD((void *)0x8009D5A8, s32 *, 0) = temp_a0_8;
    temp_a1_2 = (M2C_FIELD((s32 *)0x8009D5AC, s32 *, 0) * 0xA0) % 32143;
    var_v1_4 = temp_a0_8 - temp_a1_2;
    M2C_FIELD((void *)0x8009D5AC, s32 *, 0) = temp_a1_2;
    if (var_v1_4 > 0) {
        goto block_95;
    }
    var_v1_4 += 0x7FEC;
block_95:
    var_s1_5 = 0;
    M2C_FIELD((0x8009E920 + var_s3_9), s8 *, 0) = (s8) (var_v1_4 % 6);
    if (var_s3_9 <= 0) {
        goto block_99;
    }
    var_v1_5 = var_s3_9 + 0x8009E920;
loop_97:
    temp_v0_25 = var_s1_5 + 1;
    if (M2C_FIELD(var_v1_5, u8 *, 0) == M2C_FIELD((0x8009E920 + var_s1_5), u8 *, 0)) {
        goto block_99;
    }
    var_s1_5 = temp_v0_25;
    var_v1_5 = var_s3_9 + 0x8009E920;
    if (temp_v0_25 < var_s3_9) {
        goto loop_97;
    }
block_99:
    var_v0_8 = var_s3_9 << 0x10;
    if (var_s3_9 != var_s1_5) {
        goto block_101;
    }
    var_s3_9 += 1;
    var_v0_8 = var_s3_9 << 0x10;
block_101:
    if ((var_v0_8 >> 0x10) < 6) {
        goto loop_93;
    }
    var_s3_10 = 0;
loop_103:
    temp_v0_26 = var_s3_10 + 0x8009E920;
    temp_v1_13 = var_s3_10 + 1;
    var_s3_10 = temp_v1_13;
    M2C_FIELD(temp_v0_26, u8 *, 0) += 5;
    if (temp_v1_13 < 6) {
        goto loop_103;
    }
    if (M2C_FIELD((s32 *)0x800ED0E4, s32 *, 0) == 0) {
        goto block_126;
    }
    var_s3_11 = 0;
    if (M2C_FIELD((s32 *)0x8009E978, s32 *, 0) <= 0) {
        goto block_125;
    }
loop_107:
    var_s1_6 = 0;
    temp_t0 = (var_s3_11 * 0x68) + 0x801575A0;
    M2C_FIELD(temp_t0, s32 *, 0x40) = (s32) (M2C_FIELD(temp_t0, s32 *, 0x40) | 0x200000);
    var_v0_9 = 0 << 0x10;
loop_108:
    temp_a0_9 = var_v0_9 >> 0x10;
    var_v0_10 = var_s1_6 + 1;
    if (!(M2C_FIELD(temp_t0, s32 *, 0x40) & (0x10 << temp_a0_9))) {
        goto block_123;
    }
    temp_v1_14 = M2C_FIELD(((temp_a0_9 * 2) + temp_t0), s16 *, 0x30);
    var_a2_2 = 0;
    if (temp_v1_14 == -1) {
        goto block_120;
    }
    temp_t1 = M2C_FIELD(temp_t0, s16 *, 0x22);
    temp_a3 = M2C_FIELD(temp_t0, s16 *, 0x20);
    temp_t2 = temp_t1 - temp_a3;
    if (temp_t2 >= -0x20) {
        goto block_120;
    }
    temp_v0_27 = (temp_v1_14 * 0x68) + 0x801575A0;
    temp_a0_10 = M2C_FIELD(temp_v0_27, s16 *, 0x22);
    temp_v1_15 = M2C_FIELD(temp_v0_27, s16 *, 0x20);
    temp_a1_3 = temp_a0_10 - temp_v1_15;
    var_v0_11 = temp_a3 - temp_v1_15;
    if (temp_a1_3 >= -0x20) {
        goto block_120;
    }
    if (var_v0_11 >= 0) {
        goto block_114;
    }
    var_v0_11 = 0 - var_v0_11;
block_114:
    var_v0_12 = temp_t1 - temp_a0_10;
    if (var_v0_11 >= 0x42) {
        goto block_120;
    }
    if (var_v0_12 >= 0) {
        goto block_117;
    }
    var_v0_12 = 0 - var_v0_12;
block_117:
    if (var_v0_12 < 0x22) {
        goto block_121;
    }
    if (temp_t2 >= -0xC0) {
        goto block_120;
    }
    if (temp_a1_3 < -0xC0) {
        goto block_121;
    }
block_120:
    var_a2_2 = 1;
block_121:
    var_v0_10 = var_s1_6 + 1;
    if (var_a2_2 == 0) {
        goto block_123;
    }
    M2C_FIELD(temp_t0, s32 *, 0x40) = (s32) (M2C_FIELD(temp_t0, s32 *, 0x40) | (1 << (var_s1_6 + 0x17)));
    var_v0_10 = var_s1_6 + 1;
block_123:
    var_s1_6 = var_v0_10;
    var_v0_9 = var_s1_6 << 0x10;
    if (var_v0_10 < 4) {
        goto loop_108;
    }
    temp_v0_28 = var_s3_11 + 1;
    var_s3_11 = temp_v0_28;
    if (temp_v0_28 < M2C_FIELD((void *)0x8009E978, s32 *, 0)) {
        goto loop_107;
    }
block_125:
block_126:
    return 0;
}

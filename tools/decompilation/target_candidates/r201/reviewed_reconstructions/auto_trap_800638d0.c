/* R201 reviewed C89 reconstruction candidate; not behaviorally validated or matching. */
/* Japanese 5.877, fixed-address PS1 C89 candidate helpers. Not a portable PC API. */
typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16; typedef unsigned int u32; typedef int s32;
#define B(a) (*(volatile u8 *)(a))
#define SB(a) (*(volatile s8 *)(a))
#define H(a) (*(volatile u16 *)(a))
#define SH(a) (*(volatile s16 *)(a))
#define W(a) (*(volatile u32 *)(a))
#define I(a) (*(volatile s32 *)(a))
#define GP(o) (0x8009d054U+(o))
#define PTR(a) ((u8 *)(a))
#define MASK24 0xffffffU


s32 auto_trap_800638d0(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 sp28;
    s16 *var_a0_2;
    s16 *var_a0_3;
    s16 *var_a0_4;
    s16 *var_a0_5;
    s16 *var_a0_6;
    s16 *var_a1_2;
    s16 *var_a1_3;
    s16 *var_a1_4;
    s16 *var_a1_5;
    s16 *var_a1_6;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_lo;
    s32 temp_lo_2;
    s32 temp_s0;
    s32 temp_t1;
    s32 temp_t1_2;
    s32 temp_t2;
    s32 temp_t2_2;
    s32 temp_t9;
    s32 temp_v0_10;
    s32 temp_v0_2;
    s32 temp_v0_4;
    s32 temp_v0_6;
    s32 temp_v0_8;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a0;
    s32 var_a1;
    s32 var_a2;
    s32 var_a2_2;
    s32 var_a2_3;
    s32 var_a2_4;
    s32 var_a2_5;
    s32 var_a3;
    s32 var_lo;
    s32 var_lo_2;
    s32 var_s0;
    s32 var_s1;
    s32 var_s2;
    s32 var_s7;
    s32 var_t0;
    s32 var_t0_2;
    s32 var_t1;
    s32 var_t3;
    s32 var_t5;
    s32 var_t6;
    s32 var_t7;
    s32 var_t9;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    s32 var_v1_4;
    s32 var_v1_5;
    s32 var_v1_6;
    u16 *var_t0_3;
    u16 *var_t0_4;
    u16 *var_t0_5;
    u16 *var_t0_6;
    u16 *var_t0_7;
    u16 temp_v0;
    u16 temp_v0_3;
    u16 temp_v0_5;
    u16 temp_v0_7;
    u16 temp_v0_9;

    temp_t2 = arg2 - arg0;
    temp_t1 = arg3 - arg1;
    var_t0 = temp_t2;
    if (temp_t2 < 0) {
        var_t0 = 0 - var_t0;
    }
    var_v1 = temp_t1;
    if (temp_t1 < 0) {
        var_v1 = 0 - var_v1;
    }
    if (var_v1 < var_t0) {
        temp_lo = (s32) (temp_t1 << 0xF) / var_t0;
        var_s7 = 1;
        if (temp_t2 < 0) {
            var_t0_2 = (arg0 + 0x1FF) & ~0x1FF;
            var_a0 = temp_lo * (var_t0_2 - arg0);
            var_t9 = (arg2 - 0x1FF) & ~0x1FF;
            var_lo = temp_lo * (arg2 - var_t9);
            var_s1 = 0xFF000000;
            sp28 = 1;
        } else {
            var_t0_2 = (arg0 - 0x1FF) & ~0x1FF;
            var_a0 = temp_lo * (arg0 - var_t0_2);
            var_t9 = (arg2 + 0x1FF) & ~0x1FF;
            var_lo = temp_lo * (var_t9 - arg2);
            var_s1 = 0x01000000;
            sp28 = 0;
        }
        var_s2 = temp_lo << 9;
        var_t1 = arg1 - (var_a0 >> 0xF);
        var_s0 = arg3 + (var_lo >> 0xF);
    } else {
        temp_lo_2 = (s32) (temp_t2 << 0xF) / var_v1;
        var_s7 = 0;
        if (temp_t1 < 0) {
            var_t1 = (arg1 + 0x1FF) & ~0x1FF;
            var_a1 = temp_lo_2 * (var_t1 - arg1);
            var_s0 = (arg3 - 0x1FF) & ~0x1FF;
            var_lo_2 = temp_lo_2 * (arg3 - var_s0);
            var_s2 = 0xFF000000;
            sp28 = 1;
        } else {
            var_t1 = (arg1 - 0x1FF) & ~0x1FF;
            var_a1 = temp_lo_2 * (arg1 - var_t1);
            var_s0 = (arg3 + 0x1FF) & ~0x1FF;
            var_lo_2 = temp_lo_2 * (var_s0 - arg3);
            var_s2 = 0x01000000;
            sp28 = 0;
        }
        var_s1 = temp_lo_2 << 9;
        var_t0_2 = arg0 - (var_a1 >> 0xF);
        var_t9 = arg2 + (var_lo_2 >> 0xF);
    }
    var_a3 = 0;
    temp_t9 = var_t9 << 0xF;
    temp_s0 = var_s0 << 0xF;
    var_t7 = var_t0_2 << 0xF;
    var_t6 = var_t1 << 0xF;
    var_t5 = (s32) ((var_t7 >> 0xF) + 0x7FFF) >> 9;
    var_t3 = (s32) ((0 - (var_t6 >> 0xF)) + 0x7FFF) >> 9;
loop_14:
    temp_t2_2 = (s32) ((var_t7 >> 0xF) + 0x7FFF) >> 9;
    temp_t1_2 = (s32) ((0 - (var_t6 >> 0xF)) + 0x7FFF) >> 9;
    var_a2 = var_a3;
    if (!((temp_t2_2 | temp_t1_2) & ~0x7F)) {
        temp_v0 = H(temp_t1_2 * 2+(temp_t2_2 << 8)+0x800F8FF8);
        temp_v0_2 = temp_v0 * 2;
        if ((temp_v0 != 0) && (var_a1_2 = temp_v0_2 + 0x800DBF88, (SH(0x800DBF88 + temp_v0_2) >= 0))) {
            var_t0_3 = (var_a3 * 2) + 0x80106138;
loop_18:
            var_v1_2 = 0;
            if (var_a2 > 0) {
                var_a0_2 = (s16 *)0x80106138;
loop_20:
                if (*var_a0_2 != *var_a1_2) {
                    var_v1_2 += 1;
                    var_a0_2++;
                    if (var_v1_2 < var_a2) {
                        goto loop_20;
                    }
                }
            }
            if ((var_v1_2 != var_a2) || (var_a2 += 1, *var_t0_3 = (u16) *var_a1_2, var_t0_3 += 2, (var_a2 != 0x100))) {
                var_a1_2++;
                if (*var_a1_2 < 0) {
                    goto block_25;
                }
                goto loop_18;
            }
            var_a3 = -1;
        } else {
block_25:
            var_a3 = var_a2;
        }
    }
    var_t7 += var_s1;
    if (var_a3 < 0) {
        return -1;
    }
    var_t6 += var_s2;
    if (sp28 != 0) {
        if (var_s7 != 0) {
            temp_v1 = temp_t2_2 + 1;
            if (temp_t1_2 != var_t3) {
                var_a2_2 = var_a3;
                if (!((temp_v1 | temp_t1_2) & ~0x7F)) {
                    temp_v0_3 = H(temp_t1_2 * 2+(temp_v1 << 8)+0x800F8FF8);
                    temp_v0_4 = temp_v0_3 * 2;
                    if ((temp_v0_3 != 0) && (var_a1_3 = temp_v0_4 + 0x800DBF88, (SH(0x800DBF88 + temp_v0_4) >= 0))) {
                        var_t0_4 = (var_a3 * 2) + 0x80106138;
loop_37:
                        var_v1_3 = 0;
                        if (var_a2_2 > 0) {
                            var_a0_3 = (s16 *)0x80106138;
loop_39:
                            if (*var_a0_3 != *var_a1_3) {
                                var_v1_3 += 1;
                                var_a0_3++;
                                if (var_v1_3 < var_a2_2) {
                                    goto loop_39;
                                }
                            }
                        }
                        if ((var_v1_3 != var_a2_2) || (var_a2_2 += 1, *var_t0_4 = (u16) *var_a1_3, var_t0_4 += 2, (var_a2_2 != 0x100))) {
                            var_a1_3++;
                            if (*var_a1_3 < 0) {
                                goto block_44;
                            }
                            goto loop_37;
                        }
                        var_a3 = -1;
                    } else {
block_44:
                        var_a3 = var_a2_2;
                    }
                }
            }
            var_v0_2 = var_t7 < temp_t9;
        } else {
            var_v0_2 = var_t6 < temp_s0;
            if (temp_t2_2 != var_t5) {
                temp_a0 = temp_t1_2 + 1;
                var_a2_3 = var_a3;
                if (!((temp_t2_2 | temp_a0) & ~0x7F)) {
                    temp_v0_5 = H(temp_a0 * 2+(temp_t2_2 << 8)+0x800F8FF8);
                    temp_v0_6 = temp_v0_5 * 2;
                    if ((temp_v0_5 != 0) && (var_a1_4 = temp_v0_6 + 0x800DBF88, (SH(0x800DBF88 + temp_v0_6) >= 0))) {
                        var_t0_5 = (var_a3 * 2) + 0x80106138;
loop_52:
                        var_v1_4 = 0;
                        if (var_a2_3 > 0) {
                            var_a0_4 = (s16 *)0x80106138;
loop_54:
                            if (*var_a0_4 != *var_a1_4) {
                                var_v1_4 += 1;
                                var_a0_4++;
                                if (var_v1_4 < var_a2_3) {
                                    goto loop_54;
                                }
                            }
                        }
                        if ((var_v1_4 != var_a2_3) || (var_a2_3 += 1, *var_t0_5 = (u16) *var_a1_4, var_t0_5 += 2, (var_a2_3 != 0x100))) {
                            var_a1_4++;
                            if (*var_a1_4 < 0) {
                                goto block_59;
                            }
                            goto loop_52;
                        }
                        var_a3 = -1;
                    } else {
block_59:
                        var_a3 = var_a2_3;
                    }
                }
                var_v0_2 = var_t6 < temp_s0;
            }
        }
    } else if (var_s7 != 0) {
        temp_v1_2 = temp_t2_2 - 1;
        if (temp_t1_2 != var_t3) {
            var_a2_4 = var_a3;
            if (!((temp_v1_2 | temp_t1_2) & ~0x7F)) {
                temp_v0_7 = H(temp_t1_2 * 2+(temp_v1_2 << 8)+0x800F8FF8);
                temp_v0_8 = temp_v0_7 * 2;
                if ((temp_v0_7 != 0) && (var_a1_5 = temp_v0_8 + 0x800DBF88, (SH(0x800DBF88 + temp_v0_8) >= 0))) {
                    var_t0_6 = (var_a3 * 2) + 0x80106138;
loop_68:
                    var_v1_5 = 0;
                    if (var_a2_4 > 0) {
                        var_a0_5 = (s16 *)0x80106138;
loop_70:
                        if (*var_a0_5 != *var_a1_5) {
                            var_v1_5 += 1;
                            var_a0_5++;
                            if (var_v1_5 < var_a2_4) {
                                goto loop_70;
                            }
                        }
                    }
                    if ((var_v1_5 != var_a2_4) || (var_a2_4 += 1, *var_t0_6 = (u16) *var_a1_5, var_t0_6 += 2, (var_a2_4 != 0x100))) {
                        var_a1_5++;
                        if (*var_a1_5 < 0) {
                            goto block_75;
                        }
                        goto loop_68;
                    }
                    var_a3 = -1;
                } else {
block_75:
                    var_a3 = var_a2_4;
                }
            }
        }
        var_v0_2 = temp_t9 < var_t7;
    } else {
        var_v0_2 = temp_s0 < var_t6;
        if (temp_t2_2 != var_t5) {
            temp_a0_2 = temp_t1_2 - 1;
            var_a2_5 = var_a3;
            if (!((temp_t2_2 | temp_a0_2) & ~0x7F)) {
                temp_v0_9 = H(temp_a0_2 * 2+(temp_t2_2 << 8)+0x800F8FF8);
                temp_v0_10 = temp_v0_9 * 2;
                if ((temp_v0_9 != 0) && (var_a1_6 = temp_v0_10 + 0x800DBF88, (SH(0x800DBF88 + temp_v0_10) >= 0))) {
                    var_t0_7 = (var_a3 * 2) + 0x80106138;
loop_83:
                    var_v1_6 = 0;
                    if (var_a2_5 > 0) {
                        var_a0_6 = (s16 *)0x80106138;
loop_85:
                        if (*var_a0_6 != *var_a1_6) {
                            var_v1_6 += 1;
                            var_a0_6++;
                            if (var_v1_6 < var_a2_5) {
                                goto loop_85;
                            }
                        }
                    }
                    if ((var_v1_6 != var_a2_5) || (var_a2_5 += 1, *var_t0_7 = (u16) *var_a1_6, var_t0_7 += 2, (var_a2_5 != 0x100))) {
                        var_a1_6++;
                        if (*var_a1_6 < 0) {
                            goto block_90;
                        }
                        goto loop_83;
                    }
                    var_a3 = -1;
                } else {
block_90:
                    var_a3 = var_a2_5;
                }
            }
            var_v0_2 = temp_s0 < var_t6;
        }
    }
    var_t5 = temp_t2_2;
    if (var_v0_2 == 0) {
        var_t3 = temp_t1_2;
        if (var_a3 < 0) {
            return -1;
        }
        goto loop_14;
    }
    var_v0 = -1;
    if (var_a3 >= 0) {
        var_v0 = var_a3;
    }
    return var_v0;
}

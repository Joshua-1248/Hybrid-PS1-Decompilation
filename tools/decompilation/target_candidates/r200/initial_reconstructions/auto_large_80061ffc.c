/* R200 C89 reconstruction candidate; not a verified match. Derived from R188 M2C and retail instruction review. */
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


s32 auto_large_80061ffc(s32 arg0, s32 arg1, s32 arg2, s32 arg3, void *arg4, s32 arg5, s32 *arg6, s32 *arg7) {
    s16 var_a2;
    s16 var_a3;
    s16 var_t0;
    s16 var_t2;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_lo;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a1;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 var_v0_6;
    s32 var_v0_7;
    s32 var_v0_8;
    s32 var_v0_9;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    s32 var_v1_4;
    s32 var_v1_5;
    s32 var_v1_6;
    s32 var_v1_7;
    s32 var_v1_8;
    s32 var_v1_9;

    if (arg5 != 1) {
        if (arg5 < 2) {
            temp_a0 = arg2 - arg0;
            if (arg5 != 0) {
                return 0;
            }
            var_t2 = SH((u32)arg4+0x4);
            var_a2 = SH((u32)arg4+0x0);
            temp_v1 = arg3 - arg1;
            var_t0 = SH((u32)arg4+0x8);
            var_a3 = SH((u32)arg4+0xC);
            var_a0 = (temp_a0 * (var_t2 - arg1)) + (temp_v1 * (arg0 - var_a2));
            var_a1 = (temp_v1 * (var_t0 - var_a2)) - (temp_a0 * (var_a3 - var_t2));
            var_v1 = 0;
            if (var_a1 != 0) {
                var_v1_2 = var_a0;
                if (var_a0 < 0) {
                    var_v1_2 = 0 - var_v1_2;
                }
                var_v0 = var_a1;
                if (var_a1 < 0) {
                    var_v0 = 0 - var_v0;
                }
                if (var_v0 >= var_v1_2) {
                    if (((var_a0 >= 0) || (var_v1 = 0, (var_a1 <= 0))) && ((var_a0 <= 0) || (var_v1 = 0, (var_a1 >= 0)))) {
                        var_v1_3 = var_a0;
                        if (var_a0 < 0) {
                            var_v1_3 = 0 - var_v1_3;
                        }
                        if (var_v1_3 > 0x1FFFF) {
                            do {
                                var_a0 = var_a0 >> 1;
                                var_v0_2 = var_a0;
                                if (var_a0 < 0) {
                                    var_v0_2 = 0 - var_v0_2;
                                }
                                var_a1 = var_a1 >> 1;
                            } while (var_v0_2 > 0x1FFFF);
                        }
                        goto block_24;
                    }
                } else {
                    goto block_80;
                }
            }
            goto block_82;
        }
        if (arg5 != 2) {
            temp_a0_2 = arg2 - arg0;
            if (arg5 != 3) {
                return 0;
            }
            var_t2 = SH((u32)arg4+0x14);
            var_a2 = SH((u32)arg4+0x10);
            temp_v1_2 = arg3 - arg1;
            var_t0 = SH((u32)arg4+0x0);
            var_a3 = SH((u32)arg4+0x4);
            var_a0_2 = (temp_a0_2 * (var_t2 - arg1)) + (temp_v1_2 * (arg0 - var_a2));
            var_a1 = (temp_v1_2 * (var_t0 - var_a2)) - (temp_a0_2 * (var_a3 - var_t2));
            var_v1 = 0;
            if (var_a1 != 0) {
                var_v1_4 = var_a0_2;
                if (var_a0_2 < 0) {
                    var_v1_4 = 0 - var_v1_4;
                }
                var_v0_3 = var_a1;
                if (var_a1 < 0) {
                    var_v0_3 = 0 - var_v0_3;
                }
                if (var_v0_3 >= var_v1_4) {
                    if (((var_a0_2 >= 0) || (var_v1 = 0, (var_a1 <= 0))) && ((var_a0_2 <= 0) || (var_v1 = 0, (var_a1 >= 0)))) {
                        var_v1_5 = var_a0_2;
                        if (var_a0_2 < 0) {
                            var_v1_5 = 0 - var_v1_5;
                        }
                        if (var_v1_5 > 0x1FFFF) {
                            do {
                                var_a0_2 = var_a0_2 >> 1;
                                var_v0_4 = var_a0_2;
                                if (var_a0_2 < 0) {
                                    var_v0_4 = 0 - var_v0_4;
                                }
                                var_a1 = var_a1 >> 1;
                            } while (var_v0_4 > 0x1FFFF);
                        }
                        var_v0_5 = (s32)((u32)var_a0_2 << 0xD);
                        if (var_a1 == 0) {
                            goto block_80;
                        }
                        goto block_81;
                    }
                } else {
                    goto block_80;
                }
            }
            goto block_82;
        }
        var_t2 = SH((u32)arg4+0x1C);
        temp_a0_3 = arg2 - arg0;
        var_a2 = SH((u32)arg4+0x18);
        temp_v1_3 = arg3 - arg1;
        var_t0 = SH((u32)arg4+0x10);
        var_a3 = SH((u32)arg4+0x14);
        var_a0 = (temp_a0_3 * (var_t2 - arg1)) + (temp_v1_3 * (arg0 - var_a2));
        var_a1 = (temp_v1_3 * (var_t0 - var_a2)) - (temp_a0_3 * (var_a3 - var_t2));
        var_v1 = 0;
        if (var_a1 != 0) {
            var_v1_6 = var_a0;
            if (var_a0 < 0) {
                var_v1_6 = 0 - var_v1_6;
            }
            var_v0_6 = var_a1;
            if (var_a1 < 0) {
                var_v0_6 = 0 - var_v0_6;
            }
            if (var_v0_6 >= var_v1_6) {
                if (((var_a0 >= 0) || (var_v1 = 0, (var_a1 <= 0))) && ((var_a0 <= 0) || (var_v1 = 0, (var_a1 >= 0)))) {
                    var_v1_7 = var_a0;
                    if (var_a0 < 0) {
                        var_v1_7 = 0 - var_v1_7;
                    }
                    if (var_v1_7 > 0x1FFFF) {
                        do {
                            var_a0 = var_a0 >> 1;
                            var_v0_7 = var_a0;
                            if (var_a0 < 0) {
                                var_v0_7 = 0 - var_v0_7;
                            }
                            var_a1 = var_a1 >> 1;
                        } while (var_v0_7 > 0x1FFFF);
                    }
                    goto block_24;
                }
            } else {
                goto block_80;
            }
        }
        goto block_82;
    }
    var_t2 = SH((u32)arg4+0xC);
    temp_a0_4 = arg2 - arg0;
    var_a2 = SH((u32)arg4+0x8);
    temp_v1_4 = arg3 - arg1;
    var_t0 = SH((u32)arg4+0x18);
    var_a3 = SH((u32)arg4+0x1C);
    var_a0 = (temp_a0_4 * (var_t2 - arg1)) + (temp_v1_4 * (arg0 - var_a2));
    var_a1 = (temp_v1_4 * (var_t0 - var_a2)) - (temp_a0_4 * (var_a3 - var_t2));
    var_v1 = 0;
    if (var_a1 != 0) {
        var_v1_8 = var_a0;
        if (var_a0 < 0) {
            var_v1_8 = 0 - var_v1_8;
        }
        var_v0_8 = var_a1;
        if (var_a1 < 0) {
            var_v0_8 = 0 - var_v0_8;
        }
        if (var_v0_8 >= var_v1_8) {
            if (((var_a0 >= 0) || (var_v1 = 0, (var_a1 <= 0))) && ((var_a0 <= 0) || (var_v1 = 0, (var_a1 >= 0)))) {
                var_v1_9 = var_a0;
                if (var_a0 < 0) {
                    var_v1_9 = 0 - var_v1_9;
                }
                if (var_v1_9 > 0x1FFFF) {
                    do {
                        var_a0 = var_a0 >> 1;
                        var_v0_9 = var_a0;
                        if (var_a0 < 0) {
                            var_v0_9 = 0 - var_v0_9;
                        }
                        var_a1 = var_a1 >> 1;
                    } while (var_v0_9 > 0x1FFFF);
                }
block_24:
                var_v1 = 0;
                if (var_a1 != 0) {
                    var_v0_5 = (s32)((u32)var_a0 << 0xD);
block_81:
                    temp_lo = var_v0_5 / var_a1;
                    var_v1 = 1;
                    *arg6 = var_a2 + ((s32) ((var_t0 - var_a2) * temp_lo) >> 0xD);
                    *arg7 = var_t2 + ((s32) ((var_a3 - var_t2) * temp_lo) >> 0xD);
                }
            }
        } else {
block_80:
            var_v1 = 0;
        }
    }
block_82:
    return var_v1;
}

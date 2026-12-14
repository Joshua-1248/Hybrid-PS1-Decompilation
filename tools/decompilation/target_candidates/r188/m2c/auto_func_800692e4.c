/* Unverified M2C draft; not matching C. */
s32 auto_func_800445e8(s32, s32);                   /* extern */
? auto_func_8007c18c(s8, u32);                      /* extern */
? auto_trap_80068a30(void *, s32);                  /* extern */
s32 game_rand16();                                  /* extern */

s32 auto_func_800692e4(s32 arg0, void *arg1, s32 arg2, s16 arg3, u16 arg4, s32 arg5, void *arg6, u32 arg7, s32 arg8, s32 arg9) {
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    s8 temp_a0;
    u16 var_v0_5;
    u8 temp_v0;
    void *var_s0;

    if (arg2 & 0x80) {
        var_s0 = ((arg7 & 0x3F) * 0x24) + 0x80105838;
        var_v0 = 0;
        if (var_s0->unk12 == (arg7 >> 6)) {
            var_v0 = 0;
            if (var_s0->unk8 != 0) {
                if (var_s0->unk4 != arg1) {
                    goto block_4;
                }
                goto block_30;
            }
        }
        /* Duplicate return node #48. Try simplifying control flow for better match */
        return var_v0;
    }
    if (arg6 != NULL) {
        var_v0_2 = arg2 & 0x10;
        if (!(arg2 & 1)) {
            var_v0_3 = arg6->unk14 - *(s16 *)0x8009E8C4;
            if (var_v0_3 < 0) {
                var_v0_3 = 0 - var_v0_3;
            }
            var_v0 = 0;
            if (var_v0_3 < 0xBB9) {
                var_v0_4 = arg6->unk16 - *(s16 *)0x8009E8CA;
                if (var_v0_4 < 0) {
                    var_v0_4 = 0 - var_v0_4;
                }
                var_v0 = 0;
                if (var_v0_4 < 0xBB9) {
                    goto block_13;
                }
                /* Duplicate return node #48. Try simplifying control flow for better match */
                return var_v0;
            }
            /* Duplicate return node #48. Try simplifying control flow for better match */
            return var_v0;
        }
        goto block_14;
    }
block_13:
    var_v0_2 = arg2 & 0x10;
block_14:
    if (var_v0_2 != 0) {
        var_s0 = (void *)0x80105838;
        goto block_29;
    }
    var_v1 = 0x40;
    if (!(arg2 & 4) && (arg1 != NULL)) {
        var_v0 = 0;
        if ((arg1 + 0x80150000)->unk5560 == 0) {
            var_v1 = 0x40;
            if ((u8) (arg1 + 0x800F0000)->unk5430 < (u8) (arg1 + 0x80090000)->unk-3128) {
                goto block_20;
            }
            goto block_4;
        }
        /* Duplicate return node #48. Try simplifying control flow for better match */
        return var_v0;
    }
block_20:
    var_s0 = (void *)0x80105838;
loop_21:
    if (var_s0->unk8 != 0) {
        var_v1 -= 1;
        var_s0 += 0x24;
        if (var_v1 != 0) {
            goto loop_21;
        }
    }
    if (var_v1 == 0) {
        var_v1_2 = 0x40;
        if (arg2 & 4) {
            var_s0 = (void *)0x80105838;
loop_26:
            if (var_s0->unk4 != arg1) {
                var_v1_2 -= 1;
                var_s0 += 0x24;
                if (var_v1_2 != 0) {
                    goto loop_26;
                }
            }
            var_v0 = 0;
            if (var_v1_2 != 0) {
                goto block_29;
            }
            /* Duplicate return node #48. Try simplifying control flow for better match */
            return var_v0;
        }
block_4:
        return 0;
    }
block_29:
    var_s0->unk12 = (u16) (var_s0->unk12 + 1);
block_30:
    if (var_s0->unk8 != 0) {
        temp_a0 = var_s0->unk5;
        if (temp_a0 >= 0) {
            (temp_a0 + 0x80100000)->unk-7028 = 0;
            auto_func_8007c18c(temp_a0, arg7);
            var_s0->unk5 = -1;
        }
        temp_v0 = var_s0->unk4;
        *(0x800F5430 + temp_v0) = (u8) (*(0x800F5430 + temp_v0) - 1);
    }
    var_v0_5 = arg2 | 0x40;
    if (arg1 != NULL) {
        *(0x800F5430 + (s32) arg1) = (u8) (*(0x800F5430 + (s32) arg1) + 1);
        var_v0_5 = arg2 | 0x40;
        if (arg2 & 8) {
            *(0x80155560 + (s32) arg1) = (u8) (*(0x80155560 + (s32) arg1) + 1);
            var_v0_5 = arg2 | 0x40;
        }
    }
    var_s0->unk8 = var_v0_5;
    if (arg2 & 2) {
        var_s0->unk0 = 0;
    } else {
        var_s0->unk0 = (s32) (arg0 + 8);
    }
    var_s0->unk14 = (s16) arg8;
    var_s0->unk16 = (s16) arg9;
    var_s0->unk4 = (u8) arg1;
    var_s0->unk1C = arg6;
    var_s0->unk18 = arg3;
    var_s0->unk1A = arg4;
    var_s0->unk20 = arg5;
    if (arg2 & 0x120) {
        var_s0->unk5 = -1;
        var_s0->unk6 = -3;
        var_s0->unk0 = arg0;
        var_s0->unkA = 0;
        var_s0->unkE = 0;
        if (arg2 & 0x20) {
            var_s0->unk10 = (s16) ((game_rand16() & 0xF) + 2);
        } else {
            var_v1_3 = (s32) ((auto_func_800445e8(arg6->unk14 - *(s16 *)0x800EE2E4, arg6->unk16 - *(s16 *)0x800EE2E6) >> 6) * 0x2E8C) >> 0x10;
            if (var_v1_3 > 0) {
                var_v1_3 -= 1;
            }
            var_s0->unk10 = (s16) var_v1_3;
        }
    } else {
        auto_trap_80068a30(var_s0, arg0);
    }
    var_v0 = (var_s0->unk12 << 6) | ((s32) ((var_s0 - 0x80105838) * 0x38E38E39) >> 2);
    return var_v0;
}

/* Unverified M2C draft; not matching C. */
s32 auto_func_80081c98(?, ?);                       /* extern */
s32 auto_func_80081cb8(?, ?);                       /* extern */
s32 auto_func_80081d08(?, void *, ?);               /* extern */
s32 auto_func_800820d0(void *, s32);                /* extern */
s32 auto_func_80082134(?);                          /* extern */
? libapi_printf(?, u8);                             /* extern */
? xbuild_8001be24(void *);                          /* extern */
? xbuild_8001beb8(?);                               /* extern */

s32 xbuild_8001cbf0(void *arg0, void *arg1, s32 arg2) {
    s32 sp10;
    s32 sp14;
    s32 sp18;
    s32 temp_a0;
    s32 temp_s0;
    s32 temp_s6;
    s32 temp_v0;
    s32 var_a1;
    s32 var_s2;
    s32 var_s4;
    s32 var_v0;
    s32 var_v1;
    u8 temp_a1;
    void *var_s1;

    var_s1 = arg1;
    var_v1 = arg2 + 0x7FF;
    if (var_v1 < 0) {
        var_v1 = arg2 + 0xFFE;
    }
    sp10 = var_s1->unk-C;
    sp14 = var_s1->unk-8;
    var_s4 = var_v1 >> 0xB;
    sp18 = var_s1->unk-4;
    temp_s6 = arg2 - ((var_s4 << 0xB) - 0x803);
    if (var_s4 > 0) {
        var_s2 = 0x10;
loop_4:
        var_s2 -= 1;
loop_5:
        if (auto_func_80081d08(6, arg0, 0x8009FA34) == 0) {
            var_v0 = -2;
            if (var_s2 > 0) {
                temp_a1 = *(u8 *)0x8009FA34;
                var_v0 = -5;
                if (!(temp_a1 & 0x10)) {
                    libapi_printf(0x80010FEC, temp_a1);
                    temp_s0 = *(s32 *)0x800ED114;
                    if ((u32) (*(s32 *)0x800ED114 * 0) < 0x3DU) {
loop_9:
                        if ((auto_func_80081c98(1, 0x8009FA34) == 0) && ((u32) (*(s32 *)0x800ED114 - temp_s0) < 0x3DU)) {
                            goto loop_9;
                        }
                    }
                    goto block_15;
                }
            }
            /* Duplicate return node #34. Try simplifying control flow for better match */
            return var_v0;
        }
        do {
            temp_v0 = auto_func_80081c98(1, 0x8009FA34);
        } while (temp_v0 == 0);
        if (temp_v0 == 5) {
            var_v0 = -2;
            if (var_s2 > 0) {
block_15:
                xbuild_8001beb8(0xA0);
                var_s2 -= 1;
                goto loop_5;
            }
            /* Duplicate return node #34. Try simplifying control flow for better match */
            return var_v0;
        }
loop_16:
loop_17:
        temp_a0 = auto_func_80081cb8(1, 0x8009FA34);
        if (*(void *)0x8009FA34 & 0x10) {
            return -5;
        }
        if (temp_a0 != 0) {
            if (temp_a0 != 5) {
                var_a1 = 0x800;
                if (var_s4 == 1) {
                    var_a1 = temp_s6;
                }
                if ((auto_func_800820d0(var_s1 - 0xC, (s32) (var_a1 + 0xC) >> 2) == 0) || (auto_func_80082134(0) != 0)) {
                    goto block_25;
                }
                if (((var_s1->unk-A == arg0->unk2) && (var_s1->unk-B == arg0->unk1) && (var_s1->unk-C == arg0->unk0)) || (var_s2 <= 0)) {
                    var_s1->unk-C = sp10;
                    var_s1->unk-8 = sp14;
                    var_s4 -= 1;
                    var_s1->unk-4 = sp18;
                    if (var_s4 > 0) {
                        var_s1 += 0x800;
                        sp10 = var_s1->unk-C;
                        sp14 = var_s1->unk-8;
                        sp18 = var_s1->unk-4;
                        xbuild_8001be24(arg0);
                        goto loop_16;
                    }
                    goto block_33;
                }
                goto loop_4;
            }
block_25:
            var_s2 -= 1;
            if (var_s2 <= 0) {
                return -2;
            }
            goto loop_5;
        }
        goto loop_17;
    }
block_33:
    var_v0 = 0;
    return var_v0;
}

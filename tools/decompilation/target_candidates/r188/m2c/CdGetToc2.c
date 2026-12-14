/* Unverified M2C draft; not matching C. */
s32 auto_func_80081f6c(?, s8 *, ? *, s8);           /* extern */
s32 auto_leaf_80081cd8(s32);                        /* extern */
? libapi_printf(?, s32, s32);                       /* extern */

s32 CdGetToc2(void *arg1) {
    s8 sp10;
    ? sp18;
    s32 temp_s1;
    s32 temp_s3;
    s32 temp_s5;
    s32 var_s0;
    s32 var_s2;
    s32 var_s2_2;
    s8 temp_a3;
    u8 temp_a1;
    u8 temp_a2;
    void *var_s0_2;
    void *var_s1;

    sp10 = 1;
    temp_s5 = auto_leaf_80081cd8(0);
    if (auto_func_80081f6c(0x13, NULL, &sp18) != 0) {
        var_s0 = ((sp19 >> 4) * 0xA) + (sp19 & 0xF);
        temp_s3 = ((sp1A >> 4) * 0xA) + (sp1A & 0xF);
        if (*(s32 *)0x8009CCF8 >= 2) {
            libapi_printf(0x80015FF8, var_s0, temp_s3);
        }
        sp10 = 0;
        if (auto_func_80081f6c(0x14, &sp10, &sp18) != 0) {
            arg1->unk0 = sp19;
            arg1->unk2 = 0;
            arg1->unk1 = sp1A;
            var_s2 = 1;
            if (temp_s3 >= var_s0) {
                var_s1 = arg1 + 4;
loop_6:
                temp_a3 = ((var_s0 / 10) * 0x10) + (var_s0 % 10);
                sp10 = temp_a3;
                var_s2 += 1;
                if (auto_func_80081f6c(0x14, &sp10, &sp18, temp_a3) != 0) {
                    var_s1->unk0 = sp19;
                    var_s0 += 1;
                    var_s1->unk2 = 0;
                    var_s1->unk1 = sp1A;
                    var_s1 += 4;
                    if (temp_s3 < var_s0) {
                        goto block_8;
                    }
                    goto loop_6;
                }
                goto block_13;
            }
block_8:
            temp_s1 = var_s2 - 1;
            if (*(void *)0x8009CCF8 >= 2) {
                var_s2_2 = 0;
                if (temp_s1 >= 0) {
                    var_s0_2 = arg1;
                    do {
                        temp_a1 = var_s0_2->unk0;
                        temp_a2 = var_s0_2->unk1;
                        var_s0_2 += 4;
                        var_s2_2 += 1;
                        libapi_printf(0x80016008, (s32) temp_a1, (s32) temp_a2);
                    } while (temp_s1 >= var_s2_2);
                }
            }
            auto_leaf_80081cd8(temp_s5);
            return temp_s1;
        }
        goto block_13;
    }
block_13:
    if (*(void *)0x8009CCF8 != 0) {
        libapi_printf(0x80016024);
    }
    auto_leaf_80081cd8(temp_s5);
    return 0;
}

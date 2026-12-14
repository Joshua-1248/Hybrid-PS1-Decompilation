/* Unverified M2C draft; not matching C. */
? auto_large_800285b4(?, ?);                        /* extern */
s16 getclut(u16, u16);                              /* extern */
s16 material_compute_tpage(u8, s32, s16, s16);      /* extern */
s32 xbuild_800490d4(s16, u8, u16 *, s32);           /* extern */

void muf_postprocess(s32 arg0) {
    u16 sp10;
    u16 sp12;
    u16 sp14;
    u16 sp16;
    s16 *var_s4;
    s16 *var_s4_2;
    s16 temp_s0_2;
    s16 temp_s1;
    s16 temp_v0;
    s16 temp_v0_2;
    s16 var_s3_2;
    s16 var_s3_3;
    s32 *var_s2;
    s32 *var_s2_2;
    s32 temp_s0;
    s32 var_s0_2;
    s32 var_s3;
    s32 var_s3_4;
    s32 var_v0;
    u16 temp_a0;
    u16 var_s0;
    u16 var_s1;
    u16 var_v0_2;
    u8 temp_v1;
    u8 temp_v1_2;
    void *var_s2_3;
    void *var_v1;

    if ((arg0 << 0x10) != 0) {
        var_s3 = 0;
        var_v1 = (void *)0x80101D90;
        do {
            var_s3 += 1;
            var_v1->unk6 = (u16) *(0x801014F0 + (var_v1->unk6 * 2));
            var_v1 += 0x14;
        } while (var_s3 < 0x2DA);
        return;
    }
    var_s1 = 0x300;
    var_s0 = 0x198;
    var_s3_2 = 0;
    var_s4 = (s16 *)0x801014F0;
    var_s2 = (s32 *)0x80156F18;
    do {
        if ((var_s3_2 + 0x80170000)->unk6220 == 1) {
            sp10 = 0x300;
            sp12 = var_s0;
            sp14 = 0x100;
            sp16 = 1;
            xbuild_800490d4(var_s3_2, -1U, &sp10, *var_s2);
            temp_v0 = getclut(0x300U, var_s0);
            var_s0 += 1;
            *var_s4 = temp_v0;
        }
        if (var_s0 == 0x1FC) {
            auto_large_800285b4(0x80012BF8, 0);
        }
        var_s4 += 2;
        var_s3_2 += 1;
        var_s2 += 4;
    } while (var_s3_2 < 0x1A0);
    var_s3_3 = 0;
    var_s4_2 = (s16 *)0x801014F0;
    var_s2_2 = (s32 *)0x80156F18;
    do {
        if ((var_s3_3 + 0x80170000)->unk6220 == 2) {
            sp14 = 0x10;
            sp10 = var_s1;
            sp12 = var_s0;
            sp16 = 1;
            xbuild_800490d4(var_s3_3, -2U, &sp10, *var_s2_2);
            temp_v0_2 = getclut(var_s1, var_s0);
            var_s1 += 0x40;
            *var_s4_2 = temp_v0_2;
            if (var_s1 == 0x400) {
                var_s1 = 0x300;
                var_s0 += 1;
            }
            if (var_s0 == 0x1FC) {
                auto_large_800285b4(0x80012C0C, 0);
            }
        }
        var_s4_2 += 2;
        var_s3_3 += 1;
        var_s2_2 += 4;
    } while (var_s3_3 < 0x1A0);
    var_s3_4 = 0;
    var_s2_3 = (void *)0x80101D90;
    do {
        if (var_s2_3->unk0 != 0) {
            sp10 = var_s2_3->unkA;
            sp12 = var_s2_3->unkC;
            temp_a0 = var_s2_3->unkE;
            sp14 = temp_a0;
            temp_v1 = var_s2_3->unk4;
            if (temp_v1 != 1) {
                if ((s32) temp_v1 < 2) {
                    var_s0_2 = var_s3_4 << 0x10;
                    if (temp_v1 == 0) {
                        var_v0 = (s32) (temp_a0 << 0x10) >> 0x12;
                        goto block_24;
                    }
                } else {
                    goto block_25;
                }
            } else {
                var_v0 = (s32) (temp_a0 << 0x10) >> 0x11;
block_24:
                sp14 = (u16) var_v0;
block_25:
                var_s0_2 = var_s3_4 << 0x10;
            }
            temp_s0 = var_s0_2 >> 0x10;
            sp16 = var_s2_3->unk10;
            var_s2_3->unk0 = xbuild_800490d4((s16) temp_s0, var_s2_3->unk4, &sp10, var_s2_3->unk0);
            temp_s0_2 = sp10 & 0xFFC0;
            temp_s1 = sp12 & 0xFF00;
            var_s2_3->unk8 = material_compute_tpage(var_s2_3->unk4, temp_s0, temp_s0_2, temp_s1);
            var_s2_3->unkA = (u16) (var_s2_3->unkA - temp_s0_2);
            temp_v1_2 = var_s2_3->unk4;
            var_s2_3->unkC = (u16) (var_s2_3->unkC - temp_s1);
            switch (temp_v1_2) {                    /* irregular */
            case 0:
                var_v0_2 = var_s2_3->unkA * 4;
block_31:
                var_s2_3->unkA = var_v0_2;
                break;
            case 1:
                var_v0_2 = var_s2_3->unkA * 2;
                goto block_31;
            }
            var_s2_3->unk6 = (u16) ((var_s2_3->unk6 * 2) + 0x80100000)->unk14F0;
        }
        var_s3_4 += 1;
        var_s2_3 += 0x14;
    } while (var_s3_4 < 0x2DA);
}

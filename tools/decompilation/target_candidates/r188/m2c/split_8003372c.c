/* Unverified M2C draft; not matching C. */
s32 split_800330c4(void *, s16 *);                  /* extern */
s32 split_800331e4(? *, s16 *);                     /* extern */

void split_8003372c(s16 *arg0) {
    ? *var_s3;
    s16 *temp_s1;
    s16 *var_s1;
    s16 temp_v1;
    s16 temp_v1_3;
    s16 var_s2_2;
    s16 var_v0;
    s32 temp_v0;
    s32 var_s2;
    s32 var_s2_4;
    s32 var_v0_2;
    s32 var_v0_3;
    u16 var_v1_2;
    u32 var_s2_3;
    void *temp_v1_2;
    void *temp_v1_4;
    void *var_a0;
    void *var_s0;
    void *var_s0_2;
    void *var_v1;

    saved_reg_gp->unk17A0 = (s16) (((s32) ((saved_reg_gp->unk1768 * 0x10) + 0x80090000)->unk-6E4 >> 9) + 0x80);
    if (*(s32 *)0x8009E774 != 0) {
        var_s2 = 0xEA;
        var_v1 = (void *)0x800EE2D4;
        var_a0 = (void *)0x800EE2D4;
        do {
            var_s2 -= 2;
            var_v1->unk0 = (s32) (var_a0->unk0 & ~0x1000);
            temp_v0 = var_a0->unk7C;
            var_a0 += 0xF8;
            var_v1->unk7C = (s32) (temp_v0 & ~0x1000);
            var_v1 += 0xF8;
        } while (var_s2 != 0);
    }
    var_s1 = arg0;
    var_v0 = *var_s1;
    var_v1_2 = (u16) *var_s1;
    var_s2_2 = 0;
    if (var_v0 >= 0) {
        do {
            (((s16) var_v1_2 * 0x68) + 0x801575A0)->unk64 = 0;
            temp_v1 = *var_s1;
            var_s1 += 2;
            ((temp_v1 * 0x68) + 0x801575A0)->unk44 = var_s2_2;
            var_v1_2 = (u16) *var_s1;
            var_s2_2 += 1;
        } while (*var_s1 >= 0);
        var_s1 = arg0;
        var_v0 = *var_s1;
        var_v1_2 = (u16) *var_s1;
    }
    var_s2_3 = 0;
    if (var_v0 >= 0) {
        do {
            var_s0 = (((s16) var_v1_2 * 0x68) + 0x801575A0)->unk60;
            if (var_s0 != NULL) {
                do {
                    if ((*(void *)0x8009E774 != 0) && (var_s2_3 < 0x28U)) {
                        var_s2_3 += 1;
                        var_s0->unk4 = (s32) (var_s0->unk4 | 0x1000);
                    }
                    if (var_s0->unk4 & 0x4000) {
                        var_v0_2 = split_800330c4(var_s0, var_s1) << 0x10;
                    } else {
                        var_v0_2 = var_s0->unk12 << 0x10;
                    }
                    temp_v1_2 = ((var_v0_2 >> 0x10) * 0x68) + 0x801575A0;
                    var_s0->unk0 = (void *) temp_v1_2->unk64;
                    temp_v1_2->unk64 = var_s0;
                    var_s0 = var_s0->unk20;
                } while (var_s0 != NULL);
            }
            var_s1 += 2;
            var_v1_2 = (u16) *var_s1;
        } while (*var_s1 >= 0);
    }
    var_s3 = (? *)0x800EBD20;
    var_s2_4 = 0x8C;
    var_s0_2 = (void *)0x800EBD32;
    do {
        if (var_s0_2->unk-E != 0) {
            if (var_s0_2->unk-C != 0) {
                temp_v1_3 = var_s0_2->unk0;
                temp_s1 = &arg0[((temp_v1_3 * 0x68) + 0x801575A0)->unk44];
                if (*temp_s1 == temp_v1_3) {
                    var_v0_3 = split_800331e4(var_s3, temp_s1) << 0x10;
                    goto block_24;
                }
            } else {
                var_v0_3 = (u16) var_s0_2->unk0 << 0x10;
block_24:
                temp_v1_4 = ((var_v0_3 >> 0x10) * 0x68) + 0x801575A0;
                *var_s3 = temp_v1_4->unk64;
                temp_v1_4->unk64 = var_s3;
            }
        }
        var_s2_4 -= 1;
        var_s0_2 += 0x24;
        var_s3 += 0x24;
    } while (var_s2_4 != 0);
}

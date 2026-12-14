/* Unverified M2C draft; not matching C. */
? auto_leaf_800241c0(u8, s32, u8);                  /* extern */

void auto_func_8006b0c8(void *arg0) {
    s16 *var_t1;
    s16 *var_t2;
    s16 temp_v0_3;
    s16 temp_v1;
    s32 temp_a1;
    s32 temp_v0_2;
    s32 var_a2;
    s32 var_a2_2;
    s32 var_a2_3;
    s32 var_a2_4;
    s32 var_t0;
    s8 temp_a0_2;
    s8 var_v1_3;
    u16 *var_a0;
    u16 temp_v0;
    u8 temp_a0;
    u8 temp_a2;
    void *var_a0_2;
    void *var_a1;
    void *var_v1;
    void *var_v1_2;

    saved_reg_gp->unk1670 = (s32) arg0->unk0;
    *(s16 *)0x8009E764 = (s16) arg0->unk14;
    *(s32 *)0x80156D8C = ((u32) arg0->unk10 >> 0xA) & 1;
    *(s16 *)0x8009E8CE = (s16) arg0->unk15;
    *(s32 *)0x80156DA0 = (s32) arg0->unk18;
    *(s32 *)0x80156D9C = (s32) arg0->unk19;
    *(s32 *)0x80156DAC = (s32) arg0->unk1A;
    *(s32 *)0x80156DB4 = (s32) arg0->unk1B;
    temp_a1 = ((u32) arg0->unk10 >> 9) & 1;
    *(s32 *)0x8009E82C = ((u32) arg0->unk10 >> 8) & 1;
    *(s32 *)0x8009E740 = temp_a1;
    temp_a2 = arg0->unk16;
    *(void *)0x8009E880 = (s32) (*(s32 *)0x8009E880 | (((u32) arg0->unk10 >> 0xB) & 1));
    *(void *)0x8009E96C = (s32) (*(s32 *)0x8009E96C | temp_a2);
    if (temp_a1 != 0) {
        *(s32 *)0x800ED0E4 = 1;
    }
    if (*(void *)0x8009E880 != 0) {
        *(s32 *)0x800ED110 = 1;
    }
    if (arg0->unk17 != 0) {
        *(s32 *)0x80156D90 = (s32) ((*(void *)0x8009E764 * 2) + 0x80090000)->unk-63CC;
    } else {
        *(void *)0x80156D90 = 0;
    }
    if (arg0->unk18 != 0) {
        *(s32 *)0x80156DA8 = (s32) ((*(void *)0x8009E764 * 2) + 0x80090000)->unk-63BC;
    } else {
        *(void *)0x80156DA8 = 0;
    }
    if (arg0->unk19 != 0) {
        *(s32 *)0x80156DA4 = (s32) ((*(void *)0x8009E764 * 2) + 0x80090000)->unk-63E4;
    } else {
        *(void *)0x80156DA4 = 0;
    }
    if (arg0->unk1A != 0) {
        *(s32 *)0x80156DB0 = (s32) ((*(void *)0x8009E764 * 2) + 0x80090000)->unk-63DC;
    } else {
        *(void *)0x80156DB0 = 0;
    }
    if (arg0->unk1B != 0) {
        *(s32 *)0x80156DB8 = (s32) ((*(void *)0x8009E764 * 2) + 0x80090000)->unk-63D4;
    } else {
        *(void *)0x80156DB8 = 0;
    }
    *(s32 *)0x80156D94 = arg0->unk1C * 4;
    *(s32 *)0x80156D98 = arg0->unk1D * 4;
    temp_a0 = arg0->unk1E;
    *(s32 *)0x80156DBC = (s32) temp_a0;
    auto_leaf_800241c0(temp_a0, temp_a1, temp_a2);
    var_a2 = 0;
    var_a0 = (u16 *)0x800DB638;
    *(s32 *)0x80156DC4 = (s32) arg0->unk1F;
    var_v1 = arg0;
    *(s16 *)0x8009E824 = (s16) arg0->unk13;
    do {
        temp_v0 = var_v1->unk24;
        var_v1 += 2;
        var_a2 += 1;
        *var_a0 = temp_v0;
        var_a0 += 2;
    } while (var_a2 < 7);
    *(s16 *)0x800DB646 = 0;
    var_a2_2 = 0;
    var_v1_2 = (void *)0x8008968C;
    do {
        var_v1_2->unk9 = 0;
        var_v1_2->unk12 = 0;
        var_a2_2 += 1;
        var_v1_2 += 0x2C;
    } while (var_a2_2 < 8);
    var_a2_3 = 8;
    var_a0_2 = (void *)0x800897EC;
    do {
        temp_v0_2 = var_a2_3 - 8;
        var_a0_2->unk9 = 0;
        var_a2_3 += 1;
        var_a0_2->unk12 = (s16) (((s32) arg0->unk20 >> temp_v0_2) & 1);
        var_a0_2 += 0x2C;
    } while (var_a2_3 < 0x20);
    temp_v1 = *(void *)0x8009E8CE;
    var_a2_4 = 0;
    var_t2 = (s16 *)0x80089C0C;
    var_t1 = (s16 *)0x800DB638;
    ((temp_v1 * 0x2C) + 0x80090000)->unk-6962 = 1;
    (((temp_v1 + 4) * 0x2C) + 0x80090000)->unk-6962 = 1;
    do {
        if (*var_t2 < *var_t1) {
            var_t0 = 0x18;
            var_a1 = (void *)0x80089AAC;
            do {
                if ((var_a1->unk12 != 0) && (var_a1->unk10 == var_a2_4)) {
                    temp_a0_2 = var_a1->unkB;
                    if (temp_a0_2 > 0) {
                        var_v1_3 = *var_t1 - *var_t2;
                        if (temp_a0_2 < var_v1_3) {
                            var_v1_3 = temp_a0_2;
                        }
                        var_a1->unk9 = var_v1_3;
                        *var_t1 = (u16) *var_t1 - var_v1_3;
                    }
                }
                var_t0 -= 1;
                var_a1 -= 0x2C;
            } while (var_t0 >= 4);
            temp_v0_3 = *var_t2;
            if (temp_v0_3 < *var_t1) {
                *var_t1 = temp_v0_3;
            }
        }
        var_t2 += 2;
        var_a2_4 += 1;
        var_t1 += 2;
    } while (var_a2_4 < 8);
}

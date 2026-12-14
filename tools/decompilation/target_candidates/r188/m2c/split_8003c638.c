/* Unverified M2C draft; not matching C. */
s32 auto_leaf_80044584(s16, s32, s32);              /* extern */
s32 auto_leaf_8006a008();                           /* extern */
void *ecd_alloc(?, s32, s32, s16, s32, s32, s32, s32); /* extern */
? split_80037e1c(void *, ?, s16);                   /* extern */
? split_80038544(s16, void *, ?, s16, s32);         /* extern */
? split_8003c518(void *, s16, ?);                   /* extern */
? xbuild_80063f44(s32, s32, s32, s32, ? *, s32 *);  /* extern */
s16 xbuild_8009d5b4(s32, s32);                      /* extern */

void split_8003c638(void *arg0) {
    ? sp20;
    s32 sp220;
    s32 sp228;
    s32 sp230;
    s32 sp238;
    s32 sp240;
    s16 temp_t0_2;
    s16 temp_t0_3;
    s16 temp_t0_4;
    s16 temp_v0_14;
    s32 temp_a3;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 temp_s1_3;
    s32 temp_s6;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_fp;
    s32 var_s4;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v1;
    s8 temp_t0;
    void *temp_v0;
    void *temp_v0_10;
    void *temp_v0_11;
    void *temp_v0_12;
    void *temp_v0_13;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v0_5;
    void *temp_v0_6;
    void *temp_v0_7;
    void *temp_v0_8;
    void *temp_v0_9;
    void *var_s2;

    temp_t0 = arg0->unk76;
    temp_v0 = (temp_t0 * 0x2C) + 0x8008968C;
    sp240 = (s32) temp_t0;
    temp_t0_2 = temp_v0->unk1C;
    sp238 = (s32) temp_t0_2;
    if (temp_t0_2 > 0) {
        temp_s6 = temp_v0->unk18;
        if (temp_s6 > 0) {
            temp_t0_3 = arg0->unk14;
            sp228 = (s32) temp_t0_3;
            temp_t0_4 = arg0->unk16;
            sp230 = (s32) temp_t0_4;
            var_fp = (s32) (arg0->unk56 << 0x10) >> 0x11;
            temp_s0 = (arg0->unk18 - var_fp) - 8;
            temp_a3 = 0 - temp_t0_4;
            xbuild_80063f44((s32) (temp_t0_3 + 0x7EFF) >> 9, (s32) (temp_t0_3 + 0x80FF) >> 9, (s32) (temp_a3 + 0x7EFF) >> 9, (s32) (temp_a3 + 0x80FF) >> 9, &sp20, &sp220);
            if (sp220 > 0) {
                temp_s1 = temp_s6 >> 2;
                temp_v0_2 = ecd_alloc(0xB4, sp228, sp230, (s16) (temp_s0 - ((u32) (auto_leaf_8006a008() & 0xFF) >> 3)), (s32) arg0->unk12, 0, 0, -2);
                if (temp_v0_2 != NULL) {
                    temp_v0_2->unk44 = (s16) temp_s1;
                }
                temp_v0_3 = ecd_alloc(0xB4, sp228, sp230, (s16) (temp_s0 - ((u32) (auto_leaf_8006a008() & 0xFF) >> 3)), (s32) arg0->unk12, 0x2A6, 0, -2);
                if (temp_v0_3 != NULL) {
                    temp_v0_3->unk44 = (s16) temp_s1;
                }
                temp_v0_4 = ecd_alloc(0xB4, sp228, sp230, (s16) (temp_s0 - ((u32) (auto_leaf_8006a008() & 0xFF) >> 3)), (s32) arg0->unk12, 0x54C, 0, -2);
                if (temp_v0_4 != NULL) {
                    temp_v0_4->unk44 = (s16) temp_s1;
                }
                temp_v0_5 = ecd_alloc(0xB4, sp228, sp230, (s16) (temp_s0 - ((u32) (auto_leaf_8006a008() & 0xFF) >> 3)), (s32) arg0->unk12, 0x7F2, 0, -2);
                if (temp_v0_5 != NULL) {
                    temp_v0_5->unk44 = (s16) temp_s1;
                }
                temp_v0_6 = ecd_alloc(0xB4, sp228, sp230, (s16) (temp_s0 - ((u32) (auto_leaf_8006a008() & 0xFF) >> 3)), (s32) arg0->unk12, 0xA98, 0, -2);
                if (temp_v0_6 != NULL) {
                    temp_v0_6->unk44 = (s16) temp_s1;
                }
                temp_v0_7 = ecd_alloc(0xB4, sp228, sp230, (s16) (temp_s0 - ((u32) (auto_leaf_8006a008() & 0xFF) >> 3)), (s32) arg0->unk12, 0xD3E, 0, -2);
                if (temp_v0_7 != NULL) {
                    temp_v0_7->unk44 = (s16) temp_s1;
                }
                if (var_fp < 0x10) {
                    var_fp = 0x10;
                }
                temp_s0_2 = temp_s0 - var_fp;
                temp_s1_2 = temp_s6 >> 3;
                temp_v0_8 = ecd_alloc(0xB3, sp228, sp230, (s16) (temp_s0_2 - ((u32) (auto_leaf_8006a008() & 0xFF) >> 4)), (s32) arg0->unk12, 0, 0, -2);
                if (temp_v0_8 != NULL) {
                    temp_v0_8->unk44 = (s16) temp_s1_2;
                }
                temp_v0_9 = ecd_alloc(0xB3, sp228, sp230, (s16) (temp_s0_2 - ((u32) (auto_leaf_8006a008() & 0xFF) >> 4)), (s32) arg0->unk12, 0x2A6, 0, -2);
                if (temp_v0_9 != NULL) {
                    temp_v0_9->unk44 = (s16) temp_s1_2;
                }
                temp_v0_10 = ecd_alloc(0xB3, sp228, sp230, (s16) (temp_s0_2 - ((u32) (auto_leaf_8006a008() & 0xFF) >> 4)), (s32) arg0->unk12, 0x54C, 0, -2);
                if (temp_v0_10 != NULL) {
                    temp_v0_10->unk44 = (s16) temp_s1_2;
                }
                temp_v0_11 = ecd_alloc(0xB3, sp228, sp230, (s16) (temp_s0_2 - ((u32) (auto_leaf_8006a008() & 0xFF) >> 4)), (s32) arg0->unk12, 0x7F2, 0, -2);
                if (temp_v0_11 != NULL) {
                    temp_v0_11->unk44 = (s16) temp_s1_2;
                }
                temp_v0_12 = ecd_alloc(0xB3, sp228, sp230, (s16) (temp_s0_2 - ((u32) (auto_leaf_8006a008() & 0xFF) >> 4)), (s32) arg0->unk12, 0xA98, 0, -2);
                if (temp_v0_12 != NULL) {
                    temp_v0_12->unk44 = (s16) temp_s1_2;
                }
                temp_v0_13 = ecd_alloc(0xB3, sp228, sp230, (s16) (temp_s0_2 - ((u32) (auto_leaf_8006a008() & 0xFF) >> 4)), (s32) arg0->unk12, 0xD3E, 0, -2);
                if (temp_v0_13 != NULL) {
                    temp_v0_13->unk44 = (s16) temp_s1_2;
                }
                split_8003c518(arg0, ((sp240 * 0x2C) + 0x80090000)->unk-6956, 4);
                var_s4 = 0;
                if (sp220 > 0) {
                    var_v0 = 0 * 2;
                    do {
                        var_s2 = (((sp + var_v0)->unk20 * 0x68) + 0x80150000)->unk7600;
                        if (var_s2 != NULL) {
                            do {
                                if ((var_s2 != arg0) && (var_s2->unk4 & 0x10)) {
                                    temp_s1_3 = var_s2->unk14 - sp228;
                                    temp_s0_3 = var_s2->unk16 - sp230;
                                    temp_v0_14 = xbuild_8009d5b4(temp_s1_3, temp_s0_3);
                                    var_v1 = auto_leaf_80044584(temp_v0_14, temp_s1_3, temp_s0_3) - var_s2->unk1C;
                                    var_v0_2 = var_v1 < temp_s6;
                                    if (var_v1 < 0) {
                                        var_v1 = 0;
                                        var_v0_2 = temp_s6 > 0;
                                    }
                                    if (var_v0_2 != 0) {
                                        temp_v1 = 0x400 - ((s32) (var_v1 << 0xA) / temp_s6);
                                        if (temp_v1 > 0) {
                                            temp_v1_2 = (s32) (temp_v1 * sp238) >> 0xA;
                                            if (var_s2 == (void *)0x800EE2D0) {
                                                split_80037e1c(arg0, 0x19, (s16) temp_v1_2);
                                            } else {
                                                split_80038544(temp_v0_14, var_s2, 0x19, (s16) temp_v1_2, 0);
                                            }
                                        }
                                    }
                                }
                                var_s2 = var_s2->unk20;
                            } while (var_s2 != NULL);
                        }
                        var_s4 += 1;
                        var_v0 = var_s4 * 2;
                    } while (var_s4 < sp220);
                }
            }
        }
    }
}

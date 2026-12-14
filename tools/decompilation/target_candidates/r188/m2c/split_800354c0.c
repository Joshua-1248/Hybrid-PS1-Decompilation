/* Unverified M2C draft; not matching C. */
? ecd_free(s32);                                    /* extern */
s16 *room_get_draw_order_list(s16, ?);              /* extern */
? split_800350a8(void *, ?);                        /* extern */

void split_800354c0(void) {
    s16 *var_s0;
    s16 var_v0;
    s32 temp_v0_3;
    s32 temp_v1;
    s32 var_s3;
    s32 var_s3_2;
    s8 *var_s2_2;
    u16 temp_v0;
    u16 temp_v0_2;
    u16 temp_v1_2;
    u16 var_v1_3;
    void *temp_s0;
    void *temp_s1;
    void *var_a0;
    void *var_s1;
    void *var_s2;
    void *var_v1;
    void *var_v1_2;
    void *var_v1_4;

    if (!(*(s32 *)0x8009E980 & 0x1F)) {
        var_s1 = (void *)0x801575A0;
        var_s3 = 0x400;
        var_s2 = (void *)0x801575E0;
        do {
            if (var_s2->unk0 & 0x400000) {
                temp_v0 = var_s2->unkE;
                if (!(temp_v0 & 0x8000)) {
                    var_v0 = (s16) temp_v0;
                    do {
                        temp_v1 = var_v0 * 0xC;
                        temp_s0 = temp_v1 + 0x800A0B94;
                        temp_v1_2 = temp_s0->unk8;
                        if (!(temp_v1_2 & 0x400) && (temp_v1_2 & 0x200)) {
                            var_v1 = var_s1->unk60;
                            if (var_v1 != NULL) {
loop_9:
                                if (var_v1->unk1A == *(0x800A0B94 + temp_v1)) {
                                    ecd_free((s32) ((0 - ((var_v1 - 0x800EE2D0) * 0x42108421)) << 0xE) >> 0x10);
                                } else {
                                    var_v1 = var_v1->unk20;
                                    if (var_v1 != NULL) {
                                        goto loop_9;
                                    }
                                }
                            }
                        }
                        temp_v0_2 = temp_s0->unkA;
                        var_v0 = (s16) temp_v0_2;
                    } while (!(temp_v0_2 & 0x8000));
                }
                var_s2->unk0 = (s32) (var_s2->unk0 & 0xFFBFFFFF);
            }
            var_s3 -= 1;
            var_s2 += 0x68;
            var_s1 += 0x68;
        } while (var_s3 != 0);
    }
    var_s3_2 = 0xEA;
    var_v1_2 = (void *)0x800EE2D4;
    var_a0 = (void *)0x800EE2D4;
    do {
        var_s3_2 -= 2;
        var_v1_2->unk0 = (s32) (var_a0->unk0 & ~0x1000);
        temp_v0_3 = var_a0->unk7C;
        var_a0 += 0xF8;
        var_v1_2->unk7C = (s32) (temp_v0_3 & ~0x1000);
        var_v1_2 += 0xF8;
    } while (var_s3_2 != 0);
    var_s2_2 = (s8 *)0x80151348;
    var_s0 = room_get_draw_order_list(*(s16 *)0x800EE2E2, -0x1001);
    var_v1_3 = (u16) *var_s0;
    if (*var_s0 >= 0) {
        do {
            temp_s1 = ((s16) var_v1_3 * 0x68) + 0x801575A0;
            if (*var_s2_2 == 0) {
                var_v1_4 = temp_s1->unk60;
                if (var_v1_4 != NULL) {
                    do {
                        var_v1_4->unk4 = (s32) (var_v1_4->unk4 | 0x1000);
                        var_v1_4 = var_v1_4->unk20;
                    } while (var_v1_4 != NULL);
                }
            }
            if (!(temp_s1->unk40 & 0x400000)) {
                split_800350a8(temp_s1, 0);
            }
            var_s0 += 2;
            var_v1_3 = (u16) *var_s0;
            var_s2_2 += 1;
        } while (*var_s0 >= 0);
    }
}

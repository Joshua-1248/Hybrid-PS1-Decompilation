/* Unverified M2C draft; not matching C. */
void ecd_render_geometry_8002d454(void *arg0, s8 arg1, s8 arg2, s8 arg3) {
    s16 sp0;
    s16 sp2;
    s16 sp4;
    s16 sp8;
    s16 spA;
    s16 spC;
    s16 sp10;
    s16 sp12;
    s16 sp14;
    s16 sp18;
    s16 sp1A;
    s16 sp1C;
    ? sp20;
    s32 sp40;
    ? *var_a0;
    s16 *var_v0_3;
    s16 *var_v0_4;
    s16 *var_v0_5;
    s16 *var_v0_6;
    s16 temp_a1;
    s16 temp_a2;
    s16 temp_a3;
    s16 temp_s0;
    s16 temp_s1;
    s16 temp_t9;
    s16 temp_v0;
    s16 temp_v1;
    s16 var_v0;
    s16 var_v0_2;
    s32 var_a2;
    s32 var_a2_2;
    s32 var_a2_3;
    s32 var_a2_4;
    s32 var_t1;
    u32 temp_a0;
    void *temp_v0_2;
    void *temp_v1_2;
    void *temp_v1_3;
    void *var_a1;

    if ((u32) *(u32 *)0x8009E888 < (u32) *(u32 *)0x8009E860) {
        var_v0 = arg0->unk1C;
        temp_v1 = arg0->unk14;
        temp_a2 = arg0->unk18;
        temp_a1 = arg0->unk16;
        var_t1 = 0;
        if (var_v0 < 0) {
            var_v0 = 2;
        }
        temp_s1 = temp_v1 - var_v0;
        temp_s0 = temp_v1 + var_v0;
        temp_a3 = temp_a1 - var_v0;
        temp_t9 = temp_a1 + var_v0;
        var_v0_2 = arg0->unk56;
        sp1A = temp_a2;
        sp12 = temp_a2;
        if (var_v0_2 < 0) {
            var_v0_2 = 0 - var_v0_2;
        }
        temp_v0 = temp_a2 - var_v0_2;
        spA = temp_v0;
        sp2 = temp_v0;
loop_6:
        var_a2 = 3;
        if (var_t1 != 1) {
            if (var_t1 < 2) {
                var_v0_3 = &sp18;
                if (var_t1 != 0) {
                    var_a2_2 = 0;
                } else {
                    do {
                        var_v0_3->unk4 = temp_a3;
                        var_v0_3->unk-4 = temp_a3;
                        var_a2 -= 2;
                        var_v0_3 -= 0x10;
                    } while (var_a2 >= 0);
                    sp18 = temp_s1;
                    goto block_21;
                }
            } else {
                var_a2_3 = 3;
                if (var_t1 != 2) {
                    var_v0_4 = &sp18;
                    if (var_t1 != 3) {
                        var_a2_2 = 0;
                    } else {
                        do {
                            var_v0_4->unk0 = temp_s0;
                            var_v0_4->unk-8 = temp_s0;
                            var_a2_3 -= 2;
                            var_v0_4 -= 0x10;
                        } while (var_a2_3 >= 0);
                        sp1C = temp_a3;
                        goto block_24;
                    }
                } else {
                    var_v0_5 = &sp18;
                    do {
                        var_v0_5->unk4 = temp_t9;
                        var_v0_5->unk-4 = temp_t9;
                        var_a2_3 -= 2;
                        var_v0_5 -= 0x10;
                    } while (var_a2_3 >= 0);
                    sp18 = temp_s1;
block_21:
                    sp0 = temp_s1;
                    sp10 = temp_s0;
                    sp8 = temp_s0;
                    goto block_25;
                }
            }
        } else {
            var_v0_6 = &sp18;
            do {
                var_v0_6->unk0 = temp_s1;
                var_v0_6->unk-8 = temp_s1;
                var_a2 -= 2;
                var_v0_6 -= 0x10;
            } while (var_a2 >= 0);
            sp1C = temp_a3;
block_24:
            sp4 = temp_a3;
            sp14 = temp_t9;
            spC = temp_t9;
block_25:
            var_a2_2 = 0;
        }
        var_a0 = &sp20;
        var_a1 = sp;
loop_27:
        var_a0->unk0 = (s16) (var_a1->unk0 - *(u16 *)0x8009E8C4);
        var_a0->unk2 = (s16) (var_a1->unk2 - *(u16 *)0x8009E8C6);
        var_a0->unk4 = (s16) (var_a1->unk4 - *(u16 *)0x8009E8CA);
        M2C_ERROR(/* unknown instruction: lwc2 $0, ($a0) */);
        M2C_ERROR(/* unknown instruction: lwc2 $1, 0x4($a0) */);
        M2C_ERROR(/* unknown instruction: swc2 $14, ($a0) */);
        sp40 = M2C_ERROR(/* unknown instruction: cfc2 $t4, $31 */);
        var_a0 += 8;
        if (!(sp40 & 0x40000)) {
            var_a2_2 += 1;
            var_a1 += 8;
            if (var_a2_2 >= 4) {
                var_a2_4 = 0;
                do {
                    temp_a0 = *(void *)0x8009E888;
                    temp_v1_2 = &sp20 + (var_a2_4 * 8);
                    *(void *)0x8009E888 = (u32) (temp_a0 + 0x10);
                    temp_a0->unk3 = 3;
                    temp_a0->unk7 = 0x40;
                    temp_a0->unk8 = (u16) temp_v1_2->unk0;
                    var_a2_4 += 1;
                    temp_a0->unkA = (u16) temp_v1_2->unk2;
                    temp_v0_2 = &sp20 + ((var_a2_4 & 3) * 8);
                    temp_a0->unkC = (u16) temp_v0_2->unk0;
                    temp_a0->unk4 = arg1;
                    temp_a0->unk5 = arg2;
                    temp_a0->unk6 = arg3;
                    temp_v1_3 = *(void **)0x8009E78C;
                    temp_a0->unkE = (u16) temp_v0_2->unk2;
                    temp_a0->unk0 = (s32) ((temp_a0->unk0 & 0xFF000000) | (temp_v1_3->unk80 & 0xFFFFFF));
                    temp_v1_3->unk80 = (s32) ((temp_v1_3->unk80 & 0xFF000000) | (temp_a0 & 0xFFFFFF));
                } while (var_a2_4 < 4);
                var_t1 += 1;
                if (var_t1 < 4) {
                    goto loop_6;
                }
            } else {
                goto loop_27;
            }
        }
    }
}

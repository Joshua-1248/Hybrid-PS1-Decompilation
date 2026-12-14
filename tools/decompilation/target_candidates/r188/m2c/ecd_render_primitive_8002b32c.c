/* Unverified M2C draft; not matching C. */
? SetDrawMode(u32, ?, ?, ?, s32);                   /* extern */

void ecd_render_primitive_8002b32c(void *arg0, void *arg1) {
    s16 sp18;
    s16 sp1A;
    s16 sp1C;
    s32 sp20;
    s32 sp24;
    s32 sp28;
    s32 sp30;
    s32 sp38;
    s16 sp40;
    s16 temp_a1_2;
    s16 temp_a1_4;
    s16 temp_a2;
    s16 temp_a2_3;
    s16 temp_a3;
    s16 temp_s6;
    s16 temp_t0;
    s16 temp_v0_2;
    s16 temp_v1_2;
    s16 var_s4;
    s16 var_t5;
    s32 temp_lo;
    s32 temp_lo_2;
    s32 temp_t1;
    s32 temp_t1_2;
    s32 temp_t1_3;
    s32 temp_t5;
    s32 temp_t6;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_s5;
    u32 temp_a0;
    u32 temp_a0_2;
    u32 temp_s0;
    u32 temp_s0_2;
    u32 temp_t3;
    u32 temp_t3_2;
    void *temp_a0_3;
    void *temp_a0_4;
    void *temp_a1;
    void *temp_a1_3;
    void *temp_a1_5;
    void *temp_a2_2;

    if ((u32) *(u32 *)0x8009E888 < (u32) *(u32 *)0x8009E860) {
        sp30 = arg1->unk8 << 8;
        sp28 = (s32) arg1->unk2;
        temp_s6 = arg1->unk4;
        sp38 = (s32) arg1->unkA;
        if (arg1->unk0 & 0x2000) {
            var_s4 = (arg0->unk44 * 0x3D) & 0xFFF;
        } else {
            var_s4 = arg1->unkC;
        }
        sp18 = arg0->unk14 - *(u16 *)0x8009E8C4;
        sp1C = arg0->unk16 - *(u16 *)0x8009E8CA;
        sp1A = arg0->unk18 - *(u16 *)0x8009E8C6;
        M2C_ERROR(/* unknown instruction: lwc2 $0, ($a0) */);
        M2C_ERROR(/* unknown instruction: lwc2 $1, 0x4($a0) */);
        sp20 = M2C_ERROR(/* unknown instruction: cfc2 $t4, $31 */);
        if (!(sp20 & 0x40000)) {
            M2C_ERROR(/* unknown instruction: swc2 $14, ($a0) */);
            M2C_ERROR(/* unknown instruction: swc2 $19, ($v0) */);
            if (sp24 > 0) {
                temp_lo = (s32) (arg1->unk6 * 0xA0) / sp24;
                if (temp_lo < 0xA1) {
                    temp_s0 = *(void *)0x8009E888;
                    *(void *)0x8009E888 = (u32) (temp_s0 + 0xC);
                    SetDrawMode(temp_s0, 1, 1, 0, 0);
                    var_t5 = var_s4;
                    temp_t1 = temp_s6 * 4;
                    temp_a1 = *(void **)0x8009E78C;
                    temp_a0 = *(void *)0x8009E888;
                    temp_s0->unk0 = (s32) ((temp_s0->unk0 & 0xFF000000) | (temp_a1->unk7C & 0xFFFFFF));
                    *(void *)0x8009E888 = (u32) (temp_a0 + 0x28);
                    temp_a1->unk7C = (s32) ((temp_a1->unk7C & 0xFF000000) | (temp_s0 & 0xFFFFFF));
                    temp_v1 = temp_lo >> 1;
                    temp_a2 = sp18 - temp_v1;
                    temp_a0->unk3 = 9;
                    temp_v0 = (s32) (temp_lo << 8) >> 9;
                    temp_a1_2 = sp1A - temp_v0;
                    temp_v1_2 = sp18 + temp_v1;
                    temp_v0_2 = sp1A + temp_v0;
                    temp_a0->unk8 = temp_a2;
                    temp_a0->unk18 = temp_a2;
                    temp_a0->unkA = temp_a1_2;
                    temp_a0->unk10 = temp_v1_2;
                    temp_a0->unk12 = temp_a1_2;
                    temp_a0->unk1A = temp_v0_2;
                    temp_a0->unk20 = temp_v1_2;
                    temp_a0->unk22 = temp_v0_2;
                    temp_a0->unk4 = (s32) *(0x80096C3C + temp_t1);
                    var_s5 = 0;
                    sp40 = sp1A;
                    temp_a0->unkC = (s8) *(u16 *)0x801031AE;
                    temp_a0->unkD = (s8) *(u16 *)0x801031B0;
                    temp_a0->unk14 = (s8) (((u8) *(u16 *)0x801031AE + *(u8 *)0x801031B2) - 1);
                    temp_a0->unk15 = (s8) *(void *)0x801031B0;
                    temp_a0->unk1C = (s8) *(u16 *)0x801031AE;
                    temp_a0->unk1D = (s8) (((u8) *(void *)0x801031B0 + *(u8 *)0x801031B4) - 1);
                    temp_a0->unk24 = (s8) (((u8) *(u16 *)0x801031AE + *(void *)0x801031B2) - 1);
                    temp_a0->unk7 = 0x2E;
                    temp_a0->unk25 = (s8) (((u8) *(void *)0x801031B0 + *(void *)0x801031B4) - 1);
                    temp_a2_2 = *(void *)0x8009E78C;
                    temp_a0->unk16 = (s16) ((*(u16 *)0x801031AC & 0xFF9F) | 0x20);
                    temp_lo_2 = 0x1000 / sp28;
                    temp_a0->unkE = (u16) *(u16 *)0x801031AA;
                    temp_t6 = (s32) (sp30 * temp_lo) >> 0x10;
                    temp_a0->unk0 = (s32) ((temp_a0->unk0 & 0xFF000000) | (temp_a2_2->unk7C & 0xFFFFFF));
                    temp_a2_2->unk7C = (s32) ((temp_a2_2->unk7C & 0xFF000000) | (temp_a0 & 0xFFFFFF));
                    do {
                        temp_t5 = var_t5 & 0xFFF;
                        temp_a0_2 = *(void *)0x8009E888;
                        temp_t1_2 = (temp_t5 + sp38) & 0xFFF;
                        *(void *)0x8009E888 = (u32) (temp_a0_2 + 0x14);
                        temp_a0_2->unk3 = 4;
                        temp_a0_2->unk4 = (s32) *(0x80096C3C + temp_t1);
                        temp_a0_2->unk7 = 0x52;
                        temp_a0_2->unk8 = sp18;
                        temp_a0_2->unkA = sp1A;
                        temp_a0_2->unkC = (s32) *(0x80096C64 + temp_t1);
                        temp_t3 = *(void *)0x8009E888;
                        temp_a1_3 = *(void *)0x8009E78C;
                        temp_t0 = sp18 + ((s32) (temp_t6 * *(0x8008F91C + (temp_t1_2 * 4))) >> 0x10);
                        temp_a3 = sp1A + ((s32) (temp_t6 * *(0x8008F91C + (((0x400 - temp_t1_2) & 0xFFF) * 4))) >> 0x10);
                        temp_a0_2->unk10 = temp_t0;
                        temp_a0_2->unk12 = temp_a3;
                        *(void *)0x8009E888 = (u32) (temp_t3 + 0x1C);
                        temp_a0_2->unk0 = (s32) ((temp_a0_2->unk0 & 0xFF000000) | (temp_a1_3->unk7C & 0xFFFFFF));
                        temp_a1_3->unk7C = (s32) ((temp_a1_3->unk7C & 0xFF000000) | (temp_a0_2 & 0xFFFFFF));
                        temp_t3->unk3 = 6;
                        temp_t3->unk4 = (s32) *(0x80096C3C + temp_t1);
                        temp_t3->unkC = (s32) *(0x80096C50 + temp_t1);
                        temp_t3->unk7 = 0x32;
                        temp_t3->unk8 = sp18;
                        temp_t3->unk14 = (s32) *(0x80096C64 + temp_t1);
                        temp_t1_3 = (temp_t5 - sp38) & 0xFFF;
                        temp_t3->unkA = (s16) (u16) sp40;
                        temp_a0_3 = *(void *)0x8009E78C;
                        temp_t3->unk18 = temp_t0;
                        temp_t3->unk1A = temp_a3;
                        temp_a2_3 = sp18 + ((s32) (temp_lo * *(0x8008F91C + (temp_t5 * 4))) >> 0x10);
                        temp_t3->unk10 = temp_a2_3;
                        temp_a1_4 = sp1A + ((s32) (temp_lo * *(0x8008F91C + (((0x400 - temp_t5) & 0xFFF) * 4))) >> 0x10);
                        temp_t3->unk12 = temp_a1_4;
                        temp_t3->unk0 = (s32) ((temp_t3->unk0 & 0xFF000000) | (temp_a0_3->unk7C & 0xFFFFFF));
                        temp_t3_2 = *(void *)0x8009E888;
                        temp_a0_3->unk7C = (s32) ((temp_a0_3->unk7C & 0xFF000000) | (temp_t3 & 0xFFFFFF));
                        *(void *)0x8009E888 = (u32) (temp_t3_2 + 0x1C);
                        temp_t3_2->unk3 = 6;
                        temp_t3_2->unk4 = (s32) *(0x80096C3C + temp_t1);
                        var_s5 += temp_lo_2;
                        temp_t3_2->unkC = (s32) *(0x80096C50 + temp_t1);
                        temp_t3_2->unk7 = 0x32;
                        temp_t3_2->unk8 = sp18;
                        var_t5 = temp_t5 + temp_lo_2;
                        temp_t3_2->unk10 = temp_a2_3;
                        temp_t3_2->unk12 = temp_a1_4;
                        temp_t3_2->unkA = (s16) (u16) sp40;
                        temp_t3_2->unk14 = (s32) *(0x80096C64 + temp_t1);
                        temp_a0_4 = *(void *)0x8009E78C;
                        temp_t3_2->unk18 = (s16) (sp18 + ((s32) (temp_t6 * *(0x8008F91C + (temp_t1_3 * 4))) >> 0x10));
                        temp_t3_2->unk1A = (s16) (sp1A + ((s32) (temp_t6 * *(0x8008F91C + (((0x400 - temp_t1_3) & 0xFFF) * 4))) >> 0x10));
                        temp_t3_2->unk0 = (s32) ((temp_t3_2->unk0 & 0xFF000000) | (temp_a0_4->unk7C & 0xFFFFFF));
                        temp_a0_4->unk7C = (s32) ((temp_a0_4->unk7C & 0xFF000000) | (temp_t3_2 & 0xFFFFFF));
                    } while (var_s5 < 0x1000);
                    temp_s0_2 = *(void *)0x8009E888;
                    *(void *)0x8009E888 = (u32) (temp_s0_2 + 0xC);
                    SetDrawMode(temp_s0_2, 1, 1, 0x20, 0);
                    temp_a1_5 = *(void *)0x8009E78C;
                    temp_s0_2->unk0 = (s32) ((temp_s0_2->unk0 & 0xFF000000) | (temp_a1_5->unk7C & 0xFFFFFF));
                    temp_a1_5->unk7C = (s32) ((temp_a1_5->unk7C & 0xFF000000) | (temp_s0_2 & 0xFFFFFF));
                }
            }
        }
    }
}

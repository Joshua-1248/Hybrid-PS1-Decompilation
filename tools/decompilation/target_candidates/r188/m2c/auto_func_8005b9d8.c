/* Unverified M2C draft; not matching C. */
? SetDrawMode(u32, ?, ?, s16, s32);                 /* extern */
? auto_func_80044acc(s16, ?, s16, ?, s32, s32, s32, s32); /* extern */
? auto_func_80045ed0();                             /* extern */
? auto_leaf_80045064(?, ?, ?);                      /* extern */
? auto_unusual_80045fc0(s32 *, ?);                  /* extern */
? xbuild_80044e74(s32, ?);                          /* extern */
? xbuild_80044fa8(s32);                             /* extern */

void auto_func_8005b9d8(s32 arg1) {
    s32 sp20;
    ? var_a3;
    s16 temp_v0;
    s32 temp_s4;
    u16 temp_v1;
    u32 temp_a0_3;
    u32 temp_a1;
    u32 temp_s0;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_a2;

    temp_a1 = *(u32 *)0x8009E888;
    if (temp_a1 < (u32) *(u32 *)0x8009E860) {
        temp_s4 = ((*(s32 *)0x8009D204 * 4) + 0x800A0000)->unk-2D48;
        if (arg1 != 0) {
            if (*(s32 *)0x800ED114 & 0x100) {
                if ((*(void **)0x8009E78C)->unk98 == 0x140) {
                    *(void *)0x8009E888 = (u32) (temp_a1 + 0x14);
                    temp_a1->unk3 = 4;
                    temp_a1->unk7 = 0x65;
                    temp_a1->unk8 = 0xA8;
                    temp_a1->unkA = 0x1A;
                    temp_a1->unk10 = (u16) saved_reg_gp->unk1608;
                    temp_a1->unk12 = (u16) saved_reg_gp->unk160C;
                    temp_a1->unkC = (s8) saved_reg_gp->unk1600;
                    temp_a1->unkD = (s8) saved_reg_gp->unk1604;
                    temp_a1->unkE = (u16) saved_reg_gp->unk15F8;
                    temp_a0 = *(void *)0x8009E78C;
                    temp_a1->unk0 = (s32) ((temp_a1->unk0 & 0xFF000000) | (temp_a0->unk80 & 0xFFFFFF));
                    temp_a0->unk80 = (s32) ((temp_a0->unk80 & 0xFF000000) | (temp_a1 & 0xFFFFFF));
                    temp_s0 = *(void *)0x8009E888;
                    *(void *)0x8009E888 = (u32) (temp_s0 + 0xC);
                    SetDrawMode(temp_s0, 0, 1, saved_reg_gp->unk15FC, 0);
                    temp_a0_2 = *(void *)0x8009E78C;
                    temp_s0->unk0 = (s32) ((temp_s0->unk0 & 0xFF000000) | (temp_a0_2->unk80 & 0xFFFFFF));
                    temp_a0_2->unk80 = (s32) ((temp_a0_2->unk80 & 0xFF000000) | (temp_s0 & 0xFFFFFF));
                } else {
                    temp_a0_3 = *(void *)0x8009E888;
                    *(void *)0x8009E888 = (u32) (temp_a0_3 + 0x28);
                    temp_a0_3->unk3 = 9;
                    temp_a0_3->unk7 = 0x2D;
                    temp_a0_3->unk8 = 0x150;
                    temp_a0_3->unkA = 0x1A;
                    temp_v1 = (saved_reg_gp->unk1608 * 2) + 0x150;
                    temp_a0_3->unk10 = temp_v1;
                    temp_a0_3->unk12 = 0x1AU;
                    temp_a0_3->unk18 = 0x150;
                    temp_v0 = saved_reg_gp->unk160C + 0x1A;
                    temp_a0_3->unk1A = temp_v0;
                    temp_a0_3->unk20 = temp_v1;
                    temp_a0_3->unk22 = temp_v0;
                    temp_a0_3->unkC = (s8) saved_reg_gp->unk1600;
                    temp_a0_3->unkD = (s8) saved_reg_gp->unk1604;
                    temp_a0_3->unk14 = (s8) ((u8) saved_reg_gp->unk1600 + ((u8) saved_reg_gp->unk1608 - 1));
                    temp_a0_3->unk15 = (s8) saved_reg_gp->unk1604;
                    temp_a0_3->unk1C = (s8) saved_reg_gp->unk1600;
                    temp_a0_3->unk1D = (s8) ((u8) saved_reg_gp->unk1604 + (u8) saved_reg_gp->unk160C);
                    temp_a0_3->unk24 = (s8) ((u8) saved_reg_gp->unk1600 + ((u8) saved_reg_gp->unk1608 - 1));
                    temp_a0_3->unk25 = (s8) ((u8) saved_reg_gp->unk1604 + (u8) saved_reg_gp->unk160C);
                    temp_a0_3->unkE = (u16) saved_reg_gp->unk15F8;
                    temp_a0_3->unk16 = (u16) saved_reg_gp->unk15FC;
                    temp_a2 = *(void *)0x8009E78C;
                    temp_a0_3->unk0 = (s32) ((temp_a0_3->unk0 & 0xFF000000) | (temp_a2->unk80 & 0xFFFFFF));
                    temp_a2->unk80 = (s32) ((temp_a2->unk80 & 0xFF000000) | (temp_a0_3 & 0xFFFFFF));
                }
            }
            if ((arg1 != 0) && (0 != 0)) {
                xbuild_80044fa8(temp_s4);
                auto_leaf_80045064(0x40, 0x80, 0xA0);
                auto_unusual_80045fc0(&sp20, 0);
                xbuild_80044e74(((*(void *)0x8009E78C)->unk98 - sp20) - 0x18, 0x48);
                auto_func_80045ed0();
                var_a3 = 0x10;
                if (*(s32 *)0x8009E738 != 0) {
                    var_a3 = 0x14;
                }
                auto_func_80044acc((s16) (((*(void *)0x8009E78C)->unk98 - sp20) - 0x1E), 0x45, (s16) (sp20 + 0xC), var_a3, 0x20, 0x20, 0x20, 0);
            }
        }
    }
}

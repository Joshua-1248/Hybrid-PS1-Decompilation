/* Unverified M2C draft; not matching C. */
? auto_func_80068330(s16, s16);                     /* extern */
? auto_func_800692e4(?, ?, ?, ?, s32, s32, s32, s32, s32, s32); /* extern */
? auto_trap_80060e74(?, u16 *, s16, s32, s32, s32, s32); /* extern */

void auto_func_80024340(void) {
    u16 sp28;
    s16 sp2A;
    u16 sp2C;
    s16 temp_a1;
    s16 temp_v0;
    s16 temp_v0_2;
    s16 temp_v0_3;
    s16 temp_v0_4;
    s32 temp_a0;
    s32 temp_a3;
    s32 temp_t1;
    s32 var_v0;
    u16 temp_v1;
    u8 temp_v0_5;
    u8 temp_v1_2;
    void *temp_v0_6;

    temp_v0 = saved_reg_gp->unk1730;
    if (temp_v0 != 0) {
        temp_v0_2 = temp_v0 - 8;
        saved_reg_gp->unk1730 = temp_v0_2;
        if (temp_v0_2 & 0x8000) {
            saved_reg_gp->unk1730 = 0;
        }
    }
    temp_a1 = saved_reg_gp->unk14E4;
    if (temp_a1 != 0) {
        temp_a3 = *(s32 *)0x80156DBC;
        temp_v1 = saved_reg_gp->unk14E0 + 1;
        saved_reg_gp->unk14E0 = temp_v1;
        temp_a0 = (temp_a3 << 6) + 0x80089C94;
        temp_v0_3 = temp_a1 + 2;
        if ((s32) (temp_a0 + temp_a1)->unk1 < (s16) temp_v1) {
            saved_reg_gp->unk14E4 = temp_v0_3;
            saved_reg_gp->unk14E0 = 0U;
            temp_v1_2 = *(temp_a0 + temp_v0_3);
            switch (temp_v1_2) {                    /* irregular */
            case 0xFD:
                saved_reg_gp->unk14E4 = 0;
                saved_reg_gp->unk1730 = 0;
                break;
            case 0xFE:
                saved_reg_gp->unk14E4 = 0;
                if (temp_a3 >= 4) {
                    auto_func_800692e4(0x8009D364, 0, 3, 0, 0, 0, 0, 0, 0x100, 0x100);
                }
                var_v0 = (s32) ((saved_reg_gp->unk1704 - 2) << 0x10) >> 0x12;
block_16:
                saved_reg_gp->unk1704 = (u16) var_v0;
                if (var_v0 >= 0xA) {
                    saved_reg_gp->unk1704 = 9U;
                }
                temp_v0_4 = (s16) saved_reg_gp->unk1704;
                saved_reg_gp->unk1730 = (s16) (temp_v0_4 * 0x300);
                saved_reg_gp->unk17A2 = (s16) (((s32) (temp_v0_4 * 0x03000000) >> 0x16) + 0x14);
                break;
            case 0xFF:
                saved_reg_gp->unk14E4 = 0;
                var_v0 = ((s32) (saved_reg_gp->unk1704 << 0x10) >> 0x12) + 1;
                goto block_16;
            }
            temp_t1 = *(void *)0x80156DBC;
            temp_v0_5 = *((temp_t1 << 6) + 0x80089C94 + saved_reg_gp->unk14E4);
            saved_reg_gp->unk18EC = (s16) temp_v0_5;
            if (temp_v0_5 == 0xDC) {
                sp2A = *(u16 *)0x8009E8C6 + 0x20;
                sp28 = *(u16 *)0x800EE2E4;
                sp2C = *(u16 *)0x800EE2E6;
                auto_trap_80060e74(0x800EE2D0, &sp28, *(s16 *)0x800EE2EE, *(void *)0x80156DBC, (s32) ((temp_t1 * 0x2C) + 0x80090000)->unk-6974, 1, 0);
                temp_v0_6 = (*(void *)0x80156DBC * 0x2C) + 0x8008968C;
                auto_func_80068330(temp_v0_6->unk20, temp_v0_6->unk26);
            }
        }
    } else {
        saved_reg_gp->unk1704 = (u16) ((s32) ((u16) saved_reg_gp->unk1730 << 0x10) >> 0x1A);
    }
    saved_reg_gp->unk18EC = (s16) *((*(void *)0x80156DBC << 6) + 0x80089C94 + saved_reg_gp->unk14E4);
}

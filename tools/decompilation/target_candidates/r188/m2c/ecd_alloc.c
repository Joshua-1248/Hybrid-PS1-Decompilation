/* Unverified M2C draft; not matching C. */
s16 auto_func_80054590(void *);                     /* extern */
? ecd_free(s16, s16, u16, s16);                     /* extern */
? ecd_init_by_type(void *);                         /* extern */
s16 iq_alloc_slot(?);                               /* extern */
? libapi_printf(?, s16, u16, s16);                  /* extern */
? xbuild_8002104c(void *, void *, void *);          /* extern */

void *ecd_alloc(s16 arg0, s16 arg1, u16 arg2, s16 arg3, u16 arg4, u16 arg5, u8 arg6, u16 arg7) {
    u8 sp10;
    s16 temp_s3;
    s16 temp_v0_6;
    s16 temp_v1;
    s16 var_a1;
    s16 var_a1_3;
    s16 var_a3;
    s16 var_v0_4;
    s16 var_v0_5;
    s16 var_v1_2;
    s32 temp_a0;
    s32 temp_s2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_7;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 var_a1_2;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v1;
    u16 *temp_v0_8;
    u16 temp_s7;
    u16 var_a2;
    void *temp_a1;
    void *temp_a2;
    void *temp_s0;
    void *temp_s1;
    void *temp_v1_4;
    void *var_a0;
    void *var_a0_2;
    void *var_s0;
    void *var_v0;

    var_a2 = arg2;
    var_a3 = arg3;
    temp_s7 = var_a2;
    temp_s3 = var_a3;
    sp10 = arg6;
    var_v0_2 = arg7 << 0x10;
loop_1:
    var_a1 = -1;
    if (var_v0_2 < 0) {
        var_v0_3 = 1;
        if (saved_reg_gp->unk1574 != 0) {
            var_a3 = 0x800A09C0;
            var_a2 = 0x800EE2D0;
loop_4:
            temp_a0 = saved_reg_gp->unk1574 - 1;
            temp_v1 = *(0x800A09C0 + (temp_a0 * 2));
            saved_reg_gp->unk1574 = temp_a0;
            temp_v0 = ((temp_v1 * 0x7C) + 0x800EE2D0)->unk4;
            var_a1 = temp_v1;
            if (temp_v0 != 0) {
                if (temp_a0 != 0) {
                    goto loop_4;
                }
            }
            var_v0_3 = temp_v0 != 0;
        }
        if (var_v0_3 != 0) {
            var_a2 = ((arg0 * 0x24) + 0x80080000)->unk7902;
            var_a0 = (void *)0x800EE2D0;
            var_a1_2 = 0xEA;
            var_s0 = (void *)0x800EE2D0;
            do {
                temp_v0_2 = var_a1_2 - 1;
                if (var_s0->unk46 < var_a0->unk46) {
                    var_a0 = var_s0;
                }
                var_a1_2 = temp_v0_2;
                var_s0 += 0x7C;
            } while ((temp_v0_2 << 0x10) != 0);
            var_v0 = NULL;
            if (var_a0->unk46 < (s16) var_a2) {
                var_a1 = (s16) ((u32) (0 - ((var_a0 - 0x800EE2D0) * 0x42108421)) >> 2);
                goto block_15;
            }
        } else {
            goto block_15;
        }
    } else {
        var_a1 = (s16) arg7;
block_15:
        if (((var_a1 << 0x10) == 0) && (arg0 != 0)) {
            libapi_printf(0x80011E00, var_a1, var_a2, var_a3);
            saved_reg_gp->unk1574 = 0;
            var_a1_3 = 1;
            var_a3 = 0xFF;
            var_a2 = 0x800A09C0;
            var_a0_2 = (void *)0x800EE34C;
            do {
                if ((var_a0_2->unk4 == 0) || (var_a0_2->unk1A == 0xFF)) {
                    temp_v1_2 = saved_reg_gp->unk1574;
                    *(0x800A09C0 + (temp_v1_2 * 2)) = var_a1_3;
                    saved_reg_gp->unk1574 = (s32) (temp_v1_2 + 1);
                }
                var_a1_3 += 1;
                var_a0_2 += 0x7C;
            } while (var_a1_3 < 0xEA);
            var_v0_2 = arg7 << 0x10;
            goto loop_1;
        }
        temp_s0 = (var_a1 * 0x7C) + 0x800EE2D0;
        var_v1 = arg4 << 0x10;
        if (temp_s0->unk4 != 0) {
            ecd_free(var_a1, var_a1, var_a2, var_a3);
            var_v1 = arg4 << 0x10;
        }
        temp_a2 = ((var_v1 >> 0x10) * 0x68) + 0x801575A0;
        temp_s0->unk20 = (void *) temp_a2->unk60;
        temp_v0_3 = arg0 * 0x24;
        temp_a1 = temp_v0_3 + 0x800878F4;
        temp_a2->unk60 = temp_s0;
        temp_s0->unk24 = temp_s0;
        temp_s0->unk78 = 0;
        temp_s0->unk1A = arg0;
        temp_s2 = *(0x800878F4 + temp_v0_3) | 0x80000000;
        temp_s0->unk4 = temp_s2;
        temp_s0->unk5E = -1;
        temp_v0_4 = arg1 << 0x10;
        temp_s0->unk38 = temp_v0_4;
        temp_s0->unk2C = temp_v0_4;
        temp_v0_5 = temp_s7 << 0x10;
        temp_s0->unk12 = arg4;
        temp_s0->unk14 = arg1;
        temp_s0->unk16 = temp_s7;
        temp_s0->unk3C = temp_v0_5;
        temp_s0->unk30 = temp_v0_5;
        temp_s0->unk46 = (u16) temp_a1->unkE;
        temp_s0->unk1C = (u16) temp_a1->unk1C;
        temp_s0->unk58 = (u16) (((s16) temp_s0->unk12 * 0x68) + 0x801575A0)->unk20;
        temp_s0->unk5A = (u16) (((s16) temp_s0->unk12 * 0x68) + 0x801575A0)->unk22;
        temp_s0->unk54 = (u16) temp_a1->unk18;
        var_v0_4 = temp_a1->unk1A;
        if (var_v0_4 < 0) {
            var_v0_4 = 0 - var_v0_4;
        }
        temp_s0->unk56 = var_v0_4;
        if ((s16) arg7 == -1) {
            temp_v0_6 = temp_a2->unk20 + temp_s3;
            temp_s0->unk18 = temp_v0_6;
            var_v1_2 = temp_s0->unk18;
            temp_s0->unk58 = (u16) temp_v0_6;
            goto block_34;
        }
        temp_v0_7 = temp_s3 << 0x10;
        if ((s16) arg7 == -2) {
            temp_s0->unk18 = temp_s3;
            temp_s0->unk40 = temp_v0_7;
            temp_s0->unk34 = temp_v0_7;
        } else {
            var_v0_5 = temp_a1->unk1A;
            if (var_v0_5 < 0) {
                var_v0_5 = 0 - var_v0_5;
            }
            var_v1_2 = temp_a2->unk22 + var_v0_5 + (temp_s3 + 1);
            temp_s0->unk18 = var_v1_2;
block_34:
            temp_v1_3 = var_v1_2 << 0x10;
            temp_s0->unk40 = temp_v1_3;
            temp_s0->unk34 = temp_v1_3;
        }
        temp_v1_4 = (arg0 * 0x24) + 0x800878F4;
        temp_s0->unk1E = arg5;
        temp_v0_8 = temp_v1_4->unk8;
        temp_s0->unk28 = temp_v0_8;
        temp_s0->unkC = temp_v0_8;
        if (temp_v0_8 == NULL) {
            temp_s0->unk4C = (u16) temp_v1_4->unkC;
        } else {
            temp_s0->unk4C = (u16) *temp_v0_8;
        }
        temp_s0->unk10 = (u16) temp_s0->unkC->unk2;
        temp_s1 = (arg0 * 0x24) + 0x800878F4;
        temp_s0->unk8 = (s32) temp_s1->unk4;
        if (temp_s2 & 2) {
            temp_s0->unk52 = arg5;
            temp_s0->unk50 = (u16) temp_s1->unk14;
            temp_s0->unk4E = (u16) temp_s1->unk16;
            xbuild_8002104c(temp_s0, temp_a1, temp_a2);
        }
        var_v0 = temp_s0;
        if (temp_s2 & 8) {
            temp_s0->unk48 = (u16) temp_s1->unk12;
            temp_s0->unk60 = -1;
            temp_s0->unk44 = 1;
            temp_s0->unk64 = 0x800EE2D0;
            temp_s0->unk5C = -1;
            temp_s0->unk62 = 0;
            temp_s0->unk77 = 0;
            temp_s0->unk76 = 0;
            temp_s0->unk6A = 0;
            temp_s0->unk68 = 0;
            temp_s0->unk70 = -1;
            temp_s0->unk61 = sp10;
            temp_s0->unk4A = (u16) temp_s1->unk10;
            if (temp_s2 & 0x200000) {
                temp_s0->unk5E = iq_alloc_slot(-1);
                if (sp10 & 2) {
                    temp_s0->unk70 = auto_func_80054590(temp_s0);
                }
            } else {
                temp_s0->unk5E = -1;
            }
            ecd_init_by_type(temp_s0);
            var_v0 = temp_s0;
        }
    }
    return var_v0;
}

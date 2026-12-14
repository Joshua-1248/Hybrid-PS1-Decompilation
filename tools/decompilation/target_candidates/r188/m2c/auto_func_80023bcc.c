/* Unverified M2C draft; not matching C. */
? auto_switch_8006b550();                           /* extern */
? split_8003308c(s16);                              /* extern */

void auto_func_80023bcc(void) {
    s16 *var_t1;
    s16 *var_t2;
    s16 temp_a0;
    s16 temp_a0_5;
    s16 temp_v0;
    s16 var_a2_2;
    s32 temp_a0_2;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_t0;
    s32 var_t3;
    s32 var_t3_2;
    s32 var_v0;
    s8 temp_a0_3;
    s8 temp_a1;
    s8 var_a2;
    void *temp_a0_4;
    void *temp_v0_3;
    void *var_a1;
    void *var_a1_2;

    auto_switch_8006b550();
    split_8003308c(*(s16 *)0x800DBED2);
    *(s32 *)0x80156E50 = -1;
    *(s32 *)0x80156E88 = -1;
    *(s32 *)0x80156ED0 = 0x100;
    *(s32 *)0x80156E40 = 0;
    *(s32 *)0x80156E48 = 0;
    *(s32 *)0x80156E4C = 0;
    *(s32 *)0x80156E54 = 0;
    *(s32 *)0x80156E44 = 0;
    *(s32 *)0x80156E58 = 0;
    *(s32 *)0x80156E5C = 0;
    *(s32 *)0x80156E60 = 0;
    *(s32 *)0x80156E64 = 0;
    *(s32 *)0x80156E68 = 0;
    *(s32 *)0x80156E6C = 0;
    *(s32 *)0x80156E70 = 0;
    *(s32 *)0x80156E74 = 0;
    *(s32 *)0x80156E78 = 0;
    *(s32 *)0x80156E7C = 0;
    *(s32 *)0x80156E8C = 0;
    *(s32 *)0x80156E90 = 0;
    *(s32 *)0x80156E98 = 0;
    *(s32 *)0x80156E84 = 0;
    *(s32 *)0x80156E80 = 0;
    *(s32 *)0x80156EA8 = 0;
    *(s32 *)0x80156E9C = 0;
    *(s32 *)0x80156DC0 = 0;
    *(s32 *)0x80156ECC = 0;
    *(s32 *)0x80156ED4 = 0;
    *(s32 *)0x80156EA4 = 0;
    *(s32 *)0x80156EC8 = 0;
    *(s32 *)0x80156ED8 = 0;
    *(s32 *)0x80156EE8 = 0;
    var_t3 = 4;
    if (*(s16 *)0x8009E824 == 8) {
        *(void *)0x80156ED8 = 1;
        var_v0 = 0xF;
        if (*(s16 *)0x8009E764 == 0) {
            var_v0 = 0x14;
        }
        *(s32 *)0x80156EBC = var_v0;
        *(s32 *)0x80156EC0 = 0x3B;
        *(s32 *)0x80156EC4 = 0x3B;
        var_t3 = 4;
    }
    temp_a0 = *(s16 *)0x800EE2EE;
    saved_reg_gp->unk1758 = 8;
    *(s32 *)0x80156EE0 = 0;
    *(s32 *)0x80156EE4 = 0;
    *(s32 *)0x8009E90C = 0;
    *(s32 *)0x8009E91C = 0;
    saved_reg_gp->unk18AC = 0;
    saved_reg_gp->unk18A0 = 0;
    saved_reg_gp->unk1820 = 0;
    saved_reg_gp->unk1920 = 0;
    saved_reg_gp->unk1934 = 0;
    saved_reg_gp->unk170C = 0;
    saved_reg_gp->unk176C = 0;
    saved_reg_gp->unk187C = 0;
    saved_reg_gp->unk1824 = -1;
    saved_reg_gp->unk14E4 = 0;
    saved_reg_gp->unk14E0 = 0;
    saved_reg_gp->unk18B0 = 7;
    saved_reg_gp->unk17A2 = 1;
    *(s32 *)0x80156EAC = 0;
    *(s32 *)0x80156EB0 = 0;
    *(s32 *)0x80156EB4 = 0;
    *(s32 *)0x80156EB8 = 0;
    var_a1 = (void *)0x8008973C;
    saved_reg_gp->unk1850 = 0;
    saved_reg_gp->unk1730 = 0;
    saved_reg_gp->unk1704 = 0;
    saved_reg_gp->unk18EC = (s16) ((*(s32 *)0x80156DBC << 6) + 0x80090000)->unk-636C;
    temp_v1 = *(s32 *)0x800EE2FC + (((temp_a0 * 4) + 0x80090000)->unk-6E4 << 7);
    *(s32 *)0x80156EEC = temp_v1;
    *(s32 *)0x80156EF4 = temp_v1;
    temp_v1_2 = *(s32 *)0x800EE300 + (((((0x400 - temp_a0) & 0xFFF) * 4) + 0x80090000)->unk-6E4 << 7);
    *(s32 *)0x80156EF0 = temp_v1_2;
    *(s32 *)0x80156EF8 = temp_v1_2;
    *(s32 *)0x80156EFC = 0;
    do {
        if ((var_a1->unk12 != 0) && (var_a1->unkB > 0)) {
            temp_a0_2 = var_a1->unk10 * 2;
            *(0x800DB638 + temp_a0_2) = (u16) (*(0x800DB638 + temp_a0_2) + (s8) var_a1->unk9);
        }
        var_t3 += 1;
        var_a1 += 0x2C;
    } while (var_t3 < 0x18);
    var_t3_2 = 0;
    var_t2 = (s16 *)0x80089C0C;
    var_t1 = (s16 *)0x800DB638;
    do {
        if (*var_t2 < *var_t1) {
            var_t0 = 0x18;
            var_a1_2 = (void *)0x80089AAC;
            do {
                if ((var_a1_2->unk12 != 0) && (var_a1_2->unk10 == var_t3_2)) {
                    temp_a0_3 = var_a1_2->unkB;
                    if (temp_a0_3 > 0) {
                        var_a2 = *var_t1 - *var_t2;
                        if (temp_a0_3 < var_a2) {
                            var_a2 = temp_a0_3;
                        }
                        var_a1_2->unk9 = var_a2;
                        *var_t1 = (u16) *var_t1 - var_a2;
                    }
                }
                var_t0 -= 1;
                var_a1_2 -= 0x2C;
            } while (var_t0 >= 4);
            temp_v0 = *var_t2;
            if (temp_v0 < *var_t1) {
                *var_t1 = temp_v0;
            }
        }
        var_t2 += 2;
        var_t3_2 += 1;
        var_t1 += 2;
    } while (var_t3_2 < 8);
    temp_a0_4 = (*(void *)0x80156DBC * 0x2C) + 0x8008968C;
    temp_a1 = temp_a0_4->unkB;
    if (temp_a1 > 0) {
        temp_v0_2 = temp_a0_4->unk10 * 2;
        temp_a0_5 = *(0x800DB638 + temp_v0_2);
        var_a2_2 = temp_a1 - temp_a0_4->unk9;
        if (temp_a0_5 < var_a2_2) {
            var_a2_2 = temp_a0_5;
        }
        *(0x800DB638 + temp_v0_2) = (s16) (temp_a0_5 - var_a2_2);
        temp_v0_3 = (*(void *)0x80156DBC * 0x2C) + 0x8008968C;
        temp_v0_3->unk9 = (u8) (temp_v0_3->unk9 + var_a2_2);
    }
}

/* Unverified M2C switch-aware draft. */
? auto_func_80068330(s16, s16);                     /* extern */
? auto_trap_80060e74(?, u16 *, s16, s16, s32, s32, s32); /* extern */
? auto_trap_80063244(?, u16 *, s16, s16, s32);      /* extern */
? xbuild_80060ad4(?, u16 *, s16, s16);              /* extern */
? xbuild_80060c10(?, u16 *, s16, s16);              /* extern */

void weapon_fire(s16 arg0) {
    u16 sp20;
    s16 sp22;
    u16 sp24;
    s16 var_a0;
    s32 temp_s0;
    s32 temp_v1;
    u8 temp_v0;
    void *temp_s0_2;
    void *var_v1;

    *(s32 *)0x80156E8C = 1;
    *(s32 *)0x80156ECC = 0x3C;
    *(s32 *)0x80156ED0 = 0;
    *(s32 *)0x80156ED4 = 1;
    sp22 = *(u16 *)0x8009E8C6 + 0x20;
    sp20 = *(u16 *)0x800EE2E4;
    sp24 = *(u16 *)0x800EE2E6;
    temp_v0 = ((arg0 * 0x2C) + 0x80090000)->unk-6963;
    switch (temp_v0) {
    case 1:
        xbuild_80060ad4(0x800EE2D0, &sp20, *(s16 *)0x800EE2EE, arg0);
        break;
    case 2:
        xbuild_80060c10(0x800EE2D0, &sp20, *(void *)0x800EE2EE, arg0);
        break;
    case 3:
        temp_s0 = arg0 * 0x2C;
        temp_s0_2 = temp_s0 + 0x8008968C;
        auto_trap_80060e74(0x800EE2D0, &sp20, *(void *)0x800EE2EE, arg0, (s32) *(0x8008968C + temp_s0), 1, 0);
        auto_func_80068330(temp_s0_2->unk20, temp_s0_2->unk26);
        /* fallthrough */
    case 4:
        break;
    case 5:
        if (arg0 != 1) {
            auto_trap_80063244(0x800EE2D0, &sp20, *(void *)0x800EE2EE, arg0, (s32) ((arg0 * 0x2C) + 0x80090000)->unk-6974);
        }
        *(void *)0x800EE318 = (u16) (*(u16 *)0x800EE318 - ((*(s32 *)0x80156DBC * 0x2C) + 0x80090000)->unk-696A);
        break;
    }
    if (M2C_ERROR(/* Read from unset register $t0 */) & 0x18) {
        var_v1 = (arg0 * 0x2C) + 0x8008968C;
        var_a0 = var_v1->unk24;
        goto block_18;
    }
    if (M2C_ERROR(/* Read from unset register $t0 */) & 4) {
        var_v1 = (arg0 * 0x2C) + 0x8008968C;
        var_a0 = var_v1->unk22;
        goto block_18;
    }
    if ((M2C_ERROR(/* Read from unset register $t0 */) & 3) || ((M2C_ERROR(/* Read from unset register $t0 */) == 0) && (((arg0 * 0x2C) + 0x80090000)->unk-6963 != 5))) {
        var_v1 = (arg0 * 0x2C) + 0x8008968C;
        var_a0 = var_v1->unk20;
block_18:
        auto_func_80068330(var_a0, var_v1->unk26);
    }
    temp_v1 = *(void *)0x80156DBC;
    saved_reg_gp->unk14E4 = 2;
    saved_reg_gp->unk14E0 = 0;
    *(s32 *)0x80156D70 = (s32) ((temp_v1 * 0x2C) + 0x80090000)->unk-696C;
    saved_reg_gp->unk1730 = 0;
    saved_reg_gp->unk18EC = (s16) ((temp_v1 << 6) + 0x80090000)->unk-636A;
    saved_reg_gp->unk1704 = (u16) (saved_reg_gp->unk1704 + (temp_v1 + 0x80090000)->unk-6384);
}

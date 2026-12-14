/* Unverified M2C draft; not matching C. */
? libapi_printf(?, s16, s16, s32, s32, s32);        /* extern */

void auto_func_8006ae08(void *arg0) {
    s32 temp_a0;
    s32 var_a2;
    s32 var_a2_2;
    s32 var_a2_3;
    u16 *var_a0;
    u16 temp_v0;
    void *temp_a0_2;
    void *var_a0_2;
    void *var_a1;
    void *var_v1;

    libapi_printf(0x800157F0, *(s16 *)0x8009E824, *(s16 *)0x8009E8CE, *(s32 *)0x80156D94, *(s32 *)0x80156D98, arg0->unk20);
    temp_a0 = (arg0->unk10 & ~0x100) | ((*(s32 *)0x8009E82C & 1) << 8);
    arg0->unk10 = temp_a0;
    arg0->unk10 = (s32) ((temp_a0 & ~0x200) | ((*(s32 *)0x8009E740 & 1) << 9));
    arg0->unk16 = (s8) *(s32 *)0x8009E96C;
    arg0->unk10 = (s32) ((arg0->unk10 & ~0x800) | ((*(s32 *)0x8009E880 & 1) << 0xB));
    arg0->unk14 = (s8) *(u16 *)0x8009E764;
    arg0->unk4 = (s32) *(s32 *)0x8009D5A8;
    arg0->unk8 = (s32) *(s32 *)0x8009D5AC;
    arg0->unkC = (s32) *(s32 *)0x8009D5B0;
    arg0->unk0 = (s32) saved_reg_gp->unk1670;
    arg0->unk15 = (s8) (u16) *(void *)0x8009E8CE;
    arg0->unk10 = (s32) ((arg0->unk10 & ~0x400) | ((*(s32 *)0x80156D8C & 1) << 0xA));
    arg0->unk17 = (s8) (*(s32 *)0x80156D90 != 0);
    arg0->unk18 = (s8) (*(s32 *)0x80156DA8 != 0);
    arg0->unk19 = (s8) (*(s32 *)0x80156DA4 != 0);
    arg0->unk1A = (s8) (*(s32 *)0x80156DB0 != 0);
    arg0->unk1B = (s8) (*(s32 *)0x80156DB8 != 0);
    arg0->unk1C = (s8) ((s32) (*(s16 *)0x800EE318 + 3) >> 2);
    arg0->unk1D = (s8) ((s32) (*(s16 *)0x800EE31A + 3) >> 2);
    var_a2 = 0;
    arg0->unk1E = (s8) *(s32 *)0x80156DBC;
    var_v1 = arg0;
    arg0->unk1F = (s8) *(s32 *)0x80156DC4;
    var_a0 = (u16 *)0x800DB638;
    arg0->unk13 = (s8) (u16) *(void *)0x8009E824;
    do {
        temp_v0 = *var_a0;
        var_a0 += 2;
        var_a2 += 1;
        var_v1->unk24 = temp_v0;
        var_v1 += 2;
    } while (var_a2 < 8);
    var_a2_2 = 4;
    var_a1 = (void *)0x8008973C;
    do {
        if ((var_a1->unk12 != 0) && (var_a1->unkB > 0)) {
            temp_a0_2 = (var_a1->unk10 * 2) + arg0;
            temp_a0_2->unk24 = (u16) (temp_a0_2->unk24 + (s8) var_a1->unk9);
        }
        var_a2_2 += 1;
        var_a1 += 0x2C;
    } while (var_a2_2 < 0x18);
    arg0->unk20 = 0;
    var_a2_3 = 8;
    var_a0_2 = (void *)0x800897EC;
    do {
        if (var_a0_2->unk12 != 0) {
            arg0->unk20 = (s32) (arg0->unk20 | (1 << (var_a2_3 - 8)));
        }
        var_a2_3 += 1;
        var_a0_2 += 0x2C;
    } while (var_a2_3 < 0x20);
}

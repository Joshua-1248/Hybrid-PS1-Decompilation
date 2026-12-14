/* Unverified M2C draft; not matching C. */
? auto_func_80027c28(? *, s16, s16);                /* extern */
? sprintf(? *, ?, ?);                               /* extern */

void world_debug_label_render(void *arg0, ? arg1) {
    s16 sp10;
    s16 sp12;
    s16 sp14;
    s16 sp18;
    ? sp20;
    s32 sp30;

    if ((u32) *(u32 *)0x8009E888 < (u32) *(u32 *)0x8009E860) {
        sp10 = arg0->unk0 - *(u16 *)0x8009E8C4;
        sp14 = arg0->unk4 - *(u16 *)0x8009E8CA;
        sp12 = arg0->unk2 - *(u16 *)0x8009E8C6;
        M2C_ERROR(/* unknown instruction: lwc2 $0, ($v0) */);
        M2C_ERROR(/* unknown instruction: lwc2 $1, 0x4($v0) */);
        M2C_ERROR(/* unknown instruction: swc2 $14, ($v0) */);
        M2C_ERROR(/* unknown instruction: swc2 $19, ($v0) */);
        if (sp30 >= 0x51) {
            sprintf(&sp20, 0x8009D0D8, arg1);
            auto_func_80027c28(&sp20, sp18, sp1A);
        }
    }
}

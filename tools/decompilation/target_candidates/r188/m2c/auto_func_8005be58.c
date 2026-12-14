/* Unverified M2C draft; not matching C. */
? auto_func_8001d658(?);                            /* extern */
? auto_func_80046328(?);                            /* extern */
? auto_func_80046c08(?);                            /* extern */
? auto_func_800491ac(?);                            /* extern */
? auto_func_8005a5e8(s32 *, s32 *, ?);              /* extern */
? auto_func_8005b754(?, s32 *);                     /* extern */
s32 func_80046bcc(s32 *);                           /* extern */
? muf_loader();                                     /* extern */
s32 split_80047238(?);                              /* extern */
? xbuild_8001d204(?);                               /* extern */
? xbuild_8001d5c0();                                /* extern */
? xbuild_8004849c(?, ?, ?);                         /* extern */

void auto_func_8005be58(void) {
    s32 sp10;
    s32 sp14;
    s32 sp18;
    s32 sp1C;
    s32 sp20;                                       /* compiler-managed */
    s32 sp24;                                       /* compiler-managed */
    s32 sp28;
    s32 sp30;
    s32 sp34;
    s32 sp38;
    s32 sp3C;
    s32 sp40;                                       /* compiler-managed */
    s32 sp44;
    s32 sp48;
    s8 sp4C;
    s32 *var_a1;

    *(s32 *)0x8009E738 = 1;
    if (*(s32 *)0x8009E8C0 == 0) {
        *(void *)0x8009E96C = (s32) (*(s32 *)0x8009E96C | 0x10 | (1 << *(s16 *)0x8009E8CE));
        if (*(s16 *)0x8009E764 == 2) {
            *(s32 *)0x8009E880 = 1;
            (void *)0x800ED0E0->unk30 = 1;
        }
    }
loop_3:
    muf_loader();
    if (split_80047238(0x80015164) != 0) {
        auto_func_8005b754(1, (s32 *)0x8001517C);
        goto loop_3;
    }
    sp10 = (void *)0x8001518C->unk0;
    sp14 = (void *)0x8001518C->unk4;
    sp18 = (void *)0x8001518C->unk8;
    sp1C = (void *)0x8001518C->unkC;
    sp20 = (void *)0x8001518C->unk10;
    sp24 = (void *)0x8001518C->unk14;
    sp28 = (void *)0x8001518C->unk18;
    unksp1F = 0x4A;
    unksp26 = (u8) *(void *)0x8009E8CE + 0x30;
loop_6:
    if ((func_80046bcc(&sp10) << 0x10) != 0) {
        auto_func_8005b754(1, &sp10);
        goto loop_6;
    }
    xbuild_8001d204(0);
    auto_func_8001d658(5);
    xbuild_8004849c(0, 0, 0);
    auto_func_800491ac(0x280);
    auto_func_80046c08(1);
    do {

    } while (*(u16 *)0x80176218 & 0x20);
    do {

    } while (!(*(void *)0x80176218 & 0x20));
    auto_func_80046328(1);
    xbuild_8001d204(1);
    xbuild_8001d5c0();
    sp10 = (void *)0x800151A8->unk0;
    sp14 = (void *)0x800151A8->unk4;
    sp18 = (void *)0x800151A8->unk8;
    sp1C = (void *)0x800151A8->unkC;
    sp20 = (void *)0x800151A8->unk10;
    sp24 = (void *)0x800151A8->unk14;
    sp28 = (void *)0x800151A8->unk18;
    sp20 = 0x4A;
    unksp25 = (u8) *(void *)0x8009E8CE + 0x30;
    unksp26 = (u8) *(void *)0x8009E764 + 0x30;
    sp30 = (void *)0x800151C4->unk0;
    sp34 = (void *)0x800151C4->unk4;
    sp38 = (void *)0x800151C4->unk8;
    sp3C = (void *)0x800151C4->unkC;
    sp40 = (void *)0x800151C4->unk10;
    sp44 = (void *)0x800151C4->unk14;
    sp48 = (void *)0x800151C4->unk18;
    sp4C = (void *)0x800151C4->unk1C;
    sp40 = 0x4A;
    unksp45 = 0x4A;
    unksp46 = (u8) *(void *)0x8009E8CE + 0x30;
    unksp47 = (u8) *(void *)0x8009E764 + 0x30;
    auto_func_8005a5e8(&sp10, &sp30, 5);
    auto_func_80046328(1);
    sp10 = (void *)0x800151E4->unk0;
    sp14 = (void *)0x800151E4->unk4;
    sp18 = (void *)0x800151E4->unk8;
    sp1C = (void *)0x800151E4->unkC;
    sp20 = (void *)0x800151E4->unk10;
    sp24 = (void *)0x800151E4->unk14;
    *(void *)0x8009E738 = 0;
    if ((*(void *)0x8009E880 != 0) && (*(s32 *)0x8009E82C != 0)) {
        var_a1 = (s32 *)0x800151FC;
    } else {
        var_a1 = (s32 *)0x80015214;
    }
    auto_func_8005a5e8(&sp10, var_a1, 5);
    *(void *)0x8009E738 = 1;
    auto_func_80046328(3);
    *(void *)0x8009E738 = 0;
}

/* Unverified M2C draft; not matching C. */
? auto_leaf_8006e220(?);                            /* extern */
? clearotagr(s32, ?);                               /* extern */
? drawotag(void *);                                 /* extern */
? drawsync(?);                                      /* extern */
? putdispenv(void *);                               /* extern */
? putdrawenv(void *, s32);                          /* extern */
? resetgraph(?);                                    /* extern */
? setdefdispenv(?, ?, ?, ?, s32);                   /* extern */
? setdefdrawenv(?, ?, ?, ?, s32);                   /* extern */
? setdispmask(?, ?, ?, ?);                          /* extern */
? vsync(?);                                         /* extern */

void xbuild_80027fd0(s32 arg0) {
    s32 temp_a1;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_s0;
    s32 var_v0;
    s8 var_s0_2;
    void *temp_a0;
    void *temp_v0;
    void *temp_v1_3;
    void *temp_v1_4;

    resetgraph(0);
    auto_leaf_8006e220(0);
    setdefdrawenv(0x800F8DC0, 0, 0, 0x140, 0xF0);
    setdefdrawenv(0x800F8EC0, 0, 0xF0, 0x140, 0xF0);
    setdefdispenv(0x800F8E1C, 0, 0xF0, 0x140, 0xF0);
    setdefdispenv(0x800F8F1C, 0, 0, 0x140, 0xF0);
    var_s0 = 0;
    var_v0 = 0 << 8;
    do {
        temp_v0 = var_v0 + 0x800F8E38;
        temp_v0->unk3 = 3;
        temp_v0->unk7 = 2;
        temp_v0->unkC = 0x140;
        temp_v0->unkE = 0xF0;
        var_s0 += 1;
        var_v0 = var_s0 << 8;
    } while (var_s0 < 2);
    (void *)0x800F8E38->unk8 = 0;
    (void *)0x800F8E38->unkA = 0;
    (void *)0x800F8E38->unk108 = 0;
    (void *)0x800F8E38->unk10A = 0xF0;
    saved_reg_gp->unk1740 = 0;
    setdispmask(1, 2, 3, 0x800F8E38);
    var_s0_2 = 0;
loop_3:
    temp_v1 = 1 - saved_reg_gp->unk1740;
    saved_reg_gp->unk1740 = temp_v1;
    temp_v1_2 = temp_v1 << 8;
    saved_reg_gp->unk1868 = (void *) (temp_v1_2 + 0x800F8DC0);
    temp_v1_3 = temp_v1_2 + 0x800F8E38;
    if (arg0 != 0) {
        if (var_s0_2 & 1) {
            temp_v1_3->unk4 = 0xFF;
        } else {
            temp_v1_3->unk4 = 0;
        }
        temp_v1_4 = (saved_reg_gp->unk1740 << 8) + 0x800F8E38;
        if (var_s0_2 & arg0) {
            temp_v1_4->unk5 = 0xFF;
        } else {
            temp_v1_4->unk5 = 0;
        }
        ((saved_reg_gp->unk1740 << 8) + 0x800F8E38)->unk6 = (s8) (var_s0_2 << (arg0 + 1));
    } else {
        ((saved_reg_gp->unk1740 << 8) + 0x800F8E38)->unk4 = 0x20;
        ((saved_reg_gp->unk1740 << 8) + 0x800F8E38)->unk5 = 0;
        ((saved_reg_gp->unk1740 << 8) + 0x800F8E38)->unk6 = var_s0_2;
    }
    clearotagr(saved_reg_gp->unk1868 + 0x70, 2);
    temp_a0 = saved_reg_gp->unk1868;
    temp_a0->unk78 = (s32) ((temp_a0->unk78 & 0xFF000000) | (temp_a0->unk70 & 0xFFFFFF));
    temp_a1 = (temp_a0 + 0x78) & 0xFFFFFF;
    temp_a0->unk70 = (s32) ((temp_a0->unk70 & 0xFF000000) | temp_a1);
    putdrawenv(temp_a0, temp_a1);
    putdispenv(saved_reg_gp->unk1868 + 0x5C);
    drawotag(saved_reg_gp->unk1868 + 0x78);
    if (arg0 == 0) {
        drawsync(0);
        vsync(0);
    }
    var_s0_2 += 1;
    goto loop_3;
}

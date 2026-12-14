/* Unverified M2C draft; not matching C. */
void auto_leaf_80057144(s32 arg0, s32 arg1, s16 arg2, s32 arg3) {
    s16 temp_t2;
    s16 temp_v0_5;
    s16 temp_v1_3;
    s16 temp_v1_4;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_a1;
    s32 temp_v1_2;
    s32 var_v0;
    s32 var_v0_2;
    s8 temp_v0_3;
    s8 temp_v0_4;
    s8 temp_v1;
    s8 var_a3;
    u16 temp_a0_2;
    u16 temp_a2;
    u16 temp_t1;
    u16 temp_v0_2;
    u32 temp_a0;
    u32 var_a2;
    u32 var_t1;
    void *temp_a1_2;
    void *temp_v0;
    void *temp_v0_6;

    temp_a0 = *(u32 *)0x8009E888;
    if (temp_a0 < (u32) *(u32 *)0x8009E860) {
        *(void *)0x8009E888 = (u32) (temp_a0 + 0x28);
        temp_a0->unk3 = 9;
        temp_a0->unk7 = 0x2E;
        temp_v0 = (arg2 * 0x14) + 0x80101D90;
        temp_a2 = temp_v0->unkE;
        temp_t1 = temp_v0->unk10;
        temp_a0_2 = temp_v0->unkA;
        temp_v0_2 = temp_v0->unkC;
        temp_a0->unkC = (s8) temp_a0_2;
        temp_a0->unkD = (s8) temp_v0_2;
        temp_v1 = (temp_a0_2 + temp_a2) - 1;
        temp_a0->unk14 = temp_v1;
        temp_a0->unk15 = (s8) temp_v0_2;
        temp_a0->unk1C = (s8) temp_a0_2;
        temp_v0_3 = (temp_v0_2 + temp_t1) - 1;
        temp_a0->unk1D = temp_v0_3;
        temp_a0->unk24 = temp_v1;
        temp_a0->unk25 = temp_v0_3;
        var_t1 = temp_t1 * 2;
        temp_v1_2 = *(s32 *)0x80156DBC;
        var_a2 = temp_a2 * 2;
        if (temp_v1_2 >= 0x15) {
            var_a2 += var_a2 >> 1;
            var_t1 += var_t1 >> 1;
        }
        temp_t2 = arg0 - (var_a2 >> 1);
        temp_a0_3 = *(s32 *)0x80156EFC;
        var_v0 = temp_a0_3;
        if (temp_a0_3 < 0) {
            var_v0 = 0 - var_v0;
        }
        temp_v0_4 = arg3 - var_v0;
        var_a3 = temp_v0_4;
        temp_a1 = ((s8) (temp_v1_2 + 0x80090000)->unk-639C + arg1) - var_t1;
        if (temp_v0_4 & 0x8000) {
            var_a3 = 8;
        }
        temp_a0_4 = temp_a0_3 * 4;
        temp_v1_3 = temp_t2 - temp_a0_4;
        temp_a0->unk8 = temp_v1_3;
        var_v0_2 = temp_a0_4 >> 1;
        if (var_v0_2 < 0) {
            var_v0_2 = 0 - var_v0_2;
        }
        temp_v0_5 = temp_a1 + var_v0_2;
        temp_a0->unkA = temp_v0_5;
        temp_a0->unk10 = (s16) (temp_v1_3 + var_a2);
        temp_a0->unk12 = temp_v0_5;
        temp_a0->unk18 = temp_t2;
        temp_v1_4 = temp_a1 + var_t1;
        temp_a0->unk1A = temp_v1_4;
        temp_a0->unk20 = (s16) (temp_t2 + var_a2);
        temp_a0->unk22 = temp_v1_4;
        temp_a0->unk4 = var_a3;
        temp_a0->unk5 = var_a3;
        temp_a0->unk6 = var_a3;
        temp_v0_6 = (arg2 * 0x14) + 0x80101D90;
        temp_a0->unkE = (u16) temp_v0_6->unk6;
        temp_a0->unk16 = (u16) temp_v0_6->unk8;
        temp_a1_2 = *(void **)0x8009E78C;
        temp_a0->unk0 = (s32) ((temp_a0->unk0 & 0xFF000000) | (temp_a1_2->unk7C & 0xFFFFFF));
        temp_a1_2->unk7C = (s32) ((temp_a1_2->unk7C & 0xFF000000) | (temp_a0 & 0xFFFFFF));
    }
}

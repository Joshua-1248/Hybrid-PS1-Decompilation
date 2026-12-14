/* Unverified M2C draft; not matching C. */
s32 auto_func_80055420(?);                          /* extern */
? auto_leaf_80069f30(?, ?, ?);                      /* extern */

s32 auto_static_80055528(void) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v1;
    u32 temp_a3;
    u32 temp_v0;

    *(s32 *)0x800ED114 += 1;
    temp_v0 = *(u32 *)0x800A5E0C + 1;
    *(u32 *)0x800A5E0C = temp_v0;
    if (*(s32 *)0x8009E804 == 0) {
        if (temp_v0 >= 0x10U) {
            if (*(s32 *)0x8009E770 != 0) {
                *(s32 *)0x8009E724 += 1;
                *(s32 *)0x8009E7A0 += 1;
            }
            *(u32 *)0x800A5E0C = 0;
            temp_v0_2 = auto_func_80055420(0x800A5E0C);
            *(s32 *)0x800A5E04 = temp_v0_2;
            *(s32 *)0x801010C0 |= temp_v0_2;
            if ((*(s32 *)0x8015155C == 1) && (*(s32 *)0x8009E770 != 0)) {
                temp_a0 = *(s32 *)0x800DBEC8;
                temp_v1 = temp_a0 * 4;
                temp_a3 = *(0x80101D88 + temp_v1);
                if (temp_a3 < 6U) {
                    *((temp_a3 * 4) + ((temp_a0 * 0x1C) + 0x800DB5B0)) = temp_v0_2;
                    *(0x80101D88 + temp_v1) = (u32) (*(0x80101D88 + temp_v1) + 1);
                }
            }
            if (*(void *)0x8015155C == 0) {
                *(void *)0x8015155C = 2;
            }
            if ((*(void *)0x8009E770 != 0) && (*(s32 *)0x80156ED8 != 0) && (*(s32 *)0x800ED0F8 == 0)) {
                temp_v0_3 = *(s32 *)0x80156EC4 - 1;
                *(void *)0x80156EC4 = temp_v0_3;
                if (temp_v0_3 < 0) {
                    *(void *)0x80156EC4 = 0x3B;
                    temp_a0_2 = (void *)0x80156EC0->unk0 - 1;
                    (void *)0x80156EC0->unk0 = temp_a0_2;
                    if (*(s16 *)0x8009E824 == 8) {
                        if ((*(s32 *)0x80156EBC == 0xF) && (temp_a0_2 == 3)) {
                            auto_leaf_80069f30(4, 8, 1);
                        }
                        if ((*(void *)0x80156EBC == 0xA) && ((void *)0x80156EC0->unk0 == 3)) {
                            auto_leaf_80069f30(4, 7, 1);
                        }
                        if ((*(void *)0x80156EBC == 5) && ((void *)0x80156EC0->unk0 == 3)) {
                            auto_leaf_80069f30(4, 6, 1);
                        }
                    }
                    if ((void *)0x80156EC0->unk0 < 0) {
                        *(void *)0x80156EBC = (s32) ((void *)0x80156EC0->unk-4 - 1);
                        (void *)0x80156EC0->unk0 = 0x3B;
                        if ((void *)0x80156EC0->unk-4 < 0) {
                            *(s32 *)0x80156EC8 = 1;
                            (void *)0x80156EC0->unk-4 = 0;
                            (void *)0x80156EC0->unk0 = 0;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

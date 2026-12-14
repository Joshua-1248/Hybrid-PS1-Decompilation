/* Unverified M2C draft; not matching C. */
void highaddr_geometry_helper_8009d9d0(u32 *arg0, u32 *arg1, u32 *arg2, u32 *arg3) {
    s32 temp_t0;
    s32 temp_t0_3;
    s32 temp_t1;
    s32 temp_t2;
    s32 temp_t3;
    u16 temp_a0_2;
    u16 temp_a1_2;
    u16 temp_a2_2;
    u16 temp_a3_2;
    u32 temp_a0;
    u32 temp_a0_3;
    u32 temp_a1;
    u32 temp_a2;
    u32 temp_a3;
    u32 temp_t0_2;
    u32 temp_t1_2;
    u32 temp_t1_3;
    u32 temp_t2_2;
    u32 temp_t3_2;
    void *temp_t3_3;
    void *temp_t3_4;

    temp_a0 = *arg0;
    temp_a1 = *arg1;
    temp_a2 = *arg2;
    temp_a3 = *arg3;
    (void *)0x1F800078->unk10 = (s32) M2C_ERROR(/* Read from unset register $t0 */);
    (void *)0x1F800078->unk14 = (s32) M2C_ERROR(/* Read from unset register $t1 */);
    (void *)0x1F800078->unk18 = (s32) M2C_ERROR(/* Read from unset register $t2 */);
    (void *)0x1F800078->unk1C = (s32) M2C_ERROR(/* Read from unset register $t3 */);
    (void *)0x1F800078->unk20 = (s32) M2C_ERROR(/* Read from unset register $t4 */);
    temp_t0 = temp_a0 & 0xFFFF;
    temp_t1 = temp_a1 & 0xFFFF;
    temp_t2 = temp_a2 & 0xFFFF;
    temp_t3 = temp_a3 & 0xFFFF;
    if (((temp_t0 >= 0) || (temp_t1 >= 0) || (temp_t2 >= 0) || (temp_t3 >= 0)) && ((temp_t0 < 0x01400000) || (temp_t1 < 0x01400000) || (temp_t2 < 0x01400000) || (temp_t3 < 0x01400000)) && ((temp_t0_2 = temp_a0 >> 0x10, temp_t1_2 = temp_a1 >> 0x10, temp_t2_2 = temp_a2 >> 0x10, temp_t3_2 = temp_a3 >> 0x10, ((s32) temp_t0_2 >= 0)) || ((s32) temp_t1_2 >= 0) || ((s32) temp_t2_2 >= 0) || ((s32) temp_t3_2 >= 0)) && (((s32) temp_t0_2 < 0x01000000) || ((s32) temp_t1_2 < 0x01000000) || ((s32) temp_t2_2 < 0x01000000) || ((s32) temp_t3_2 < 0x01000000))) {
        temp_t3_3 = (void *)0x1F800078->unk0;
        temp_t0_3 = *(s32 *)0x8009E888;
        if (temp_t0_3 < *(s32 *)0x8009E860) {
            *(void *)0x8009E888 = (s32) (temp_t0_3 + 0x28);
            temp_t0_3->unk3 = 9;
            temp_t1_3 = temp_t3_3->unk0;
            temp_t0_3->unk8 = temp_a0;
            temp_a0_2 = temp_t3_3->unk4;
            temp_t0_3->unk10 = temp_a1;
            temp_a1_2 = temp_t3_3->unk6;
            temp_t0_3->unk18 = temp_a2;
            temp_a2_2 = temp_t3_3->unk8;
            temp_t0_3->unk20 = temp_a3;
            temp_a3_2 = temp_t3_3->unkA;
            temp_t0_3->unk4 = (s32) *(s32 *)0x8009E85C;
            temp_t0_3->unkE = (s16) (temp_t1_3 >> 0x10);
            temp_t0_3->unk16 = (s16) (temp_t1_3 & 0xFFFF);
            temp_t3_4 = (void *)0x1F800078->unk4;
            temp_t0_3->unkC = (s8) temp_a0_2;
            temp_t0_3->unkD = (s8) temp_a2_2;
            temp_t0_3->unk14 = (s8) temp_a1_2;
            temp_t0_3->unk15 = (s8) temp_a2_2;
            temp_t0_3->unk1C = (s8) temp_a0_2;
            temp_t0_3->unk1D = (s8) temp_a3_2;
            temp_t0_3->unk24 = (s8) temp_a1_2;
            temp_a0_3 = temp_t3_4->unk0;
            temp_t0_3->unk25 = (s8) temp_a3_2;
            temp_t0_3->unk0 = temp_a0_3;
            temp_t0_3->unk3 = 9;
            temp_t3_4->unk0 = (u32) temp_t0_3;
            temp_t3_4->unk3 = (s8) (temp_a0_3 >> 0x18);
        }
    }
}

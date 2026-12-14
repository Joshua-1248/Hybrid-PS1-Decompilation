/* Unverified M2C draft; not matching C. */
void gpu_project_emit_line_f2(s16 arg0, s16 arg1, s16 arg2, void *arg3, void *arg4, u8 arg5, u8 arg6, u8 arg7) {
    s32 sp10;
    s16 sp20;
    s16 sp24;
    s32 var_v0;
    s32 var_v0_2;
    void *temp_a0;
    void *temp_a2;

    sp20 = (s16) ((s32) (arg3->unk0 - arg0) >> arg2);
    sp24 = (s16) ((s32) (arg3->unk4 - arg1) >> arg2);
    M2C_ERROR(/* unknown instruction: lwc2 $0, ($v1) */);
    M2C_ERROR(/* unknown instruction: lwc2 $1, 0x4($v1) */);
    sp20 = (s16) ((s32) (arg4->unk0 - arg0) >> arg2);
    sp24 = (s16) ((s32) (arg4->unk4 - arg1) >> arg2);
    M2C_ERROR(/* unknown instruction: swc2 $25, ($sp) */);
    M2C_ERROR(/* unknown instruction: swc2 $26, 0x4($sp) */);
    M2C_ERROR(/* unknown instruction: swc2 $27, 0x8($sp) */);
    M2C_ERROR(/* unknown instruction: lwc2 $0, ($v1) */);
    M2C_ERROR(/* unknown instruction: lwc2 $1, 0x4($v1) */);
    M2C_ERROR(/* unknown instruction: swc2 $25, ($v0) */);
    M2C_ERROR(/* unknown instruction: swc2 $26, 0x4($v0) */);
    M2C_ERROR(/* unknown instruction: swc2 $27, 0x8($v0) */);
    var_v0 = sp0;
    if (var_v0 < 0) {
        var_v0 = 0 - var_v0;
    }
    if ((var_v0 >= 0xA0) || ((u32) (sp8 + 0x59) >= 0xEFU)) {
        var_v0_2 = sp10;
        if (sp10 < 0) {
            var_v0_2 = 0 - var_v0_2;
        }
        if ((var_v0_2 < 0xA0) && (sp10 < 0x96) && (sp18 >= -0x59)) {
            goto block_9;
        }
    } else {
block_9:
        temp_a0 = *(void **)0x8009E888;
        *(void *)0x8009E888 = (void *) (temp_a0 + 0x10);
        temp_a0->unk3 = 3;
        temp_a0->unk7 = 0x40;
        temp_a0->unk8 = (s16) (sp0 + 0xA0);
        temp_a0->unkA = (s16) (0x96 - sp8);
        temp_a0->unkC = (s16) (sp10 + 0xA0);
        temp_a0->unk4 = arg5;
        temp_a0->unk5 = arg6;
        temp_a0->unk6 = arg7;
        temp_a2 = *(void **)0x8009E78C;
        temp_a0->unkE = (s16) (0x96 - sp18);
        temp_a0->unk0 = (s32) ((temp_a0->unk0 & 0xFF000000) | (temp_a2->unk74 & 0xFFFFFF));
        *(void *)0x8009E75C = (s32) (*(s32 *)0x8009E75C + 1);
        temp_a2->unk74 = (s32) ((temp_a2->unk74 & 0xFF000000) | ((s32) temp_a0 & 0xFFFFFF));
    }
}

/* Unverified M2C draft; not matching C. */
? libapi_entercriticalsection();                    /* extern */
? libapi_exitcriticalsection();                     /* extern */
? libapi_flushcache();                              /* extern */

s32 send_pad(void) {
    s32 *var_t2;
    s32 temp_v1;
    void *var_v0;

    *(s32 *)0x8009E6E4 = saved_reg_ra;
    libapi_entercriticalsection();
    var_v0 = (void *(*)())0xB0()->unk16C;
    var_t2 = (s32 *)0x8006D3F8;
    *(s32 *)0x8009E6E8 = var_v0 + 0x7A0;
    do {
        temp_v1 = *var_t2;
        var_t2 += 4;
        var_v0->unk3D8 = temp_v1;
        var_v0 += 4;
        var_v0->unk4DC = temp_v1;
    } while (var_t2 != (s32 *)0x8006D408);
    libapi_flushcache();
    libapi_exitcriticalsection();
    return *(void *)0x8009E6E8;
}

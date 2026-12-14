/* Unverified M2C draft; not matching C. */
? auto_trap_800211cc();                             /* extern */

void auto_func_8009d834(void) {
    *(void **)0x8009D5A0 = sp;
    auto_trap_800211cc();
    *(void *)0x8009D5A0 = NULL;
}

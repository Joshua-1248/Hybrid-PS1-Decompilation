/* GTE register-access wrapper; not portable or ordinary C logic. */
void setdata32(unsigned a0) {
    register unsigned r0 __asm__("$4") = a0;
    __asm__ volatile(".word 0x4884f000" :: "r"(r0));
}

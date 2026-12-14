/* GTE register-access wrapper; not portable or ordinary C logic. */
void setdqa(unsigned a0) {
    register unsigned r0 __asm__("$4") = a0;
    __asm__ volatile(".word 0x48c4d800" :: "r"(r0));
}

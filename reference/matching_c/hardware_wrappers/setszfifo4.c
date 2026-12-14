/* GTE register-access wrapper; not portable or ordinary C logic. */
void setszfifo4(unsigned a0, unsigned a1, unsigned a2, unsigned a3) {
    register unsigned r0 __asm__("$4") = a0;
    register unsigned r1 __asm__("$5") = a1;
    register unsigned r2 __asm__("$6") = a2;
    register unsigned r3 __asm__("$7") = a3;
    __asm__ volatile(".word 0x48848000\n\t.word 0x48858800\n\t.word 0x48869000\n\t.word 0x48879800" :: "r"(r0),"r"(r1),"r"(r2),"r"(r3));
}

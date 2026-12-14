/* GTE register-access wrapper; not portable or ordinary C logic. */
void setszfifo3(unsigned a0, unsigned a1, unsigned a2) {
    register unsigned r0 __asm__("$4") = a0;
    register unsigned r1 __asm__("$5") = a1;
    register unsigned r2 __asm__("$6") = a2;
    __asm__ volatile(".word 0x48848800\n\t.word 0x48859000\n\t.word 0x48869800" :: "r"(r0),"r"(r1),"r"(r2));
}

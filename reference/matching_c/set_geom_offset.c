/* GTE screen offset in 16.16 fixed point. */
void set_geom_offset(unsigned x,unsigned y){
 register unsigned sx __asm__("$4")=x<<16;
 register unsigned sy __asm__("$5")=y<<16;
 __asm__ volatile(".word 0x48c4c000\n\t.word 0x48c5c800" :: "r"(sx),"r"(sy));
}

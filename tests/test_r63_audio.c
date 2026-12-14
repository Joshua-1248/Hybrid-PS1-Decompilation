/* R63: public SPU register behavior and silent ADPCM progression. */
#include "../src/audio.c"
#include <assert.h>
static H *h;
static void wr(unsigned off,unsigned v){assert(spu_write(h,0x1f801c00u+off,2,v));}
static unsigned rd(unsigned off){uint32_t v;assert(spu_read(h,0x1f801c00u+off,2,&v));return v;}
static void advance(unsigned n){h->steps+=(uint64_t)n*STEPS_PER_SAMPLE;spu_update(h);}
static void reset(void){memset(h,0,sizeof *h);audio_reset();wr(0x1aa,0xc010);}
static void block(unsigned start,unsigned flags){wr(0x1a6,start);wr(0x1a8,flags<<8);for(int i=0;i<7;i++)wr(0x1a8,0x7777);}
static void voice(unsigned start,unsigned repeat){wr(4,0x1000);wr(6,start);wr(8,15);wr(10,0);wr(14,repeat);wr(0x188,1);advance(2);}
int main(void){h=calloc(1,sizeof *h);assert(h);
 reset();block(0x200,0);assert(rd(0x1a6)==0x200&&S.transfer_addr==0x1010);wr(0x1a6,0xffff);for(int i=0;i<5;i++)wr(0x1a8,0);assert(rd(0x1a6)==0xffff&&S.transfer_addr==2);puts("TSA latch independent of manual transfer cursor and wrap PASS");
 for(unsigned dir=0;dir<2;dir++){reset();wr(0x1a6,0x300);wr(0x1aa,0xc000|(dir?0x20:0x30));assert(spu_write(h,0x1f8010c0,4,0));assert(spu_write(h,0x1f8010c4,4,4));assert(spu_write(h,0x1f8010c8,4,0x01000000|dir));assert(rd(0x1a6)==0x300&&S.transfer_addr==0x1810);}puts("TSA latch independent of DMA read/write cursor PASS");
 reset();block(0x200,4);block(0x202,3);voice(0x200,0x300);assert(rd(14)==0x300);advance(1);assert(rd(14)==0x200);advance(55);assert(rd(0x19c)&1);assert(S.v[0].addr==0x1000);puts("Loop-start LSAX guest readback and loop target PASS");
 reset();block(0x200,1);block(0x300,0);block(0x302,0);block(0x304,3);voice(0x200,0x300);wr(0x1a4,0x302);wr(0x1aa,0xc050);advance(28);assert((rd(0x19c)&1)&&!S.v[0].phase&&S.v[0].output);assert(!(rd(0x1ae)&64));advance(28);assert(!(rd(0x1ae)&64)&&!S.v[0].output);advance(1);assert((rd(0x1ae)&64)&&(h->irq_status&512));assert(!S.v[0].phase&&!S.v[0].output);puts("End+Mute preserves last sample, continues silent ADPCM progression and IRQ9 PASS");
 reset();block(0x200,0);block(0x202,0);block(0x204,0);voice(0x200,0x200);advance(5);wr(0x18c,1);advance(5);assert(!S.v[0].phase);wr(0x1a4,0x204);wr(0x1aa,0xc050);advance(48);assert((rd(0x1ae)&64)&&!S.v[0].output);puts("Released voice continues silent ADPCM progression and IRQ9 PASS");
 free(h);return 0;}

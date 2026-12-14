#include "../src/audio.c"
#include <assert.h>
static H *h;
static void wr(unsigned off,unsigned v){assert(spu_write(h,0x1f801c00u+off,2,v));}
static int rd(unsigned off){uint32_t v;assert(spu_read(h,0x1f801c00u+off,2,&v));return (int16_t)v;}
static void advance(unsigned n){h->steps+=(uint64_t)n*STEPS_PER_SAMPLE;spu_update(h);}
static void reset(void){memset(h,0,sizeof *h);audio_reset();wr(0x1aa,0xc001);}
int main(void){h=calloc(1,sizeof *h);assert(h);
 reset();for(unsigned i=0;i<24;i++){wr(i*16,0x3fff-i);wr(i*16+2,0x4000+i);assert(rd(0x200+i*4)==32766-2*(int)i);assert(rd(0x202+i*4)==-32768+2*(int)i);}wr(0x180,0x2000);wr(0x182,0x4000);assert(rd(0x1b8)==16384&&rd(0x1ba)==-32768);puts("All 50 fixed gain/readback registers PASS");
 reset();wr(0,0x8000);wr(2,0x9000);advance(1);assert(rd(0x200)==14336&&rd(0x202)==-16384);advance(2);assert(rd(0x200)==32767&&rd(0x202)==-32768);wr(0,0xa000);wr(2,0xb000);advance(1);assert(rd(0x200)==16383&&rd(0x202)==-18432);advance(3);assert(!rd(0x200)&&!rd(0x202));puts("Linear increase/decrease, negative phase, zero-waveform voice sweep PASS");
 reset();wr(0x180,0x8030);advance(1);assert(rd(0x1b8)==0);advance(1);assert(rd(0x1b8)==7);advance(4);assert(rd(0x1b8)==21);wr(0x180,0x807f);advance(4096);assert(rd(0x1b8)==21);puts("Fractional clock and all-ones rate hold PASS");
 reset();wr(0x180,0x3000);wr(0x180,0xc000);advance(1);assert(rd(0x1b8)==28160);wr(0x180,0xe000);advance(1);assert(rd(0x1b8)==14080);puts("Exponential threshold and decrease PASS");
 reset();wr(0x180,0x8030);advance(1);QS q={.ok=1};assert(qs_audio(&q,h));advance(5);int expected=rd(0x1b8);q.mode=1;q.pos=0;assert(qs_audio(&q,h));q.mode=2;q.pos=0;assert(qs_audio(&q,h));h->steps=STEPS_PER_SAMPLE;advance(5);assert(rd(0x1b8)==expected);free(q.data);puts("Mid-sweep snapshot preserves rate clock and current level PASS");
 reset();wr(0,0x3fff);wr(2,0x4000);wr(0x180,0x8030);q=(QS){.ok=1};assert(qs_field(&q,&S,offsetof(struct AudioState,gain)));q.mode=2;q.pos=0;assert(qs_audio(&q,h));assert(rd(0x200)==32766&&rd(0x202)==-32768&&rd(0x1b8)==32766);free(q.data);printf("R69 audio section migration (%zu bytes) PASS\n",offsetof(struct AudioState,gain));
 reset();wr(0x180,0x3fff);wr(0x1b8,16384);wr(0x1b0,0x4000);cd_push(20000,0);advance(1);assert(S.out[0]==5000);puts("Current main volume write affects actual mix PASS");free(h);return 0;}

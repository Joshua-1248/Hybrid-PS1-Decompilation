/* R62: real register writes, sample boundaries, capture RAM and snapshot. */
#include "../src/audio.c"
#include <assert.h>
static H *h;
static void wr(unsigned off,unsigned v){assert(spu_write(h,0x1f801c00u+off,2,v));}
static unsigned rd(unsigned off){uint32_t v;assert(spu_read(h,0x1f801c00u+off,2,&v));return v;}
static void advance_samples(unsigned n){h->steps+=(uint64_t)n*STEPS_PER_SAMPLE;spu_update(h);}
static void reset(void){memset(h,0,sizeof *h);audio_reset();wr(0x1aa,0xc000);}
static unsigned word(unsigned a){return S.ram[a]|(unsigned)S.ram[a+1]<<8;}
int main(void){h=calloc(1,sizeof *h);assert(h);
 reset();wr(6,0x200);wr(0x188,1);assert(!S.v[0].phase);advance_samples(1);assert(!S.v[0].phase);wr(6,0x202);advance_samples(1);assert(S.v[0].phase==1&&S.v[0].addr==0x1010);assert(S.pending_on==0);puts("KON waits for pair boundary and sees current start address PASS");
 wr(0x188,1);wr(0x18c,1);advance_samples(2);assert(S.v[0].phase==1&&S.v[0].env==0);wr(0x18c,1);advance_samples(1);assert(S.v[0].phase!=4);advance_samples(1);assert(S.v[0].phase==4);puts("KOFF/KON arbitration and release boundary PASS");
 reset();wr(0x188,1);wr(0x188,2);wr(0x18a,0x101);advance_samples(2);assert(!S.v[0].phase&&S.v[1].phase&&S.v[16].phase&&!S.v[17].phase);assert(rd(0x18a)==0x101);puts("Halfword replacement, high voice bits, readback PASS");
 reset();wr(0x1ac,4);wr(0x1a4,0x80);wr(0x1aa,0xc040);cd_push(1234,-2345);advance_samples(1);assert(word(0)==1234&&word(0x400)==(uint16_t)-2345);assert(word(0x800)==0&&word(0xc00)==0);assert(rd(0x1ae)&64);assert(h->irq_status&512);advance_samples(255);assert(rd(0x1ae)&0x800);advance_samples(256);assert(!(rd(0x1ae)&0x800)&&S.capture_pos==0);puts("CD capture contents, IRQ9, half status and wrap PASS");
 reset();wr(0x1ac,4);wr(0x1a6,0x200);wr(0x1a8,0x0300);for(int i=0;i<7;i++)wr(0x1a8,0x7777);for(unsigned voice=1;voice<=3;voice+=2){unsigned base=voice*16;wr(base+4,0x1000);wr(base+6,0x200);wr(base+8,15);wr(base+14,0x200);}wr(0x188,10);advance_samples(2);for(int i=0;i<32;i++){unsigned pos=S.capture_pos;advance_samples(1);assert(word(0x800+pos)==(uint16_t)S.v[1].output&&word(0xc00+pos)==(uint16_t)S.v[3].output);}assert(S.v[1].output);puts("Voice 1 and 3 post-envelope capture PASS");
 reset();wr(0x1ac,0);wr(0x1a4,0x80);wr(0x1aa,0xc040);cd_push(1234,5678);advance_samples(1);assert(!word(0)&&!word(0x400)&&!(rd(0x1ae)&64));puts("Unconfigured capture RAM gating PASS");
 reset();wr(0x1ac,4);advance_samples(1);wr(0x188,1);QS q={.ok=1};assert(qs_audio(&q,h));advance_samples(1);assert(S.v[0].phase==1);q.mode=1;q.pos=0;assert(qs_audio(&q,h));q.mode=2;q.pos=0;assert(qs_audio(&q,h));assert(S.pending_on==1&&S.key_phase==1&&S.capture_pos==2&&!S.v[0].phase);h->steps=STEPS_PER_SAMPLE;advance_samples(1);assert(S.v[0].phase==1&&!S.pending_on);free(q.data);puts("Pending KON and capture cursor survive snapshot PASS");
 reset();wr(0x188,1);q=(QS){.ok=1};assert(qs_field(&q,&S,offsetof(struct AudioState,pending_on)));q.mode=2;q.pos=0;assert(qs_audio(&q,h));assert(!S.pending_on&&!S.pending_off&&!S.capture_pos&&!S.key_phase);advance_samples(2);assert(!S.v[0].phase);free(q.data);puts("Legacy audio snapshot does not replay old writes PASS");
 free(h);return 0;}

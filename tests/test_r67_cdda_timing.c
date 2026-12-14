/* Independent CD stream clock and host tail delivery, via real SPU registers. */
#include "../src/audio.c"
#include "audio_queue.h"
#include <assert.h>
static H *h;
static uint64_t count, nonzero;
static int16_t first,last;
static void sink(const int16_t *f,unsigned n,void *user){(void)user;for(unsigned i=0;i<n;i++){if(!count)first=f[2*i];last=f[2*i];if(f[2*i]||f[2*i+1])nonzero++;count++;}}
static void wr(unsigned off,unsigned v){assert(spu_write(h,0x1f801c00+off,2,v));}
static void advance(unsigned n){h->steps+=(uint64_t)n*STEPS_PER_SAMPLE;spu_update(h);}
static void reset(void){memset(h,0,sizeof *h);audio_reset();audio_set_sink(sink,NULL);count=nonzero=0;first=last=0;wr(0x180,0x3fff);wr(0x182,0x3fff);wr(0x1b0,0x7fff);wr(0x1b2,0x7fff);}
static void sector(int16_t x){uint8_t b[2352];for(unsigned i=0;i<2352;i+=4){b[i]=b[i+2]=(uint8_t)x;b[i+1]=b[i+3]=(uint8_t)((uint16_t)x>>8);}audio_cdda_sector(b);}
int main(void){h=calloc(1,sizeof *h);assert(h);
 reset();wr(0x1aa,0);sector(3000);advance(588);assert(S.cd_write==S.cd_read);wr(0x1aa,0xc001);sector(6000);advance(588);audio_submit_pending();assert(count==1176&&nonzero==588&&last>=5997&&last<=6000);puts("Disabled SPU drains CD stream: no delayed stale sector after enable PASS");
 for(unsigned i=0;i<4;i++){reset();wr(0x1aa,(i&1?0x8000:0)|(i&2?0x4000:0)|1);sector(3000);advance(588);audio_submit_pending();assert(count==588&&nonzero==588&&first>=2997&&first<=3000);assert(S.cd_read==S.cd_write);}puts("CD input independent of voice enable/mute bits PASS");
 reset();wr(0x1aa,0xc001);sector(3000);advance(100);audio_submit_pending();assert(count==100&&S.out_len==0);audio_submit_pending();assert(count==100);advance(488);audio_submit_pending();assert(count==588&&nonzero==588);puts("Frame-boundary tail submission: no duplicate or lost generated samples PASS");
 reset();wr(0x1aa,0xc001);wr(6,0x200);wr(0x188,1);advance(2);assert(S.v[0].phase);wr(0x1aa,1);assert(!S.v[0].phase&&!S.v[0].output);sector(3000);advance(588);audio_submit_pending();assert(nonzero==588);puts("Voice disable stops active voices, preserves CD input PASS");
 reset();wr(0x1aa,0xc001);sector(3000);advance(137);QS q={.ok=1};assert(qs_audio(&q,h));advance(451);audio_submit_pending();q.mode=2;q.pos=0;assert(qs_audio(&q,h));h->steps=137*STEPS_PER_SAMPLE;count=nonzero=0;advance(451);audio_submit_pending();assert(count==588&&nonzero==588);free(q.data);puts("Snapshot preserves CD cursor and unsent partial buffer PASS");
 assert(AUDIO_QUEUE_HIGH_BYTES==7056);puts("Host pre-submit queue threshold 40ms instead of 150ms PASS");free(h);return 0;}

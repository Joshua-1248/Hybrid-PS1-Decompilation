/* Independent IRQ and queue regression using production SPU register path. */
#include "../src/audio.c"
#include "audio_queue.h"
#include <assert.h>
static H *h;
static void wr(unsigned off,unsigned v){assert(spu_write(h,0x1f801c00+off,2,v));}
static unsigned rd(unsigned off){uint32_t v;assert(spu_read(h,0x1f801c00+off,2,&v));return v;}
static void reset(void){memset(h,0,sizeof *h);audio_reset();wr(0x1aa,0xc010);}
static void irq(int yes){assert(!!(rd(0x1ae)&64)==yes);assert(!!(h->irq_status&512)==yes);}
static void voice(void){wr(0x1a6,0x200);wr(0x1a8,0x0300);for(int i=0;i<7;i++)wr(0x1a8,0x7777);wr(4,0x1000);wr(6,0x200);wr(14,0x200);wr(8,15);wr(0x188,1);}
struct Queue{unsigned bytes,drain,waits;};
static uint32_t queued(void *p){return ((struct Queue*)p)->bytes;}
static void wait_ms(void *p){struct Queue*q=p;q->waits++;q->bytes=q->bytes>q->drain?q->bytes-q->drain:0;}
int main(void){h=calloc(1,sizeof *h);assert(h);
 reset();wr(0x1a4,0x200);wr(0x1a6,0x200);irq(0);wr(0x1aa,0xc050);irq(1);uint64_t events=audit.irq9;h->irq_status=0;wr(0x1a8,0);assert(rd(0x1ae)&64);assert(!(h->irq_status&512));assert(audit.irq9==events);wr(0x1aa,0xc010);irq(0);wr(0x1a6,0x200);wr(0x1aa,0xc050);irq(1);puts("IRQ enable, latch, CPU acknowledgement and rearm PASS");
 reset();voice();wr(0x1a4,0x201);wr(0x1aa,0xc050);irq(0);h->steps=3*384;spu_update(h);irq(1);puts("Active ADPCM fetch second 8-byte IRQ address PASS");
 reset();voice();h->steps=3*384;spu_update(h);wr(0x1a4,0x201);wr(0x1aa,0xc050);irq(1);puts("Late enable on active block PASS");
 reset();wr(0x1a4,0);wr(0x1a6,0xffff);wr(0x1aa,0xc050);irq(0);for(int i=0;i<4;i++)wr(0x1a8,0);irq(1);puts("Manual transfer wrap PASS");
 for(unsigned direction=0;direction<2;direction++){reset();wr(0x1a4,0x201);wr(0x1a6,0x200);wr(0x1aa,0xc040|(direction?0x20:0x30));irq(0);assert(spu_write(h,0x1f8010c0,4,0));assert(spu_write(h,0x1f8010c4,4,3));assert(spu_write(h,0x1f8010c8,4,0x01000000|direction));irq(1);}puts("DMA4 read and write IRQ PASS");
 struct Queue q={AUDIO_QUEUE_HIGH_BYTES+1764,176,0};assert(audio_queue_room(queued,wait_ms,&q,0));assert(q.waits==11);q=(struct Queue){AUDIO_QUEUE_HIGH_BYTES+1,0,0};assert(!audio_queue_room(queued,wait_ms,&q,0)&&q.waits==32);q=(struct Queue){AUDIO_QUEUE_HIGH_BYTES+1,1000,0};assert(!audio_queue_room(queued,wait_ms,&q,1)&&!q.waits);q=(struct Queue){AUDIO_QUEUE_HIGH_BYTES,0,0};assert(audio_queue_room(queued,wait_ms,&q,0)&&!q.waits);puts("Host audio draining, bounded stall, fast-forward and threshold PASS");free(h);return 0;}

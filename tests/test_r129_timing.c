/* R129: independent clock arithmetic reference and deterministic device trace.
 * Build against either R128 or R129 to compare the complete trace digest. */
#define _POSIX_C_SOURCE 200809L
#include "runtime.h"
#include "runtime_dispatch_guard.h"
#include "audio.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#include <time.h>
static uint32_t rng=0x93e71ab5;
static uint32_t rnd(void){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng;}
static uint64_t hash=UINT64_C(14695981039346656037), samples;
static void mix(uint64_t n){for(unsigned j=0;j<8;j++){hash^=(uint8_t)(n>>(j*8));hash*=UINT64_C(1099511628211);}}
static void sink(const int16_t *p,unsigned n,void *u){(void)u;samples+=n;for(unsigned i=0;i<2*n;i++)mix((uint16_t)p[i]);}
static double sec(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec*1e-9;}
static void trace(H*h){mix(h->steps);mix(h->device_cursor);mix(h->device_steps);mix(h->device_synced);mix(h->clock_remainder);mix(h->video_steps);mix(h->video_line);mix(h->video_phase);mix(h->vblanks);mix(h->irq_status);mix(h->timer1_released);mix(h->timer2_subcycles);mix(h->timer2_fired);for(unsigned i=1;i<=2;i++){mix(h->timer_count[i]);mix(h->timer_mode[i]);mix(h->timer_target[i]);}mix(audio_samples_generated());mix(samples);mix(h->stopped);}
int main(void){H*h=calloc(1,sizeof*h);assert(h);unsigned long checks=0;
 for(unsigned i=0;i<200000;i++){
  uint32_t p=i%31==0?0:(i%31==1?rnd():100+25*(rnd()%29));
  uint64_t delta=(i%7==0)?((uint64_t)rnd()<<32)|rnd():(i%7==1?UINT32_MAX-rnd()%200:rnd()%5000);
  uint32_t rem=(i%5==0)?rnd():rnd()%(p?p:100);
  h->clock_percent=p;h->clock_remainder=rem;h->device_cursor=(uint64_t)rnd()<<32;h->steps=h->device_cursor+delta;h->device_steps=((uint64_t)rnd()<<32)|rnd();
  unsigned divisor=p?p:100;uint64_t expected=h->device_steps;uint32_t remain=rem;
  if(divisor==100)expected+=delta;else{uint64_t r=(delta%divisor)*100+rem;expected+=(delta/divisor)*100+r/divisor;remain=r%divisor;}
  assert(device_now(h)==expected&&h->clock_remainder==remain&&h->device_cursor==h->steps);checks++;
 }
 /* Non-service addresses must not mutate state. Service addresses use a
  * pending load so every recognized handler fails closed before I/O. */
 memset(h,0,sizeof*h);h->ldreg=1;
 unsigned services=0,routechecks=0;for(unsigned region=0;region<2;region++){
  uint32_t start=region?0x80010000u:0,end=region?0x80090000u:0x1000u;
  for(uint32_t pc=start;pc<end;pc+=4){h->pc=pc;h->at=0xabc;h->stopped=0;int actual=platform_dispatch(h);assert(actual==platform_service_entry(pc));if(actual){assert(h->stopped);services++;}else assert(!h->stopped&&h->at==0xabc);routechecks++;}
 }
 assert(services==13);
 /* Deterministic PAL/NTSC, timer sync modes and clock switches, including
  * repeated zero-step synchronization and explicit timer register reads. */
 unsigned traces=0;for(unsigned c=0;c<29;c++)for(unsigned pal=0;pal<2;pal++){
  memset(h,0,sizeof*h);audio_reset();audio_set_sink(sink,NULL);samples=0;h->timing_active=1;h->gpu_display[3]=pal?8:0;clock_set_percent(h,100+25*c);
  for(unsigned i=0;i<4096;i++){
   if(i%257==0){uint32_t mode1=(rnd()%8)|(rnd()&0x100);uint32_t mode2=(rnd()%8)|(rnd()&0x278);mode2&=~0x80u;
    writemem(h,0x1f801114,mode1,2);writemem(h,0x1f801118,rnd()&65535,2);writemem(h,0x1f801124,mode2,2);writemem(h,0x1f801128,rnd()&65535,2);}
   if(i%701==0)clock_set_percent(h,100+25*(rnd()%29));
   h->steps+=i%11==0?0:rnd()%600;timing_sync(h);assert(!h->stopped);
   if(i%97==0){mix(readmem(h,0x1f801114,2));mix(readmem(h,0x1f801124,2));}
   trace(h);traces++;
  }
  audio_submit_pending();trace(h);cdrom_free(h);
 }
 printf("clock arithmetic=%lu route_checks=%u service_entries=%u timing_trace_boundaries=%u digest=%016"PRIx64"\n",checks,routechecks,services,traces,hash);
 /* Small clock advances representative of guest basic blocks; isolate the
  * conversion cost without mixing audio or rendering. */
 for(unsigned p=100;p<=800;p+=175){memset(h,0,sizeof*h);h->clock_percent=p;uint64_t total=0;double t=sec();for(unsigned i=0;i<3000000;i++){h->steps+=i%37;total+=device_now(h);}printf("clock=%u ms=%.3f digest=%016"PRIx64"\n",p,(sec()-t)*1000,total);}
 audio_set_sink(NULL,NULL);free(h);return 0;
}

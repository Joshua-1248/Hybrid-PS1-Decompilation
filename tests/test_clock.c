#include "runtime.h"
#include "audio.h"
#include "pc_menu.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
static unsigned long long samples;
static void sink(const int16_t *v,unsigned n,void *u){(void)v;(void)u;samples+=n;}
int main(void){
 H*h=calloc(1,sizeof *h);assert(h);const uint64_t frame=263*1073;
 for(unsigned p=100;p<=800;p+=25){
  *h=(H){0};audio_reset();uint64_t sample_start=audio_samples_generated();samples=0;audio_set_sink(sink,NULL);h->timing_active=1;clock_set_percent(h,p);
  /* Four nominal frames, divisible by every quarter-step multiplier. */
  uint64_t work=clock_frame_budget(h,frame*4);assert(work==frame*4*p/100);
  while(h->steps<work){uint64_t d=work-h->steps;h->steps+=d>997?997:d;timing_sync(h);}
  assert(!h->stopped);assert(device_now(h)==frame*4);assert(h->vblanks==4);assert(h->video_line==0&&h->video_phase==0);assert(h->timer_count[2]==((frame*8)&65535));assert(audio_samples_generated()-sample_start==frame*4/384);assert(samples==(frame*4/384/1024)*1024);
  uint64_t start=h->steps; writemem(h,0x1f801800,0,1);writemem(h,0x1f801801,1,1);writemem(h,0x1f801800,1,1);
  h->steps=start+12500*p/100-1;assert(!(readmem(h,0x1f801803,1)&7));h->steps++;assert((readmem(h,0x1f801803,1)&7)==3);cdrom_free(h);
 }
 *h=(H){0};audio_reset();h->timing_active=1;clock_set_percent(h,200);h->steps=101;assert(device_now(h)==50);clock_set_percent(h,400);h->steps+=2;assert(device_now(h)==51);clock_set_percent(h,100);h->steps+=1;assert(device_now(h)==52);
 Controls c;controls_defaults(&c);PCMenu m={.open=1,.page=MENU_ENHANCE,.row=1};menu_nav(&m,&c,MENU_RIGHT);assert(m.clock_percent==125);menu_nav(&m,&c,MENU_LEFT);assert(m.clock_percent==100);menu_nav(&m,&c,MENU_LEFT);assert(m.clock_percent==100);m.clock_percent=800;menu_nav(&m,&c,MENU_RIGHT);assert(m.clock_percent==800);menu_nav(&m,&c,MENU_ACCEPT);assert(m.clock_percent==100);
 m.page=MENU_CHEATS;m.row=10;menu_nav(&m,&c,MENU_ACCEPT);assert(m.cheat_pending==(1u<<10));assert(cheat_address[10]==0x800ed0e4);menu_nav(&m,&c,MENU_ACCEPT);assert(!m.cheat_pending);
 free(h);puts("R17: 29 clock multipliers, exact device elapsed time, VBlank, Timer2, SPU sample count, multiplier transition and menu checks PASS");
}

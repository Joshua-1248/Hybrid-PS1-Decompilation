/* R60: sound control/transfer ordering through production register handlers. */
#define _POSIX_C_SOURCE 200809L
#include "../src/audio.c"
#include <assert.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include "pc_options.h"
static H *h;
static unsigned frames, audible;
static void capture(const int16_t *s,unsigned n,void *u){(void)u;frames+=n;for(unsigned i=0;i<n;i++)if(s[2*i]||s[2*i+1])audible++;}
static void wr(unsigned off,unsigned v){assert(spu_write(h,0x1f801c00u+off,2,v));assert(!h->stopped);}
static uint32_t rd(unsigned off){uint32_t v;assert(spu_read(h,0x1f801c00u+off,2,&v));return v;}
static void reset(void){cdrom_free(h);memset(h,0,sizeof *h);audio_reset();audio_set_sink(capture,NULL);frames=audible=0;wr(0x1aa,0xc001);wr(0x180,0x3fff);wr(0x182,0x3fff);wr(0x1b0,0x7fff);wr(0x1b2,0x7fff);}
static void voice(unsigned start,unsigned flags){wr(0x1a6,start&~1u);wr(0x1a8,flags<<8);for(int i=0;i<7;i++)wr(0x1a8,0x7777);wr(0,0x3fff);wr(2,0x3fff);wr(4,0x1000);wr(6,start);wr(8,0x000f);wr(10,0x0010);wr(14,start);wr(0x188,1);}
static void advance(unsigned n){h->steps+=(uint64_t)n*STEPS_PER_SAMPLE;spu_update(h);}
static void cd_cmd(unsigned cmd){assert(cdrom_write(h,0x1f801800,1,0));assert(cdrom_write(h,0x1f801801,1,cmd));assert(!h->stopped);}
int main(void){h=calloc(1,sizeof *h);assert(h);char root[]="/tmp/hybrid-r60-XXXXXX",p[512];assert(mkdtemp(root));snprintf(p,sizeof p,"%s/game",root);assert(!mkdir(p,0700));cdrom_set_root(root);
 reset();for(unsigned i=0;i<2048;i++)cd_push(12000,12000);h->steps=1024*STEPS_PER_SAMPLE;cd_cmd(9);assert(frames==1024&&audible==1024&&S.cd_read==S.cd_write);puts("CD Pause preserves 1024 elapsed audible frames before queue flush PASS");
 reset();voice(0x200,3);wr(0x1a6,0x200);h->steps=1024*STEPS_PER_SAMPLE;assert(spu_write(h,0x1f8010c0u,4,0));assert(spu_write(h,0x1f8010c4u,4,4));assert(spu_write(h,0x1f8010c8u,4,0x01000001));assert(frames==1024&&audible>1000);puts("DMA4 preserves elapsed voice samples before sound RAM overwrite PASS");
 reset();voice(0x201,3);advance(2);assert(S.v[0].addr==0x1000&&S.v[0].repeat_addr==0x1000);h->steps=64*STEPS_PER_SAMPLE;spu_update(h);assert(rd(12)>0);wr(0x18c,1);advance(4);uint32_t clock=S.adsr_clock[0];assert(clock==2048);wr(0x18c,1);advance(2);assert(S.v[0].phase==4&&S.adsr_clock[0]==clock+2048);wr(0x188,1);advance(2);assert(rd(12)==0&&S.v[0].output==0);puts("SPU aligned start/repeat, repeated release, retrigger envelope and output PASS");
 reset();voice(0x200,1);h->steps=64*STEPS_PER_SAMPLE;spu_update(h);assert((rd(0x19c)&1)&&!S.v[0].phase&&!S.v[0].output);wr(0x188,1);advance(2);assert(!(rd(0x19c)&1));puts("SPU one-shot completion and ENDX retrigger PASS");
 /* The guest has legitimate native cooldown/priority gates. Verify the
  * audit distinguishes requests from dispatches and the PC mute preference. */
 for(unsigned mode=0;mode<3;mode++){
  reset();h->pc=0x80069e04u;h->r[29]=0x801fe000u;h->r[31]=RETURN_PC;h->r[4]=0;h->r[5]=1;h->r[6]=mode==1;h->limit=UINT64_MAX;
  pc_options=mode==2?PC_NO_PLAYER_VOICE:0;
  writemem(h,0x800ed1a4u,100,4);writemem(h,0x800ed114u,0,4);
  uint64_t requests=audit.guest_voice_requests[0],dispatches=audit.guest_voice_dispatches[0],muted=audit.guest_voice_muted;
  for(unsigned i=0;i<32&&h->pc!=RETURN_PC;i++){
   uint32_t at=h->pc;h->yield_at=h->steps+1;execute(h,0);assert(!h->stopped);
   if(at==0x8001dd84u)break;
  }
  assert(audit.guest_voice_requests[0]==requests+1&&audit.guest_voice_dispatches[0]==dispatches+(mode==1)&&audit.guest_voice_muted==muted+(mode==2));
 }
 pc_options=0;puts("Original native request/cooldown, forced dispatch and PC mute distinguished PASS");
 cdrom_free(h);audio_set_sink(NULL,NULL);free(h);rmdir(p);rmdir(root);return 0;}

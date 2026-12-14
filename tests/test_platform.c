#include "runtime.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
static void service(H*h,uint32_t v,uint32_t f,uint32_t a,uint32_t b){h->pc=v;h->r[9]=f;h->r[4]=a;h->r[5]=b;h->r[31]=RETURN_PC;assert(platform_dispatch(h));assert(!h->stopped&&h->pc==RETURN_PC);}
int main(void){H*h=calloc(1,sizeof *h);assert(h);h->limit=10000;h->r[2]=0x12345678;
 service(h,0xa0,0x72,0,0);assert(h->cd_bios_detached&&h->r[2]==0x12345678);
 service(h,0xa0,0x56,0,0);assert(h->cd_bios_detached);
 h->irq_enabled=1;service(h,0x8006c990,0,0,0);assert(!h->irq_enabled&&h->r[2]==1&&h->r[4]==1);
 service(h,0x8006c990,0,0,0);assert(!h->irq_enabled&&!h->r[2]);
 service(h,0x8006c9a0,0,0,0);assert(h->irq_enabled&&h->r[4]==2);
 const unsigned regs[12]={31,29,30,16,17,18,19,20,21,22,23,28};for(unsigned i=0;i<12;i++)h->r[regs[i]]=0x11223300+i;
 service(h,0xa0,0x13,0x80160000,0);assert(!h->r[2]);for(unsigned i=0;i<12;i++)assert(readmem(h,0x80160000+i*4,4)==(i==0?RETURN_PC:0x11223300+i));
 service(h,0xb0,0x19,0x80160000,0);assert(h->irq_hook==0x80160000);
 h->pad_clear=1;service(h,0xb0,0x5b,0,0);assert(!h->pad_clear&&h->r[2]==1);
 h->rcnt_clear[3]=1;service(h,0xc0,0xa,3,0);assert(!h->rcnt_clear[3]&&h->r[2]==1);
 writemem(h,0xbf801074,0xffff,2);assert(readmem(h,0x1f801074,2)==0x7ff);h->irq_status=0x7ff;writemem(h,0x1f801070,0xfffe,2);assert(readmem(h,0x1f801070,2)==0x7fe);
 writemem(h,0x1f8010f0,0x33333333,4);assert(readmem(h,0x1f8010f0,4)==0x33333333);
 h->irq_status=0;writemem(h,0x1f8010f4,0x8000,4);assert(h->irq_status==8&&readmem(h,0x1f8010f4,4)==0x80008000);writemem(h,0x1f8010f4,0,4);assert(!h->dicr);
 h->dicr=0x03000000;writemem(h,0x1f8010f4,0x01800000,4);assert(h->dicr==0x02800000); /* pending channel 1 flag, no enabled channel 1 IRQ */
 writemem(h,0x1f801124,0x107,2);writemem(h,0x1f801128,0x1234,2);assert(h->timer_mode[2]==0x107&&h->timer_target[2]==0x1234&&!h->timer_count[2]);
 service(h,0xa0,0x49,0xffffff,0);assert(!h->stopped);
 /* R10 implements polygon packets: ensure a flat triangle starts without stopping. */
 service(h,0xa0,0x49,0x20000000,0);assert(h->gpu_need==4);gpu_reset(h);
 h->stopped=0;assert(readmem(h,0x1f801120,2)==0&&!h->stopped);
 h->stopped=0;h->timing_active=1;h->video_steps=h->steps;h->video_line=239;h->video_phase=0;h->irq_status=0;
 writemem(h,0x1f801114,0x107,4);h->steps+=1072;assert(readmem(h,0x1f801110,4)==0&&!h->vblanks);
 h->steps++;assert(readmem(h,0x1f801110,4)==0&&h->vblanks==1&&h->irq_status==1);
 h->steps+=1073*5;assert(readmem(h,0x1f801110,4)==5);
 writemem(h,0x1f801118,6,2);h->steps+=1073;assert(readmem(h,0x1f801110,2)==6);assert(readmem(h,0x1f801114,2)&0x800);assert(!(readmem(h,0x1f801114,2)&0x800));
 writemem(h,0x1f801110,65535,2);h->steps+=1073;assert(readmem(h,0x1f801110,2)==0);assert(readmem(h,0x1f801114,2)&0x1000);
 h->irq_mask=1;h->irq_enabled=0;assert(!timing_irq(h));h->irq_enabled=1;h->ldreg=2;assert(!timing_irq(h));h->ldreg=0;
 h->pc=0x80010000;h->at=0x80010004;h->hi=0xabcdef01;h->lo=0x12345678;h->cop0_status=0x40000401;
 writemem(h,h->irq_hook,0x8006d918,4);uint32_t before[32];memcpy(before,h->r,sizeof before);assert(timing_irq(h)&&h->irq_active&&!h->irq_enabled&&h->pc==0x8006d918&&h->r[2]==1);assert(!timing_irq(h));
 writemem(h,0x1f801070,0xfffe,2);h->pc=0xb0;h->r[9]=0x17;assert(platform_dispatch(h)&&!h->irq_active&&h->irq_enabled&&h->pc==0x80010000&&h->at==0x80010004&&!memcmp(before,h->r,sizeof before)&&h->hi==0xabcdef01&&h->lo==0x12345678&&h->cop0_status==0x40000401&&!h->irq_status);
 h->pc=0xb0;h->r[9]=0x17;assert(platform_dispatch(h)&&h->stopped&&strstr(h->reason,"outside host IRQ"));
 /* Independent counter 2 /8 target reset and IRQ6 at 4 guest steps/tick. */
 memset(h,0,sizeof *h);h->timing_active=1;h->limit=UINT64_MAX;
 writemem(h,0x1f801128,10,2);writemem(h,0x1f801124,0x258,2);
 h->steps=39;assert(readmem(h,0x1f801120,2)==9&&!(h->irq_status&64));
 h->steps=40;assert(readmem(h,0x1f801120,2)==0&&(h->irq_status&64));
 assert(readmem(h,0x1f801124,2)&0x800);assert(!(readmem(h,0x1f801124,2)&0x800));
 writemem(h,0x1f801070,0xffbf,2);h->steps=80;assert(readmem(h,0x1f801120,2)==0&&(h->irq_status&64));
 puts("Timer 2 divide-by-8, target-reset, repeated IRQ6 and sticky flags passed");
 puts("Timer 1 HBlank progression, sync release, target/overflow flags, IRQ mask and load-delay gating, hook context save/restore, invalid exception return passed");
 puts("Platform checks passed: CD detach, critical sections, setjmp layout, IRQ hook, clear flags, I_STAT/I_MASK, DPCR/DICR, timer setup, GP0 NOP, polygon packet acceptance, Timer 2 register reads");free(h);return 0;}

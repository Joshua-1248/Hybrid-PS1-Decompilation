#include "mdec.h"
/* Host services, not a PlayStation BIOS ROM. Only implemented services may return. */
#include "runtime.h"
#include "pad.h"
#include "runtime_dispatch_guard.h"
int bios_hle(H*,uint32_t,uint32_t);
int krom_read(H*,uint32_t,unsigned,uint32_t*);
#include <string.h>
#include <inttypes.h>
static uint32_t arg(H*h,unsigned n){return n<4?h->r[4+n]:readmem(h,h->r[29]+4*n,4);}
static int guest_string(H*h,uint32_t addr,char*out,size_t cap){for(size_t n=0;n<cap;n++){out[n]=(char)readmem(h,addr+(uint32_t)n,1);if(h->stopped)return 0;if(!out[n])return 1;}stop(h,"unterminated guest string",addr);return 0;}
static uint32_t host_printf(H*h){char fmt[2048],buf[2048];if(!guest_string(h,R(4),fmt,sizeof fmt))return 0;unsigned a=1;uint32_t count=0;for(size_t i=0;fmt[i]&&!h->stopped;i++){
 if(fmt[i]!='%'){fputc(fmt[i],stderr);count++;continue;}
 char c=fmt[++i];if(c=='%'){fputc('%',stderr);count++;continue;}
 unsigned width=0;int zero=c=='0';while(c>='0'&&c<='9'){width=width*10+(unsigned)(c-'0');if(width>1024){stop(h,"unsupported printf width",width);return 0;}c=fmt[++i];}
 if(c=='l')c=fmt[++i]; /* O32 long is 32 bits, not host long. */
 if(!c){stop(h,"unsupported format",R(4));break;}uint32_t x=arg(h,a++);int n=0;
 switch(c){case 's':if(!guest_string(h,x,buf,sizeof buf))return 0;n=(int)strlen(buf);break;
 case 'u':n=snprintf(buf,sizeof buf,zero?"%0*"PRIu32:"%*"PRIu32,(int)width,x);break;
 case 'd':case 'i':n=snprintf(buf,sizeof buf,zero?"%0*"PRId32:"%*"PRId32,(int)width,(int32_t)x);break;
 case 'x':n=snprintf(buf,sizeof buf,zero?"%0*"PRIx32:"%*"PRIx32,(int)width,x);break;
 case 'X':n=snprintf(buf,sizeof buf,zero?"%0*"PRIX32:"%*"PRIX32,(int)width,x);break;
 case 'c':buf[0]=(char)x;n=1;break;default:stop(h,"unsupported printf conversion",(uint32_t)(unsigned char)c);return 0;}
 if((c=='s'||c=='c')&&width>(unsigned)n){for(unsigned pad=width-(unsigned)n;pad;pad--){fputc(' ',stderr);count++;}}
 if(!h->stopped){fwrite(buf,1,(size_t)n,stderr);count+=(uint32_t)n;}}
 return count;
}
/* Deterministic boot timing model: two nominal CPU clocks per diagnostic
 * step, 1073 steps/scanline NTSC or 1084 PAL. Not cycle accurate; timing
 * advances only for the full boot execution path. Timer 1 is the original
 * Psy-Q HBlank-clock counter. Other counter modes remain fail-closed. */
static void timer1_add(H*h,uint32_t n){
 uint32_t m=h->timer_mode[1];if(!n)return;
 if(m&0x00f8u){stop(h,"unsupported Timer 1 IRQ/target mode",m);return;}
 uint32_t old=h->timer_count[1],sum=old+n;
 if((old<h->timer_target[1]&&sum>=h->timer_target[1])||(sum>=65536u&&((sum&65535u)>=h->timer_target[1]||h->timer_target[1]>=old)))h->timer_mode[1]|=0x800;
 if(sum>=65536u)h->timer_mode[1]|=0x1000;
 h->timer_count[1]=sum&65535u;
}
/* Timer 2 runs from the system clock or system clock / 8. The port's
 * existing timebase approximates two system clocks per retired guest step.
 * Target-reset, overflow, repeated and one-shot pulse IRQs are implemented;
 * toggle mode is not needed by Hybrid and remains explicitly unsupported. */
static void timer2_add(H*h,uint64_t delta){
 uint32_t m=h->timer_mode[2];if(!delta)return;
 if((m&1)&&(((m>>1)&3)==0||((m>>1)&3)==3))return;
 if(m&0x80){stop(h,"unsupported Timer 2 toggle IRQ mode",m);return;}
 uint64_t clocks=delta*2+h->timer2_subcycles, ticks=clocks/((m&0x200)?8:1);
 h->timer2_subcycles=(uint32_t)(clocks%((m&0x200)?8:1));if(!ticks)return;
 uint32_t old=h->timer_count[2]&0xffffu,target=h->timer_target[2]&0xffffu;
 uint64_t sum=(uint64_t)old+ticks;int target_hit=0,overflow=0;
 if((m&8)&&target){
  if(old<target){target_hit=sum>=target;h->timer_count[2]=(uint32_t)(target_hit?sum%target:sum);}
  else if(sum>=65536u){overflow=1;sum-=65536u;target_hit=sum>=target;h->timer_count[2]=(uint32_t)(sum%target);}
  else h->timer_count[2]=(uint32_t)sum;
 }else{overflow=sum>=65536u;target_hit=(old<target&&sum>=target)||(overflow&&sum-65536u>=target);h->timer_count[2]=(uint32_t)sum&0xffffu;}
 if(target_hit)h->timer_mode[2]|=0x800u;
 if(overflow)h->timer_mode[2]|=0x1000u;
 if(((target_hit&&(m&0x10))||(overflow&&(m&0x20)))&&((m&0x40)||!h->timer2_fired)){h->irq_status|=1u<<6;h->timer2_fired=1;}
}
/* Convert CPU work to original hardware time. Fractional carry avoids
 * losing time at every AOT block boundary. */
uint64_t device_now(H*h){
 unsigned p=h->clock_percent?h->clock_percent:100;
 uint64_t delta=h->steps-h->device_cursor;
 h->device_cursor=h->steps;
 if(p==100){h->device_steps+=delta;return h->device_steps;}
 /* Typical block deltas fit in 32 bits even after scaling. Avoid two
  * 64-bit divisions; retain the original decomposition for large deltas. */
 if(delta<=(UINT32_MAX-h->clock_remainder)/100u){
  uint32_t scaled=(uint32_t)delta*100u+h->clock_remainder;
  if(scaled<p){h->clock_remainder=scaled;return h->device_steps;}
  h->device_steps+=scaled/p;h->clock_remainder=scaled%p;
  return h->device_steps;
 }
 uint64_t whole=delta/p, rem=(delta%p)*100+h->clock_remainder;
 h->device_steps+=whole*100+rem/p;
 h->clock_remainder=rem%p;
 return h->device_steps;
}
void clock_set_percent(H*h,unsigned p){
 if(p<100||p>800||p%25)return;
 unsigned old=h->clock_percent?h->clock_percent:100;
 if(old==p)return;
 timing_sync(h);
 device_now(h);
 h->clock_remainder=(h->clock_remainder*p)/old;
 h->clock_percent=p;
}
uint64_t clock_frame_budget(H*h,uint64_t nominal){
 unsigned p=h->clock_percent?h->clock_percent:100;
 return nominal*p/100;
}
void timing_sync(H*h){
 if(!h->timing_active||h->stopped)return;
 if(!h->clock_percent&&h->video_steps>h->device_synced)h->device_synced=h->video_steps;
 uint64_t now=device_now(h),delta=now-h->device_synced;h->device_synced=now;h->video_steps=h->steps;
 unsigned pal=(h->gpu_display[3]>>3)&1u, lines=pal?314:263, blank=pal?288:240, period=pal?1084:1073;
 cdrom_update_at(h,now);spu_update(h);timer2_add(h,delta);
 while(delta&&!h->stopped){
  if(h->video_phase>=period)h->video_phase=period-1;
  if(h->video_line>=lines)h->video_line=0;
  unsigned remain=period-h->video_phase;unsigned span=delta<remain?(unsigned)delta:remain;
  unsigned m=h->timer_mode[1],sync=(m>>1)&3, inblank=h->video_line>=blank;
  int counting=!(m&1)||sync==1||(sync==0&&!inblank)||(sync==2&&inblank)||(sync==3&&h->timer1_released);
  if(counting&&!(m&0x100))timer1_add(h,span*2);
  h->video_phase+=span;delta-=span;
  if(h->video_phase==period){h->video_phase=0;if(counting&&(m&0x100))timer1_add(h,1);
   if(++h->video_line>=lines)h->video_line=0;
   if(h->video_line==blank){h->vblanks++;h->irq_status|=1;pad_vblank(h);if((m&1)&&(sync==1||sync==2))h->timer_count[1]=0;if((m&1)&&sync==3)h->timer1_released=1;}
  }
 }
}
/* Deliver the registered Psy-Q hook at an AOT block boundary. Preserve the
 * interrupted CPU context separately; the guest handler acknowledges I_STAT
 * and calls the BIOS ReturnFromException service itself. No fake VSync count. */
static const unsigned saved_regs[12]={31,29,30,16,17,18,19,20,21,22,23,28};
int timing_irq(H*h){
 if(!timing_irq_ready(h))return 0;
 /* BIOS root-counter auto-clear chain runs before the separate Psy-Q
  * exception hook. Preserve the interrupted CPU, do not patch guest input. */
 if((h->irq_status&h->irq_mask&(1u<<6))&&h->rcnt_clear[2]){
  uint32_t regs[32];memcpy(regs,h->r,sizeof regs);uint32_t pc=h->pc,at=h->at,hi=h->hi,lo=h->lo,sr=h->cop0_status,en=h->irq_enabled,ldval=h->ldval;
  h->irq_active=1;h->irq_enabled=0;h->cop0_status&=~1u;h->irq_status&=~(1u<<6);h->irq_counts[6]++;h->irq_deliveries++;
  bios_timer2_event(h);
  if(!h->stopped){memcpy(h->r,regs,sizeof regs);h->pc=pc;h->at=at;h->hi=hi;h->lo=lo;h->cop0_status=sr;h->irq_enabled=en;h->ldreg=0;h->ldval=ldval;h->irq_active=0;}
  return 1;
 }
 if(!h->irq_hook){if(h->irq_hook_reset)return 0; /* default kernel handler after ResetEntryInt: IRQ stays pending */stop(h,"IRQ without registered hook",h->irq_status&h->irq_mask);return 1;}
 { uint32_t pend=h->irq_status&h->irq_mask; for(unsigned b=0;b<11;b++) if(pend&(1u<<b)) h->irq_counts[b]++; }
 if(h->rcnt_clear[3]){stop(h,"unsupported BIOS VBlank auto-clear chain",h->irq_hook);return 1;}
 uint32_t buf[12];for(unsigned i=0;i<12;i++)buf[i]=readmem(h,h->irq_hook+4*i,4);if(h->stopped)return 1;
 memcpy(h->irq_saved,h->r,sizeof h->r);h->irq_pc=h->pc;h->irq_at=h->at;h->irq_hi=h->hi;h->irq_lo=h->lo;h->irq_sr=h->cop0_status;h->irq_enable_saved=h->irq_enabled;
 for(unsigned i=0;i<12;i++){h->r[saved_regs[i]]=buf[i];}
 h->r[2]=1;h->pc=buf[0];h->irq_enabled=0;h->cop0_status&=~1u;h->irq_active=1;h->irq_deliveries++;return 1;
}
/* DMA6 ordering-table clear, manual decrementing channel. Synchronous, with
 * bounds checked before writing. No fake completion for unsupported modes. */
static void otc_start(H*h){
 uint32_t ch=h->otc_dma[2];if((ch&0x11000000u)!=0x11000000u)return;
 if(!(h->dpcr&0x08000000u)||(ch&0x00000703u)!=2){stop(h,"unsupported DMA6 mode",ch);return;}
 uint32_t count=h->otc_dma[1]&65535u;if(!count)count=65536u;
 uint32_t addr=h->otc_dma[0]&0xffffffu;
 if((addr&3)||addr>=RAM_SIZE||count-1>addr/4||(!h->boot_phase&&code_overlap(addr-4*(count-1),4*count))){stop(h,"DMA6 ordering table bounds",addr);return;}
 for(uint32_t i=0;i<count;i++,addr-=4)writemem(h,addr,i+1==count?0xffffffu:addr-4,4);
 if(h->stopped)return;
 h->otc_dma[0]=addr&0xffffffu;h->otc_dma[1]&=0xffff0000u;h->otc_dma[2]&=~0x11000000u;
 uint32_t old=h->dicr;if(old&(1u<<22))h->dicr|=1u<<30;
 if((h->dicr&0x8000u)||((h->dicr&0x800000u)&&((h->dicr>>24)&(h->dicr>>16)&127)))h->dicr|=0x80000000u;
 if(!(old>>31)&&(h->dicr>>31))h->irq_status|=8;
}
int platform_read(H*h,uint32_t a,unsigned n,uint32_t*out){
 uint32_t p=a&0x1fffffffu;
 if((n==2||n==4)&&p>=0x1f801110&&p<=0x1f801118){timing_sync(h);if(p==0x1f801110){*out=h->timer_count[1];return 1;}if(p==0x1f801114){*out=h->timer_mode[1]|0x400;h->timer_mode[1]&=~0x1800u;return 1;}if(p==0x1f801118){*out=h->timer_target[1];return 1;}}
 if((n==2||n==4)&&p>=0x1f801120&&p<=0x1f801128){timing_sync(h);if(p==0x1f801120){*out=h->timer_count[2];return 1;}if(p==0x1f801124){*out=h->timer_mode[2]|0x400;h->timer_mode[2]&=~0x1800u;return 1;}if(p==0x1f801128){*out=h->timer_target[2];return 1;}}
 if((p==0x1f801070||p==0x1f801074)&&(n==2||n==4)){*out=p==0x1f801070?h->irq_status:h->irq_mask;return 1;}
 if(n==4&&p>=0x1f8010e0&&p<=0x1f8010e8){*out=h->otc_dma[(p-0x1f8010e0)/4];return 1;}
 if(n==4&&mdec_read(h,p,out))return 1;
 if(cdrom_read(h,p,n,out)||spu_read(h,p,n,out)||sio_read(h,p,n,out))return 1;
 if(p>=0x1fc00000u&&p<0x1fc80000u)return krom_read(h,p,n,out);
 if((n==4||n==2)&&p>=0x1f801000&&p<0x1f801024&&!(p&3)){*out=h->memctl[(p-0x1f801000)/4];return 1;}
 if(n==4&&p==0x1f801060){*out=h->ram_size_reg;return 1;}
 if(n==4&&gpu_read_port(h,p,out))return 1;
 if((n==1||n==2||n==4)&&p>=0x1f8010f0&&p+n<=0x1f8010f8&&((p&3)+n)<=4){uint32_t mask=n==4?UINT32_MAX:(1u<<(8*n))-1;*out=((p<0x1f8010f4?h->dpcr:h->dicr)>>((p&3)*8))&mask;return 1;}
 return 0;
}
int platform_write(H*h,uint32_t a,unsigned n,uint32_t v){
 uint32_t p=a&0x1fffffffu;
 if((p==0x1f801070||p==0x1f801074)&&(n==2||n==4)){if(p==0x1f801070)h->irq_status&=v;else h->irq_mask=v&0x7ffu;return 1;}
 if(n==4&&p>=0x1f8010e0&&p<=0x1f8010e8){unsigned i=(p-0x1f8010e0)/4;h->otc_dma[i]=i==0?v&0xffffffu:v;if(i==2)otc_start(h);return 1;}
 if(n==4&&mdec_write(h,p,v))return 1;
 if(cdrom_write(h,p,n,v)||spu_write(h,p,n,v)||sio_write(h,p,n,v))return 1;
 /* Memory control (bus delay/size configuration) and RAM size: stored, no timing effect. */
 if((n==4||n==2)&&p>=0x1f801000&&p<0x1f801024&&!(p&3)){h->memctl[(p-0x1f801000)/4]=v;return 1;}
 if(n==4&&p==0x1f801060){h->ram_size_reg=v;return 1;}
 if(n==4&&gpu_write_port(h,p,v))return 1;
 if((n==1||n==2||n==4)&&p>=0x1f8010f0&&p+n<=0x1f8010f8&&((p&3)+n)<=4){
  unsigned shift=(p&3)*8;uint32_t mask=(n==4?UINT32_MAX:(1u<<(8*n))-1)<<shift;uint32_t data=(v<<shift)&mask;
  if(p<0x1f8010f4){h->dpcr=(h->dpcr&~mask)|data;mdec_service(h);return 1;}
  uint32_t old=h->dicr,flags=(old&0x7f000000u)&~data;uint32_t control=((old&~mask)|data)&0x00ff803fu;
  h->dicr=flags|control;if((h->dicr&0x8000u)||((h->dicr&0x800000u)&&((flags>>24)&(h->dicr>>16)&127)))h->dicr|=0x80000000u;
  if(!(old>>31)&&(h->dicr>>31))h->irq_status|=8;
 return 1;
 }
 if((n==2||n==4)&&p>=0x1f801100&&p<=0x1f801128){timing_sync(h);unsigned t=(p-0x1f801100)/16,off=p&15;if(off==0){h->timer_count[t]=v&0xffff;return 1;}if(off==4){h->timer_mode[t]=v&0x3ff;h->timer_count[t]=0;if(t==1)h->timer1_released=0;if(t==2){h->timer2_fired=0;h->timer2_subcycles=0;}return 1;}if(off==8){h->timer_target[t]=v&0xffff;return 1;}}
 return 0;
}
int platform_dispatch(H*h){
 /* _patch_gte installs a ROM exception-handler workaround on hardware. The
  * native AOT backend has no ROM exception handler or asynchronous GTE pipeline.
  * Retain its saved-return-address and interrupt state, not a fake BIOS table.
  * Guest exception handling remains unsupported. */
 if(h->pc==0x8006edc8u||h->pc==0x8006edccu){h->at=h->pc;if(h->ldreg){stop(h,"pending load across GTE patch service",h->pc);return 1;}h->r[1]=0x800a0000u;writemem(h,0x8009e704u,R(31),4);if(!h->stopped){h->gte_patch_active=1;h->irq_enabled=1;h->cop0_status|=1;h->r[4]=2;h->pc=R(31);h->steps++;h->platform_calls++;}return 1;}

 /* libapi pad driver: remove_ChgclrPAD (8006d414), patch_pad (8006d2dc) and
  * send_pad (8006d37c) patch ROM kernel code through the B0 table. There is
  * no ROM here, so each is a native service with the same register and
  * interrupt effects. The BIOS entry points they store for EnablePAD,
  * DisablePAD and SendPAD point at host trap addresses in the unused kernel
  * area (0xC00, 0xC10, 0xC20). */
 if(h->pc==0x8006d414u||h->pc==0x8006d2dcu||h->pc==0x8006d37cu||h->pc==0xc00u||h->pc==0xc10u||h->pc==0xc20u){
  h->at=h->pc;if(h->ldreg){stop(h,"pending load across pad service",h->pc);return 1;}
  switch(h->pc){
  case 0x8006d414u: h->irq_enabled=1;h->cop0_status|=1;break; /* Enter/ExitCriticalSection pair */
  case 0x8006d2dcu: writemem(h,0x8009e6dcu,0xc00u,4);writemem(h,0x8009e6e0u,0xc10u,4);writemem(h,0x8009e6d4u,R(31),4);h->irq_enabled=0;h->cop0_status&=~1u;break; /* leaves interrupts disabled, as the original */
  case 0x8006d37cu: writemem(h,0x8009e6e4u,R(31),4);writemem(h,0x8009e6e8u,0xc20u,4);h->r[2]=0xc20u;h->irq_enabled=1;h->cop0_status|=1;break;
  case 0xc00u: pad_bios_enable(1);break;
  case 0xc10u: pad_bios_enable(0);break;
  case 0xc20u: stop(h,"SendPAD (controller output) not implemented",R(4));return 1;
  }
  if(!h->stopped){h->pc=R(31);h->steps+=4;h->platform_calls++;}return 1;
 }
 /* Retail syscall wrappers at authenticated entry points. Their only syscall
  * effects supported here are interrupt-enable transitions. */
 if(h->pc==0x8006c990u||h->pc==0x8006c9a0u){h->at=h->pc;if(h->ldreg){stop(h,"pending load across critical-section service",h->pc);return 1;}if(h->pc==0x8006c990u){h->r[4]=1;h->r[2]=h->irq_enabled;h->irq_enabled=0;h->cop0_status&=~1u;}else{h->r[4]=2;h->irq_enabled=1;h->cop0_status|=1;}h->pc=R(31);h->steps+=4;h->platform_calls++;return 1;}
 if(h->pc!=0xa0&&h->pc!=0xb0&&h->pc!=0xc0)return 0;
 h->at=h->pc;uint32_t vector=h->pc,fn=R(9);if(h->ldreg){stop(h,"pending load across BIOS service",fn);return 1;}if(vector==0xa0&&fn==0x9d){/* Provisional cold-boot config; not asserted to match a particular BIOS ROM. */writemem(h,R(4),16,4);writemem(h,R(5),4,4);writemem(h,R(6),0x801ffff0,4);}
 else if(vector==0xa0&&fn==0x9f){if(R(4)!=2){stop(h,"unsupported RAM size request",R(4));return 1;} /* RAM is already provisioned at 2 MiB. */}
 else if(vector==0xa0&&fn==0x3f){h->r[2]=host_printf(h);}
 else if((vector==0xb0&&fn==0x3f)||(vector==0xa0&&fn==0x3e)){char buf[2048];if(!R(4))fputs("<NULL>",stderr);else if(guest_string(h,R(4),buf,sizeof buf))fputs(buf,stderr);/* no specified return value */}
 else if(vector==0xa0&&(fn==0x72||fn==0x56)){/* No ROM CD driver exists in the host; record its removal. Void BIOS API. */h->cd_bios_detached=1;}
 else if(vector==0xa0&&fn==0x49){/* GPU_cw forwards to the implemented GP0 command subset. */gpu_write_port(h,0x1f801810,R(4));}
 else if(vector==0xa0&&fn==0x13){for(unsigned i=0;i<12&&!h->stopped;i++)writemem(h,R(4)+4*i,R(saved_regs[i]),4);h->r[2]=0;}
 else if(vector==0xb0&&fn==0x17){if(!h->irq_active){stop(h,"ReturnFromException outside host IRQ",fn);return 1;}memcpy(h->r,h->irq_saved,sizeof h->r);h->pc=h->irq_pc;h->at=h->irq_at;h->hi=h->irq_hi;h->lo=h->irq_lo;h->cop0_status=h->irq_sr;h->irq_enabled=h->irq_enable_saved;h->ldreg=0;h->irq_active=0;h->steps++;h->platform_calls++;return 1;}
 else if(vector==0xb0&&fn==0x19){/* Store the guest jump-buffer address for IRQ delivery. */if(ram_ptr(h,R(4),48)){h->irq_hook=R(4);h->irq_hook_reset=0;}}
 else if(vector==0xb0&&fn==0x5b){uint32_t old=h->pad_clear;h->pad_clear=R(4)!=0;h->r[2]=old;}
 else if(vector==0xc0&&fn==0x0a){if(R(4)>3){stop(h,"invalid root counter selector",R(4));return 1;}uint32_t old=h->rcnt_clear[R(4)];h->rcnt_clear[R(4)]=R(5)!=0;h->r[2]=old;}
 else if(bios_hle(h,vector,fn)){}
 else {fprintf(stderr,"BIOS caller=%08x a0=%08x a1=%08x\n",R(31),R(4),R(5));stop(h,"unimplemented BIOS service (vector/function)",(vector<<16)|fn);return 1;}
 if(!h->stopped){h->pc=R(31);h->steps++;h->platform_calls++;}return 1;
}

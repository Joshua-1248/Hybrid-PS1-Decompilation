#include "runtime.h"
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
static uint32_t seed=0x19a2bcfe;
static uint32_t rng(void){seed=seed*1664525u+1013904223u;return seed;}
static const uint32_t funcs[]={0x8001bdfc,0x80027db4,0x80032dd4,0x8004446c,0x80044560,0x80049158,0x8006a038,0x8006c8b8,0x8006f11c,0x8006f158,0x80082258,0x8004cdd8,0x8004cdf4,0x8004ce10,0x8004ce48,0x8006f210,0x8006f22c,0x8004d038,0x80038ee4,0x80038f40};
static void prepare(H*h,uint32_t a){h->pc=a;h->r[28]=0x8009d054;h->r[31]=RETURN_PC;h->limit=20000;h->r[2]=0x1b2c3d4e;for(int i=0;i<4;i++)h->r[4+i]=rng();for(int i=16;i<24;i++)h->r[i]=rng();if(a==0x80032dd4||a==0x8004d038){writemem(h,0x8009d5a8,1+rng()%32748,4);writemem(h,0x8009d5ac,1+rng()%32142,4);}if(a==0x80038ee4||a==0x80038f40){h->r[4]=0x80160000;h->r[5]=0x80160100;for(unsigned j=0;j<0x200;j++)writemem(h,0x80160000+j,rng()>>24,1);}if(a==0x80049158||a==0x80082258||a==0x8004d038||a==0x8006f210||a==0x8006f22c||(a>=0x8004cdd8&&a<=0x8004ce48)){h->r[4]=0x80160000;for(unsigned j=0;j<128;j++)writemem(h,0x80160000+j,rng()>>24,1);if(a>=0x8004cdd8&&a<=0x8004ce48)writemem(h,0x80160000,(rng()%4==0?0x80160000:0x80160011),4);}}
int main(int argc,char**argv){if(argc!=2)return 2;H*base=calloc(1,sizeof *base),*x=malloc(sizeof *x),*y=malloc(sizeof *y);if(!base||!x||!y||!load_exe(base,argv[1]))return 2;unsigned total=0;for(unsigned i=0;i<sizeof funcs/sizeof *funcs;i++){for(unsigned j=0;j<128;j++){memcpy(x,base,sizeof *x);prepare(x,funcs[i]);memcpy(y,x,sizeof *y);execute(x,0);execute(y,1);if(x->stopped||y->stopped||x->pc!=RETURN_PC||y->pc!=RETURN_PC||x->r[2]!=y->r[2]||x->r[29]!=y->r[29]||x->r[28]!=y->r[28]||memcmp(x->r+16,y->r+16,8*4)||y->c_calls!=1||(i>=18&&y->c_to_aot_calls!=1)){fprintf(stderr,"FAIL %08x case %u v0=%08x/%08x aot=%s native=%s\n",funcs[i],j,x->r[2],y->r[2],x->reason,y->reason);return 1;}
 /* Dead stack spill slots of the recompiled callee need not exist in native C. */
 if(memcmp(x->ram,y->ram,0x1ff000)){fprintf(stderr,"RAM difference %08x case %u\n",funcs[i],j);return 1;}total++;}printf("%08x: 128/128 passed%s\n",funcs[i],i==17?" (translated caller -> native random -> translated caller)":i>=18?" (native C -> translated angle helper -> native C)":"");}printf("%u differential cases passed\n",total);
 memcpy(x,base,sizeof *x);writemem(x,ENTRY,0,4);if(!x->stopped||!strstr(x->reason,"immutable AOT code"))return 1;
 memcpy(x,base,sizeof *x);readmem(x,0x1f801820,4);if(!x->stopped||!strstr(x->reason,"unimplemented memory"))return 1;
 memcpy(x,base,sizeof *x);x->pc=0xa0;x->r[9]=0xa5;x->limit=100;execute(x,1);if(!x->stopped||!strstr(x->reason,"unimplemented BIOS service"))return 1;
 puts("3 fail-closed boundary tests passed");
 /* R9 expected an unsupported CD MMIO stop; R10 implements CD. Check
  * the genuine VBlank path continues through the old blocker instead. */
 memcpy(x,base,sizeof *x);x->timing_active=1;x->limit=UINT64_MAX;x->yield_at=50000000;execute(x,1);
 uint32_t vb=readmem(x,0x80097dcc,4);
 if(x->stopped||x->steps<50000000||!vb||vb>x->vblanks||!x->irq_counts[0]||!x->cd_bios_detached){fprintf(stderr,"Boot regression: %s; steps=%"PRIu64" VBlank callbacks=%u IRQ0=%"PRIu64"\n",x->reason,x->steps,vb,x->irq_counts[0]);return 1;}
 printf("Retail boot passed previous CD_init blocker: %"PRIu64" steps, %"PRIu64" IRQ0 deliveries, guest VBlank callback counter=%u\n",x->steps,x->irq_counts[0],vb);free(base);free(x);free(y);return 0;}

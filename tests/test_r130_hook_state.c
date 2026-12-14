/* Dynamic text-mode returns must bypass the static hook gate, even when the
 * option has been disabled. IRQ and delayed-load states must defer restore. */
#include "runtime_hook_route.h"
#include "pc_options.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
extern void pc_language_text_mode(H*);
static void enter(H*h,uint32_t ret){h->pc=0x8005a27cu;h->r[29]=0x801fe000;h->r[31]=ret;h->r[5]=0x801fd000;strcpy((char*)h->ram+0x1fd000,"\\LEV01\\ENTERJ10.ENC");writemem(h,0x8009e738u,1,4);pc_options=PC_ENGLISH;pc_language_text_mode(h);assert(!readmem(h,0x8009e738u,4));}
static void run(H*h,uint32_t pc){h->pc=pc;h->r[31]=RETURN_PC;h->limit=h->steps+100;h->yield_at=0;execute(h,0);assert(!h->stopped&&h->pc==RETURN_PC);}
int main(int argc,char**argv){assert(argc==2);H*h=calloc(1,sizeof*h);assert(h&&load_exe(h,argv[1]));const uint32_t ret=0x8006c8b8u;assert(!runtime_hook_entry(ret));
 for(unsigned i=0;i<4;i++){enter(h,ret);pc_options=i&1?PC_ENGLISH:0;
  if(i&2){h->irq_active=1;run(h,ret);assert(!readmem(h,0x8009e738u,4));h->irq_active=0;}
  h->ldreg=3;h->ldval=0x12345678;run(h,ret);assert(!readmem(h,0x8009e738u,4)&&h->r[3]==0x12345678&&!h->ldreg);
  run(h,ret);assert(readmem(h,0x8009e738u,4)==1);}
 puts("4 dynamic text-mode returns outside static route, option toggle, IRQ and delayed-load deferral PASS");free(h);return 0;}

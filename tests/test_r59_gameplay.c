/* R59: native map state, persistent settings and actual AOT damage displacement. */
#include "runtime.h"
#include "pc_options.h"
#include "controls.h"
#include "pc_menu.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
extern void pc_extra_begin(H*);
static void tap(H*h,unsigned action){pc_extra_actions=0;pc_extra_begin(h);pc_extra_actions=action;pc_extra_begin(h);}
int main(int argc,char**argv){assert(argc==2);H*h=calloc(1,sizeof *h);assert(h);assert(load_exe(h,argv[1]));h->pc_modern_scope=1;
 pc_options=PC_MODERN;writemem(h,0x8009e904,7,2);writemem(h,0x8009e8cc,0,2);writemem(h,0x8009e8a4,12,2);
 tap(h,PC_MAP_TOGGLE);assert(readmem(h,0x8009e8cc,2)==1&&!readmem(h,0x8009e8a4,2));pc_extra_begin(h);assert(readmem(h,0x8009e8cc,2)==1);
 for(int i=0;i<8;i++)tap(h,PC_MAP_ZOOM_IN);assert(readmem(h,0x8009e904,2)==4);
 for(int i=0;i<8;i++)tap(h,PC_MAP_ZOOM_OUT);assert(readmem(h,0x8009e904,2)==8);
 tap(h,PC_MAP_ZOOM_IN|PC_MAP_ZOOM_OUT);assert(readmem(h,0x8009e904,2)==8);tap(h,PC_MAP_TOGGLE);assert(!readmem(h,0x8009e8cc,2));tap(h,PC_MAP_ZOOM_IN);assert(readmem(h,0x8009e904,2)==8);
 h->pc_modern_scope=0;tap(h,PC_MAP_TOGGLE);assert(!readmem(h,0x8009e8cc,2));
 /* Verify actual native displacement block, not just a synthetic velocity. */
 unsigned cases=0;
 for(int micro=0;micro<2;micro++)for(int mod=0;mod<2;mod++)for(int inv=0;inv<2;inv++){
  pc_no_invincible_pushback=0;writemem(h,0x800ed0e8,inv,4);writemem(h,0x80156ee0,3,4);writemem(h,0x80156ee4,(uint32_t)-2,4);writemem(h,0x80156e44,123,4);pc_no_invincible_pushback=mod;pc_options=micro?PC_MICRO_OPT:0;
  h->pc=0x800275c0;h->r[20]=500;h->r[19]=1000;h->limit=h->steps+10000;
  /* block dispatch yields after the branch; stop at original next block */
  h->yield_at=h->steps+1;execute(h,0);h->yield_at=0;
  assert(!h->stopped&&(h->pc==0x800275e8||h->pc==0x80027618));
  assert(h->r[20]==500u+(mod&&inv?0:3*8192));assert(h->r[19]==1000u+(mod&&inv?0:(uint32_t)(-2*8192)));
  writemem(h,0xa0156ee0,90,4);assert(readmem(h,0x156ee0,4)==(mod&&inv?0:90));assert(readmem(h,0x80156e44,4)==123);assert(readmem(h,0x800ed0e8,4)==(unsigned)inv);cases++;
 }
 Controls c,d;controls_defaults(&c);assert(c.modern[0][21]==46&&c.modern[0][22]==45&&!c.no_invincible_pushback);PCMenu m={.open=1,.page=MENU_MODIFIERS,.row=7};menu_nav(&m,&c,MENU_ACCEPT);assert(c.no_invincible_pushback&&m.dirty);
 c.modern[1][21]=5;c.modern[1][22]=6;char path[128];snprintf(path,sizeof path,"/tmp/hybrid-r59-gameplay-%ld.conf",(long)getpid());assert(controls_save(&c,path)&&controls_load(&d,path));unlink(path);assert(d.no_invincible_pushback&&d.modern[1][21]==5&&d.modern[1][22]==6);
 printf("Map toggle, held edge, zoom bounds, hidden and classic scope; %u native displacement cases; config and menu PASS\n",cases);free(h);return 0;
}

#include "runtime.h"
#include "pc_options.h"
#include <assert.h>
#include <stdlib.h>
extern void pc_extra_begin(H*);
static H*h;
static unsigned rd(unsigned a){return readmem(h,a,4);}
static void w(unsigned a,unsigned v){writemem(h,a,v,4);}
static void frame(unsigned held,unsigned extra){
 pc_modern_actions=held?1u<<11:0;pc_extra_actions=extra;pc_extra_begin(h);
 h->r[19]=pc_modern_pad(pc_modern_actions);h->pc=0x80026f08;h->ldreg=0;
 for(int i=0;h->pc!=0x80027148&&i<50;i++){h->yield_at=h->steps+1;execute(h,0);assert(!h->stopped);}
 assert(h->pc==0x80027148);
}
int main(int argc,char**argv){assert(argc==2);h=calloc(1,sizeof *h);assert(h&&load_exe(h,argv[1]));h->limit=100000;h->r[28]=0x8009d054;pc_options=PC_MODERN;pc_extra_begin(h);h->pc_modern_scope=1;
 for(unsigned i=0;i<24;i++)writemem(h,0x8008968c+44*i+18,0,2);
 for(unsigned i=4;i<=12;i+=4)writemem(h,0x8008968c+44*i+18,1,2);
 w(0x80156dbc,4);w(0x80156d74,-1);w(0x80156d78,0);w(0x80156d80,0);
 frame(0,PC_NEXT_WEAPON);assert(rd(0x80156d74)==8&&rd(0x80156d80)==0&&rd(0x80156dbc)==4);
 frame(0,0);frame(0,PC_NEXT_WEAPON);assert(rd(0x80156d74)==8);w(0x80156dbc,8);w(0x80156d74,-1);frame(0,0);assert(rd(0x80156d74)==12&&rd(0x80156d80)==0);
 w(0x80156dbc,12);w(0x80156d74,-1);frame(0,PC_PREV_WEAPON);assert(rd(0x80156d74)==8&&rd(0x80156d80)==0);puts("Direct next/previous: native pending switch, no menu, skip unavailable, busy queue PASS");
 w(0x80156dbc,8);w(0x80156d74,-1);frame(1,0);assert(rd(0x80156d80)==8&&rd(0x80156f04)==8);
 frame(1,PC_NEXT_WEAPON);assert(rd(0x80156f04)==12&&rd(0x80156d74)==(unsigned)-1&&rd(0x80156dbc)==8);
 frame(1,PC_NEXT_WEAPON);assert(rd(0x80156f04)==12);frame(1,0);frame(1,PC_NEXT_WEAPON);assert(rd(0x80156f04)==4);
 frame(1,0);frame(1,PC_PREV_WEAPON);assert(rd(0x80156f04)==12&&rd(0x80156dbc)==8);
 frame(0,0);assert(rd(0x80156d80)==0&&rd(0x80156d74)==12&&rd(0x80156dbc)==8);puts("Hold select: preview only, wrap and reverse, release commits and closes PASS");
 /* Inactive and immune enemies, zero HP template, dead actor and unrelated pickup. */
 uint32_t a=0x800ee34c;unsigned types[]={92,103,102,50,93,20,92};unsigned flags[]={0x1,0x20000018,0x18,0x1,0x18,0x18,0};int health[]={100,100,0,3000,-5,100,100};
 for(int i=0;i<7;i++){unsigned p=a+124*i;w(p+4,flags[i]);writemem(h,p+0x1a,types[i],2);writemem(h,p+0x48,health[i],2);writemem(h,p+0x4a,10,2);}
 for(int i=0;i<7;i++)assert(pc_enemy_candidate(h,a+124*i)==(i<4));
 h->r[29]=0x801fe000;h->yield_at=0;pc_options=0;h->pc_modern_scope=0;h->kill_pending=1;pc_kill_enemies(h);assert(!h->stopped&&!h->kill_pending);
 for(int i=0;i<7;i++){unsigned p=a+124*i;int hp=(int16_t)readmem(h,p+0x48,2);assert(i<4?hp<0:hp==health[i]);if(i<4)assert((readmem(h,p+4,4)&0x20000018u)==(flags[i]&0x20000018u));else assert(readmem(h,p+4,4)==flags[i]);}
 puts("Kill all: dormant, protected, zero-health and boss candidates; dead and non-hostile untouched PASS");
 free(h);return 0;}

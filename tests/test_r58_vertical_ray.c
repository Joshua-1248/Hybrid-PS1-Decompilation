/* R58: execute actual AOT ray dispatch; never invoke the hook directly. */
#include "runtime.h"
#include "pc_options.h"
#include "vertical_attacks.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
static H *h;
static uint32_t npc_reference[8];
static void put(uint32_t a,uint32_t v){writemem(h,a,v,4);}
static const uint32_t player=0x800ee2d0, npc=0x800ee34c;
static void init(const char *exe,int pitch,unsigned opts,int aa){
 memset(h,0,sizeof *h);assert(load_exe(h,exe));h->r[29]=0x801fe000;h->limit=100000;pc_options=opts;pc_vertical_autoaim=aa;put(0x80156e7c,(uint32_t)pitch);
}
static void until(uint32_t target){
 for(unsigned i=0;i<5000&&h->pc!=target&&!h->stopped;i++){h->yield_at=h->steps+1;execute(h,0);}h->yield_at=0;
 assert(!h->stopped&&h->pc==target);
}
static void ray(const char *exe,unsigned slot,int pitch,unsigned yaw,int aa,int micro,int enabled,int is_player){
 int melee=slot==0||slot==2||slot==3;
 init(exe,pitch,(enabled?PC_VERTICAL_RAY:0)|(micro?PC_MICRO_OPT:0),aa);
 uint32_t sp=h->r[29],who=is_player?player:npc;
 int range=(int16_t)readmem(h,0x8008968c+slot*44+6,2);
 if(melee){
  /* Entire native melee routine prologue and 233-actor search. */
  h->pc=0x80063244;h->r[4]=who;h->r[5]=sp+0x20;h->r[6]=yaw;h->r[7]=slot;h->r[31]=0x800247c0;
  writemem(h,sp+0x20,100,2);writemem(h,sp+0x22,300,2);writemem(h,sp+0x24,200,2);
 }else{
  /* Native projectile target search (post-sector lookup). */
  h->pc=0x80060f38;h->r[30]=100;put(sp+0x78,who);put(sp+0x10c,slot==1?0x80024570:0x8002475c);put(sp+0x80,yaw);put(sp+0x88,slot);put(sp+0x90,200);put(sp+0x98,300);
 }
 /* Native actor records cleared, so no target can redirect the reference ray. */
 for(unsigned i=0;i<233;i++)put(npc+124*i+4,0);
 until(0x8005e444);
 int32_t slope=enabled&&is_player?pc_attack_slope(h):0;
 int32_t sx=(int32_t)readmem(h,0x8008f91cu+4*yaw,4),sz=(int32_t)readmem(h,0x8008f91cu+4*((1024u-yaw)&4095),4);
 sp=h->r[29];assert(h->r[4]==100&&h->r[5]==200);
 /* Native player projectile path probes target visibility first even if its
  * candidate pointer is zero. With the enhancement off, do not bypass that
  * probe or impose the enhanced forward endpoint on it. */
 if(!is_player){
  uint32_t values[]={h->r[4],h->r[5],h->r[6],h->r[7],h->r[31],readmem(h,sp+0x10,4),readmem(h,sp+0x14,4),readmem(h,sp+(melee?0x50:0x68),4)};
  if(!enabled)memcpy(npc_reference,values,sizeof values);else assert(!memcmp(npc_reference,values,sizeof values));return;
 }
 if(!melee&&is_player&&!enabled){assert(h->r[31]==0x800611dcu&&readmem(h,sp+0x40,4)==0);return;}
 if(h->r[6]!=100u+(uint32_t)pc_attack_delta(sx,range)||h->r[7]!=200u+(uint32_t)pc_attack_delta(sz,range))fprintf(stderr,"slot=%u pitch=%d aa=%d micro=%d enabled=%d player=%d range=%d yaw=%u got=%d,%d expected=%d,%d\n",slot,pitch,aa,micro,enabled,is_player,range,yaw,(int)h->r[6],(int)h->r[7],100+pc_attack_delta(sx,range),200+pc_attack_delta(sz,range));
 assert(h->r[6]==100u+(uint32_t)pc_attack_delta(sx,range)&&h->r[7]==200u+(uint32_t)pc_attack_delta(sz,range));
 assert(readmem(h,sp+0x14,4)==300u+(uint32_t)pc_attack_delta(slope,range));
 assert(readmem(h,sp+0x10,4)==300&&readmem(h,sp+0x40,4)==0);
 assert(readmem(h,sp+(melee?0x50:0x68),4)==(uint32_t)slope);
}
int main(int argc,char **argv){assert(argc==2);h=calloc(1,sizeof *h);assert(h);unsigned cases=0;
 unsigned slots[]={0,1,2,3,16,17,18,19,20,21,22,23};
 for(unsigned i=0;i<sizeof slots/sizeof *slots;i++)for(int pitch=-256;pitch<=256;pitch+=256)for(int aa=0;aa<2;aa++)for(int micro=0;micro<2;micro++)for(int enabled=0;enabled<2;enabled++){
  ray(argv[1],slots[i],pitch,1024,aa,micro,enabled,1);cases++;
 }
 for(int aa=0;aa<2;aa++)for(int micro=0;micro<2;micro++){ray(argv[1],16,256,0,aa,micro,0,0);ray(argv[1],16,256,0,aa,micro,1,0);ray(argv[1],0,-256,0,aa,micro,0,0);ray(argv[1],0,-256,0,aa,micro,1,0);cases+=4;}
 printf("%u native actor-search/collision ray cases: projectile/melee manual pitch, both auto-aim states, both AOT policies, disabled and NPC isolation PASS\n",cases);free(h);
}

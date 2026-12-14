/* Exercise original projectile integrator and scratchpad wrapper through
 * the native impact-call boundary, not a synthetic call to the helper. */
#include "runtime.h"
#include "pc_options.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static H *h;
static void w32(uint32_t a,uint32_t v){writemem(h,a,v,4);}
static void w16(uint32_t a,int v){writemem(h,a,(uint32_t)v,2);}
static uint32_t fixed(int n){return (uint32_t)((int64_t)n*65536);}
static void actor(uint32_t a,int x,int z,int bottom,int height,unsigned flags,uint32_t next){w32(a+4,flags);w16(a+0x12,0);w16(a+0x14,x);w16(a+0x16,z);w16(a+0x18,bottom);w16(a+0x1c,8);w16(a+0x56,height);w32(a+0x20,next);}
static void run(const char *exe,int down,int scenario,int use_c){
 memset(h,0,sizeof *h);assert(load_exe(h,exe));h->limit=1000000;h->r[29]=0x801fe000;h->r[28]=0x80100000;w32(h->r[28]+0x1924,1);
 pc_options=PC_VERTICAL_RAY;pc_true_3d=pc_full_vertical_look=1;pc_extra_cheats=0;
 const uint32_t room=0x801575a0,p=0x800ee34c,a=p+124,b=a+124;
 w16(room+0x20,300);w16(room+0x22,100);w32(room+0x60,a);
 int y=200,speed=12800;uint32_t expected=0;int hit=1;
 /* 100-unit travel per native tick, 10-unit projectile radius. */
 switch(scenario){
 case 0: w32(room+0x60,0);break; /* exact surface contact */
 case 1: speed=640;hit=0;w32(room+0x60,0);break; /* no hit */
 case 2: actor(a,50,60,down?270:160,20,16,0);expected=a;break;
 case 3: actor(a,50,60,down?295:125,10,16,b);actor(b,50,60,down?250:175,10,16,0);expected=b;break; /* nearer despite list order */
 case 4: actor(a,50,60,down?350:60,10,16,0);break; /* beyond plane */
 case 5: actor(a,50,60,down?270:160,20,0x800010,0);break; /* excluded actor */
 case 6: actor(a,80,60,down?270:160,20,16,0);break; /* outside radius */
 case 7: actor(a,50,60,down?270:160,20,0x90,0);break; /* deleted */
 case 8: speed=64;hit=0;w32(room+0x60,0);break; /* subunit travel */
 case 9: y=down?299:101;speed=256;w32(room+0x60,0);break; /* crossing plane */
 default: abort(); }
 w32(p+4,8);w32(p+0x24,0x800ee2d0);w16(p+0x12,0);w16(p+0x14,50);w16(p+0x16,60);w16(p+0x18,y);w16(p+0x1c,10);w16(p+0x44,31);w16(p+0x4e,down?speed:-speed);w16(p+0x50,0);w16(p+0x52,0);w16(p+0x6a,7);
 w32(p+0x2c,fixed(50));w32(p+0x30,fixed(60));w32(p+0x34,fixed(y));h->r[19]=p;h->pc=0x80017140;
 unsigned loops=0;while(h->pc!=0x80061d4c&&h->pc!=0x80017718&&!h->stopped&&loops++<1000){h->yield_at=h->steps+1;execute(h,use_c);h->yield_at=0;}
 if(h->stopped||loops>=1000||h->pc!=(hit?0x80061d4c:0x80017718))fprintf(stderr,"down=%d case=%d mode=%d pc=%08x stopped=%d reason=%s steps=%llu\n",down,scenario,use_c,h->pc,h->stopped,h->reason,(unsigned long long)h->steps);
 assert(!h->stopped&&loops<1000);assert(h->pc==(hit?0x80061d4c:0x80017718));
 assert(readmem(h,p+0x44,2)==30&&readmem(h,p+0x6a,2)==8);assert(readmem(h,p+0x2c,4)==fixed(50)&&readmem(h,p+0x30,4)==fixed(60));assert(readmem(h,p+0x34,4)==fixed(y)+(uint32_t)((down?speed:-speed)*512));
 if(hit){assert(h->r[4]==p&&h->r[5]==expected);}
}
/* Native hit/refinement branches use different caller stacks for hitscan
 * and melee. Run both through the original effect allocation boundary. */
static void ray(const char *exe,int down,int melee,int scenario,int use_c){
 memset(h,0,sizeof *h);assert(load_exe(h,exe));h->limit=1000000;uint32_t sp=0x801fe000;h->r[29]=sp;h->r[28]=0x80100000;w32(h->r[28]+0x1924,1);
 pc_options=PC_VERTICAL_RAY;pc_true_3d=pc_full_vertical_look=1;pc_extra_cheats=0;w32(0x80156e7c,down?1024:-1024);
 uint32_t room=0x801575a0,a=0x800ee34c,b=a+124;w16(room+0x20,300);w16(room+0x22,100);w32(room+0x60,0);w16(0x800ee2d0+0x12,0);
 int range=scenario==2?10:200,hit=scenario!=2,y=down?300:100;
 if(scenario==1){w32(room+0x60,a);actor(a,50,60,down?280:140,20,16,b);actor(b,50,60,down?250:170,20,16,0);y=down?238:162;}
 if(melee){h->pc=0x800633d8;w32(sp+0x60,0x800ee2d0);w32(sp+0xd4,0x800247c0);w32(sp+0x68,1024);w32(sp+0x78,50);w32(sp+0x80,60);w32(sp+0x88,200);h->r[23]=range;}
 else{/* Enter original prologue, including real delayed s0 load. */
 h->pc=0x8006039c;h->r[31]=0x80060bd4;h->r[4]=50;h->r[5]=60;h->r[6]=200;h->r[7]=1024;w32(sp+0x10,sp+0x60);w32(sp+0x14,0);w32(sp+0x18,0x800ee2d0);w32(sp+0x1c,10);w32(sp+0x20,range);w32(sp+0x24,1);w32(sp+0x28,8);w32(sp+0x2c,10);sp-=0xe0;
 }
 uint32_t miss=melee?0x800637b0:0x80060aa0;unsigned loops=0;while(h->pc!=0x80033f80&&h->pc!=miss&&!h->stopped&&loops++<1000){h->yield_at=h->steps+1;execute(h,use_c);h->yield_at=0;}
 if(h->stopped||loops>=1000||h->pc!=(hit?0x80033f80:miss))fprintf(stderr,"ray down=%d melee=%d case=%d mode=%d pc=%08x stopped=%d %s\n",down,melee,scenario,use_c,h->pc,h->stopped,h->reason);
 assert(!h->stopped&&loops<1000&&h->pc==(hit?0x80033f80:miss));
 if(hit){assert(h->r[5]==50&&h->r[6]==60&&h->r[7]==(unsigned)(y+12));if(scenario==1)assert(readmem(h,sp+(melee?0x5c:0x78),4)==b);}
}
int main(int argc,char **argv){assert(argc==2);h=calloc(1,sizeof *h);assert(h);for(int c=0;c<2;c++)for(int d=0;d<2;d++)for(int s=0;s<10;s++)run(argv[1],d,s,c);puts("40 native projectile integration/scratchpad/impact boundary cases PASS");for(int c=0;c<2;c++)for(int d=0;d<2;d++)for(int m=0;m<2;m++)for(int s=0;s<3;s++)ray(argv[1],d,m,s,c);puts("24 hitscan/melee native effect or miss boundary cases PASS");free(h);}

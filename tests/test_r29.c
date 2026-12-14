#include "runtime.h"
#include "pc_options.h"
#include "vertical_attacks.h"
#include "micro_dispatch.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
static H *h;
static void put(uint32_t a,uint32_t v){writemem(h,a,v,4);}
static void init(const char*exe){memset(h,0,sizeof *h);assert(load_exe(h,exe));h->r[29]=0x801fe000;h->limit=100000;pc_options=PC_VERTICAL_RAY;}
static void projectile(const char*exe,unsigned slot,uint32_t caller,int pitch){
 init(exe);uint32_t sp=h->r[29];h->pc=0x80061090;h->r[30]=100;h->r[20]=123;
 put(sp+0x78,0x800ee2d0);put(sp+0x10c,caller);put(sp+0x80,0);put(sp+0x88,slot);put(sp+0x90,200);put(sp+0x98,300);
 int range=(int16_t)readmem(h,0x8008968c+slot*44+6,2);put(sp+0xa0,range);put(0x80156e7c,pitch);
 assert(pc_vertical_other_attacks(h));assert(h->pc==0x80061510&&h->r[17]==100&&h->r[16]==200u+range&&h->r[20]==0);
 int32_t y=(int32_t)h->r[19];assert(y==300+pc_attack_delta(pc_attack_slope(h),range));assert(pitch?((y-300)*pitch>0):y==300);
 /* Execute native endpoint-to-ray argument construction, no synthetic ray result. */
 h->yield_at=1;execute(h,0);assert(h->pc==0x8005e444&&!h->stopped&&readmem(h,sp+0x14,4)==(uint32_t)y&&readmem(h,sp+0x40,4)==0);}
static void melee(const char*exe,unsigned slot,int pitch){
 init(exe);uint32_t sp=h->r[29];h->pc=0x800633d8;put(sp+0x60,0x800ee2d0);put(sp+0xd4,0x800247c0);put(sp+0x68,0);put(sp+0x78,100);put(sp+0x80,200);put(sp+0x88,300);put(0x80156e7c,pitch);
 h->r[23]=readmem(h,0x8008968c+slot*44+6,2);int32_t range=h->r[23];assert(pc_vertical_other_attacks(h));assert(h->pc==0x800634f8&&h->r[18]==100&&h->r[19]==200u+range&&h->r[17]==0);
 int32_t y=h->r[16];assert(y==300+pc_attack_delta(pc_attack_slope(h),range));h->yield_at=1;execute(h,0);assert(h->pc==0x8005e444&&!h->stopped&&readmem(h,sp+0x14,4)==(uint32_t)y&&readmem(h,sp+0x40,4)==0);}
/* Exercise the real projectile initialization tail, including the native
 * vertical speed calculation, owner field and timing/weapon bookkeeping. */
static void launch_tail(const char*exe,unsigned slot,int pitch){
 init(exe);uint32_t sp=h->r[29],actor=0x801f8000,weapon=0x8008968c+slot*44;
 put(sp+0x10c,RETURN_PC);put(sp+0x78,0x800ee2d0);put(sp+0x88,slot);put(sp+0xa0,400);put(sp+0x120,12);put(0x80156e7c,pitch);
 writemem(h,actor+0x50,64,2);h->r[2]=actor;h->r[17]=400;h->r[16]=(uint32_t)pc_attack_delta(pc_attack_slope(h),400);h->r[18]=weapon;h->pc=0x80061660;
 execute(h,0);assert(!h->stopped&&h->pc==RETURN_PC);int32_t vertical=(int16_t)readmem(h,actor+0x4e,2);assert(pitch?vertical*pitch>0:vertical==0);assert(readmem(h,actor+0x24,4)==0x800ee2d0&&readmem(h,actor+0x76,1)==slot);
}
int main(int argc,char**argv){assert(argc==2);h=calloc(1,sizeof *h);assert(h);for(int p=-256;p<=256;p+=256){for(unsigned w=16;w<=23;w++){projectile(argv[1],w,0x8002475c,p);launch_tail(argv[1],w,p);}projectile(argv[1],1,0x80024570,p);launch_tail(argv[1],1,p);melee(argv[1],0,p);melee(argv[1],2,p);melee(argv[1],3,p);}init(argv[1]);h->pc=0x80061090;put(h->r[29]+0x78,0x800ee34c);assert(!pc_vertical_other_attacks(h));pc_options=0;assert(!pc_vertical_other_attacks(h));puts("Projectile slots 16–23, Akiko special slot 1, melee slots 0/2/3: native ray arguments and projectile vertical speed at -256/0/+256; NPC/disabled gates PASS");free(h);}

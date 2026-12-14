#include "runtime.h"
#include "pc_options.h"
#include "vertical_attacks.h"
#include "geometry_projection.h"
#include "gpu_window.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static H *h;
static void put(uint32_t a,uint32_t v){writemem(h,a,v,4);}
static void start(const char*exe){memset(h,0,sizeof*h);assert(load_exe(h,exe));h->limit=1000000;h->r[29]=0x801ff000;pc_true_3d=1;pc_full_vertical_look=1;pc_options=PC_WINDOW_3D|PC_VERTICAL_RAY;}
static void sprite(const char*exe,int pitch,int distance,int flip,int micro){
 start(exe);if(!pitch)pc_full_vertical_look=0;if(micro)pc_options|=PC_MICRO_OPT;
 gpu_reset(h);for(int y=0;y<32;y++)for(int x=0;x<32;x++)h->vram[y*1024+640+x]=0x03e0;put(0x1f801810,0xe3000000);put(0x1f801810,0xe4000000|319|(239<<10));
 unsigned p=0x80160020,ot=0x80161000,e=0x80162000,t=0x80101d90;
 put(0x8009e888,p);put(0x8009e860,p+256);put(0x8009e78c,ot);put(ot+128,0xffffff);
 put(e+8,65536);writemem(h,t+14,32,2);writemem(h,t+16,32,2);writemem(h,t+8,0x10a,2);writemem(h,0x80101005,96,1);
 int s=pitch==1024?4096:pitch==-1024?-4096:0,c=pitch?0:4096;
 h->gte_ctrl[0]=4096;h->gte_ctrl[2]=(uint16_t)c|((uint32_t)(uint16_t)-s<<16);h->gte_ctrl[3]=(uint32_t)(uint16_t)s<<16;h->gte_ctrl[4]=c;
 h->gte_ctrl[24]=160<<16;h->gte_ctrl[25]=120<<16;h->gte_ctrl[26]=256;
 writemem(h,e+0x14,0,2);writemem(h,e+0x16,pitch?0:distance,2);writemem(h,e+0x18,32+(pitch?distance*(pitch>0?1:-1):0),2);
 h->r[4]=0;h->r[5]=0;h->r[6]=e;h->r[7]=0x200|(flip?0x2000:0);h->r[31]=RETURN_PC;h->pc=0x8002bae4;
 execute(h,0);assert(!h->stopped&&h->pc==RETURN_PC);assert(readmem(h,0x8009e888,4)==p+40);
 PCVertex header=pc_vertex_read(h,p,readmem(h,p,4));assert(header.invz==PC_GEOMETRY_BILLBOARD_LINK);
 PCVertex a=pc_vertex_read(h,p+8,readmem(h,p+8,4)),b=pc_vertex_read(h,p+16,readmem(h,p+16,4)),d=pc_vertex_read(h,p+24,readmem(h,p+24,4));
 double expect=64.0*256/distance;assert(a.invz==1.0/distance&&b.invz==a.invz&&d.invz==a.invz);assert((flip?a.x-b.x:b.x-a.x)==expect&&d.y-a.y==expect);
 h->at=0;put(0x1f8010f0,0x800);put(0x1f801814,0x04000002);put(0x1f8010a0,p);put(0x1f8010a8,0x01000401);gpu_native_sync(h);assert(!h->stopped);
 unsigned pixels=0;for(unsigned y=0;y<240;y++)for(unsigned x=0;x<320;x++)pixels+=h->vram[y*1024+x]!=0;
 unsigned expected=(unsigned)expect*(unsigned)(expect>240?240:expect);if(pixels!=expected)fprintf(stderr,"pixels=%u expected=%u\n",pixels,expected);assert(pixels==expected);
 printf("sprite pitch=%d depth=%d flip=%d micro=%d size=%.1f PASS\n",pitch,distance,flip,micro,expect);
}
static void endpoint(const char*exe,int pitch,unsigned yaw,int micro){
 start(exe);if(micro)pc_options|=PC_MICRO_OPT;unsigned sp=h->r[29];put(0x80156e7c,pitch);put(sp+0xdc,0x80060bd4);put(sp+0xf8,0x800ee2d0);put(sp+0x104,0);put(sp+0x100,512);put(sp+0x98,yaw);put(sp+0x80,100);put(sp+0x88,200);put(sp+0x90,300);put(sp+0x68,612);put(sp+0x6c,200);h->r[5]=300;h->r[16]=512;h->pc=0x800607a4;h->yield_at=h->steps+1;execute(h,0);assert(!h->stopped&&h->pc==0x8005e444);
 int32_t d[3];pc_attack_full_delta(h,yaw,512,d);assert(h->r[6]==100u+(uint32_t)d[0]&&h->r[7]==200u+(uint32_t)d[2]&&readmem(h,sp+0x14,4)==300u+(uint32_t)d[1]);if(abs(pitch)==1024)assert(h->r[6]==100&&h->r[7]==200&&(int32_t)readmem(h,sp+0x14,4)==300+(pitch>0?512:-512));printf("ray pitch=%d yaw=%u delta=%d,%d,%d PASS\n",pitch,yaw,d[0],d[1],d[2]);
}
static void threshold(const char*exe,int pitch,int full,int enabled){
 start(exe);pc_true_3d=enabled;pc_full_vertical_look=full;put(0x8009e7b8,pitch);h->r[18]=0x801575a0;h->pc=0x80030670;h->yield_at=h->steps+1;execute(h,0);assert(!h->stopped&&h->pc==0x800306c0);assert(h->r[15]==(enabled&&abs(pitch)<=pc_pitch_limit()?0x80101838u:0x801014c8u));printf("room threshold pitch=%d full=%d true3d=%d PASS\n",pitch,full,enabled);
}
int main(int argc,char**argv){assert(argc==2);h=calloc(1,sizeof*h);assert(h);for(int micro=0;micro<2;micro++)for(int pitch=-1024;pitch<=1024;pitch+=1024)for(int depth=64;depth<=256;depth*=2)for(int flip=0;flip<2;flip++)sprite(argv[1],pitch,depth,flip,micro);for(int micro=0;micro<2;micro++)for(int pitch=-1024;pitch<=1024;pitch+=256)for(unsigned yaw=0;yaw<4096;yaw+=1024)endpoint(argv[1],pitch,yaw,micro);for(int enabled=0;enabled<2;enabled++)for(int full=0;full<2;full++)for(int pitch=-341;pitch<=341;pitch++)if(abs(pitch)>=339||pitch==0)threshold(argv[1],pitch,full,enabled);free(h);puts("R138 sprite and endpoint tests PASS");}

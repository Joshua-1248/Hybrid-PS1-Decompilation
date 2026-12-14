#ifndef HYBRID_VERTICAL_ATTACKS_H
#define HYBRID_VERTICAL_ATTACKS_H
#include "runtime.h"
#include <stdlib.h>
#include "pc_options.h"
/* Japanese 5.877: manual camera pitch in 4096 angle units; retail sine table Q16. */
static inline int32_t pc_attack_slope(H *h) {
 int32_t pitch=(int32_t)readmem(h,0x80156e7cu,4);
 int limit=pc_pitch_limit();
 if(pitch>limit)pitch=limit;
 if(pitch< -limit)pitch=-limit;
 int32_t sn=(int32_t)readmem(h,0x8008f91cu+4*((unsigned)pitch&4095),4);
 int32_t cs=(int32_t)readmem(h,0x8008f91cu+4*((1024u-(unsigned)pitch)&4095),4);
 return cs>0?(int32_t)((int64_t)sn*65536/cs):0;
}
static inline int32_t pc_attack_delta(int32_t q16,int32_t distance) {
 return (int32_t)(((int64_t)q16*distance)>>16);
}
/* Full look uses a finite direction vector, not tan(pitch). Preserve the
 * configured attack distance as the 3D length and exact vertical endpoints. */
static inline int pc_attack_full_enabled(void){return pc_true_3d&&pc_full_vertical_look;}
static inline int pc_attack_manual_enabled(void){return (pc_options&PC_VERTICAL_RAY)||pc_attack_full_enabled();}
static inline void pc_attack_full_delta(H*h,unsigned yaw,int32_t distance,int32_t out[3]){
 int32_t pitch=(int32_t)readmem(h,0x80156e7cu,4);
 if(pitch>1024)pitch=1024;if(pitch< -1024)pitch=-1024;
 int32_t sn=(int32_t)readmem(h,0x8008f91cu+4*((unsigned)pitch&4095),4);
 int32_t cs=(int32_t)readmem(h,0x8008f91cu+4*((1024u-(unsigned)pitch)&4095),4);
 if(pitch==1024||pitch==-1024){out[0]=out[2]=0;out[1]=pitch>0?distance:-distance;return;}
 int32_t sy=(int32_t)readmem(h,0x8008f91cu+4*(yaw&4095u),4);
 int32_t cy=(int32_t)readmem(h,0x8008f91cu+4*((1024u-yaw)&4095),4);
 out[0]=(int32_t)((int64_t)sy*cs*distance/4294967296LL);
 out[1]=(int32_t)((int64_t)sn*distance/65536);
 out[2]=(int32_t)((int64_t)cy*cs*distance/4294967296LL);
}
static inline int pc_attack_frame(uint32_t sp,unsigned size) {
 return !(sp&3)&&sp>=0x80010000u&&sp<=0x80200000u-size;
}
/* Shared manual endpoint calculation, preserving native horizontal range.
 * Positive world Y is down. Launch/collision routines retain original speed,
 * gravity, actor and surface checks. No change to NPC shots or placed mines. */
static inline int pc_vertical_other_attacks(H*h){
 if(!pc_attack_manual_enabled()||h->irq_active||h->ldreg)return 0;
 uint32_t sp=h->r[29];
 if(h->pc==0x80061090u&&pc_attack_frame(sp,0x130)&&readmem(h,sp+0x78,4)==0x800ee2d0u){
  uint32_t ret=readmem(h,sp+0x10c,4);
  if(ret!=0x80024570u&&ret!=0x8002475cu)return 0;
  int32_t distance=(int32_t)readmem(h,sp+0xa0,4);
  if(distance<=0||distance>4096)return 0;
  unsigned yaw=readmem(h,sp+0x80,4)&4095u;
  int32_t sx=(int32_t)readmem(h,0x8008f91cu+4*yaw,4);
  int32_t sz=(int32_t)readmem(h,0x8008f91cu+4*((1024u-yaw)&4095),4);
  int32_t slope=pc_attack_slope(h),d[3]={pc_attack_delta(sx,distance),pc_attack_delta(slope,distance),pc_attack_delta(sz,distance)};
  if(pc_attack_full_enabled())pc_attack_full_delta(h,yaw,distance,d);
  h->r[17]=h->r[30]+(uint32_t)d[0];
  h->r[16]=readmem(h,sp+0x90,4)+(uint32_t)d[2];
  h->r[19]=readmem(h,sp+0x98,4)+(uint32_t)d[1];
  h->r[20]=0;writemem(h,sp+0x68,(uint32_t)slope,4);
  h->pc=0x80061510u;return 1;
 }
 if(h->pc==0x800633d8u&&pc_attack_frame(sp,0xf0)&&readmem(h,sp+0x60,4)==0x800ee2d0u&&readmem(h,sp+0xd4,4)==0x800247c0u){
  int32_t distance=(int32_t)h->r[23];if(distance<=0||distance>4096)return 0;
  unsigned yaw=readmem(h,sp+0x68,4)&4095u;
  int32_t sx=(int32_t)readmem(h,0x8008f91cu+4*yaw,4);
  int32_t sz=(int32_t)readmem(h,0x8008f91cu+4*((1024u-yaw)&4095),4);
  int32_t slope=pc_attack_slope(h),d[3]={pc_attack_delta(sx,distance),pc_attack_delta(slope,distance),pc_attack_delta(sz,distance)};
  if(pc_attack_full_enabled())pc_attack_full_delta(h,yaw,distance,d);
  h->r[18]=readmem(h,sp+0x78,4)+(uint32_t)d[0];
  h->r[19]=readmem(h,sp+0x80,4)+(uint32_t)d[2];
  h->r[16]=readmem(h,sp+0x88,4)+(uint32_t)d[1];
  h->r[8]=(uint32_t)distance;h->r[17]=0;
  writemem(h,sp+0x50,(uint32_t)slope,4);
  h->pc=0x800634f8u;return 1;
 }
 /* After the original allocation, initialize full-angle velocity and duration
  * using the original positive speed, before applying the horizontal component.
  * This avoids the old zero-horizontal-distance division/deletion path. */
 if(h->pc==0x80061660u&&pc_attack_full_enabled()&&pc_attack_frame(sp,0x130)&&readmem(h,sp+0x78,4)==0x800ee2d0u){
  uint32_t ret=readmem(h,sp+0x10c,4),a=h->r[2];
  if((ret!=0x80024570u&&ret!=0x8002475cu)||a<0x800ee34cu||a>=0x800ee34cu+233u*124u||(a-0x800ee34cu)%124u)return 0;
  int speed=(int16_t)readmem(h,a+0x50,2),range=(int32_t)readmem(h,sp+0xa0,4),pitch=(int32_t)readmem(h,0x80156e7cu,4);
  if(speed<=0||range<0||range>4096||pitch< -1024||pitch>1024)return 0;
  int32_t sn=(int32_t)readmem(h,0x8008f91cu+4*((unsigned)pitch&4095),4),cs=(int32_t)readmem(h,0x8008f91cu+4*((1024u-(unsigned)pitch)&4095),4);
  int hor=abs(pitch)==1024?0:(int)((int64_t)speed*cs/65536),vert=abs(pitch)==1024?(pitch>0?speed:-speed):(int)((int64_t)speed*sn/65536);
  unsigned slot=readmem(h,sp+0x88,4);if(slot>=24)return 0;
  int nominal=(int16_t)readmem(h,0x8008968cu+44*slot+6,2);
  int life=(range*128+(abs(pitch)==1024?speed-1:0))/speed;if(life<1)life=1;
  writemem(h,a+0x48,readmem(h,sp+0x120,2),2);writemem(h,a+0x76,slot,1);writemem(h,a+0x24,0x800ee2d0u,4);writemem(h,a+0x6a,0,2);
  writemem(h,a+0x4e,vert,2);writemem(h,a+0x50,hor,2);writemem(h,a+0x44,life,2);writemem(h,a+0x1c,10,2);writemem(h,a+0x6e,nominal*128/speed+1,2);
  if(abs(pitch)==1024)writemem(h,a+0x52,readmem(h,sp+0x80,4)&4095,2);
  uint32_t opt=readmem(h,sp+0x128,4);if(opt)writemem(h,a+8,opt,4);h->r[5]=a;h->r[2]=0;h->pc=0x800617c0u;return 1;
 }
 return 0;
}
#endif

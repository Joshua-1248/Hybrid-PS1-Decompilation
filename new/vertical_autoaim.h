#ifndef HYBRID_VERTICAL_AUTOAIM_H
#define HYBRID_VERTICAL_AUTOAIM_H
#include "vertical_attacks.h"
/* Native hitscan acquisition, narrowed to firing direction. Retain native
 * target visibility and collision. Reuse validated slope in forward ray. */
static inline int pc_autoaim_primary(uint32_t ret){return ret==0x80060bd4u||ret==0x80060d38u;}
static inline int pc_autoaim_followup(uint32_t ret){return ret==0x80060db0u||ret==0x80060e30u;}
static inline int pc_shot_autoaim(H*h){
 if(!pc_vertical_autoaim||h->irq_active||h->ldreg)return 0;
 uint32_t sp=h->r[29];
 if(h->pc==0x8006039cu&&pc_attack_frame(sp,0x30)&&readmem(h,sp+0x18,4)==0x800ee2d0u){
  if(!pc_autoaim_primary(h->r[31]))return 0;
  uint32_t ptr=readmem(h,sp+0x10,4);if(!pc_attack_frame(ptr,4))return 0;
  writemem(h,ptr,(pc_options&PC_VERTICAL_RAY)?(uint32_t)pc_attack_slope(h):0u,4);
  writemem(h,sp+0x1c,1,4);writemem(h,sp+0x24,1,4);
 }else if((h->pc==0x8006052cu||h->pc==0x800606f8u||h->pc==0x800606e8u)&&pc_attack_frame(sp,0x110)&&readmem(h,sp+0xf8,4)==0x800ee2d0u){
  uint32_t ret=readmem(h,sp+0xdc,4);if(!pc_autoaim_primary(ret)&&!pc_autoaim_followup(ret))return 0;
  if(h->pc==0x8006052cu&&(!h->r[17]||!readmem(h,sp+0x104,4))){h->r[17]=0;h->pc=0x800606f8u;return 1;}
  if(h->pc==0x800606e8u&&pc_autoaim_primary(ret)&&h->r[17]){
   uint32_t ptr=readmem(h,sp+0xf0,4);if(!pc_attack_frame(ptr,4))return 0;
   int64_t product=(int64_t)(int32_t)h->lo*(int32_t)readmem(h,sp+0x100,4);
   if(product>INT32_MAX||product<INT32_MIN)return 0; /* retain native target endpoint */
   writemem(h,ptr,h->lo,4);h->r[17]=0;writemem(h,sp+0x104,0,4);h->pc=0x800606f8u;return 1;
  }
  if(h->pc==0x800606f8u&&pc_autoaim_primary(ret))writemem(h,sp+0x104,0,4);
 }
 return 0;
}
#endif

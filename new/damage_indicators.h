#ifndef HYBRID_DAMAGE_INDICATORS_H
#define HYBRID_DAMAGE_INDICATORS_H
#include "runtime.h"
#include "pc_options.h"
/* Japanese retail directional HUD counters. Both attack paths set them to
 * 40; player update decrements them; HUD code reads them at 80057e0c/2c/4c.
 * Never change health, damage calculation, or the adjacent flash counter. */
static inline int pc_damage_indicator_address(uint32_t a,unsigned n){
 uint32_t p=a&0x1fffffffu;
 return n==4 && p>=0x156eacu && p<=0x156eb4u && !(p&3u) &&
  (a==p || a==(p|0x80000000u) || a==(p|0xa0000000u));
}
static inline int pc_damage_indicators_hidden(const H*h){
 if(!(pc_options&PC_HIDE_INVINCIBLE_DAMAGE))return 0;
 const uint8_t*p=h->ram+0xed0e8u;
 return (p[0]|p[1]|p[2]|p[3])!=0;
}
static inline int pc_hide_damage_access(const H*h,uint32_t a,unsigned n){
 return (pc_options&PC_HIDE_INVINCIBLE_DAMAGE)&&pc_damage_indicator_address(a,n)&&pc_damage_indicators_hidden(h);
}
/* Clear already-active indicators at the execution boundary, including after
 * Quickload. Subsequent writes/reads are guarded on both AOT paths. */
static inline void pc_clear_damage_indicators(H*h){
 if(!h->stopped&&pc_damage_indicators_hidden(h)){
  for(uint32_t a=0x80156eacu;a<=0x80156eb4u;a+=4)
   if(h->ram[(a&0x1fffffffu)]||h->ram[(a&0x1fffffffu)+1]||h->ram[(a&0x1fffffffu)+2]||h->ram[(a&0x1fffffffu)+3])writemem(h,a,0,4);
 }
}
#endif

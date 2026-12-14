#ifndef HYBRID_PLAYER_MODIFIERS_H
#define HYBRID_PLAYER_MODIFIERS_H
#include "runtime.h"
#include "pc_options.h"
/* Retail JP: two horizontal damage impulses, consumed by 800275c0.
 * No changes to player velocity, health, hit response or enemy motion. */
static inline int pc_pushback_disabled(const H*h){
 const uint8_t*p=h->ram+0xed0e8u;
 return pc_no_invincible_pushback&&(p[0]|p[1]|p[2]|p[3]);
}
static inline int pc_block_damage_pushback(const H*h,uint32_t a,unsigned n){
 uint32_t p=a&0x1fffffffu;
 return n==4&&(p==0x156ee0u||p==0x156ee4u)&&
 (a==p||a==(p|0x80000000u)||a==(p|0xa0000000u))&&pc_pushback_disabled(h);
}
static inline void pc_clear_damage_pushback(H*h){
 if(!h->stopped&&pc_pushback_disabled(h)){
  for(uint32_t a=0x80156ee0u;a<=0x80156ee4u;a+=4){const uint8_t*p=h->ram+(a&0x1fffffffu);if(p[0]|p[1]|p[2]|p[3])writemem(h,a,0,4);}
 }
}
/* Retail select handler at 80025e24 toggles e8cc on a 30-tick hold,
 * and increments the map shift (4..8) on release of a short press.
 * Modern actions replace only this in-game input, not native menu Select. */
static inline void pc_modern_map(H*h,unsigned pressed){
 writemem(h,0x8009e8a4u,0,2); /* clear native Select hold counter */
 uint32_t open=readmem(h,0x8009e8ccu,2);
 if(pressed&PC_MAP_TOGGLE){open^=1;writemem(h,0x8009e8ccu,open,2);}
 unsigned zoom=pressed&(PC_MAP_ZOOM_IN|PC_MAP_ZOOM_OUT);
 if(open&&(zoom==PC_MAP_ZOOM_IN||zoom==PC_MAP_ZOOM_OUT)){
  int shift=(int16_t)readmem(h,0x8009e904u,2);
  if(shift<4||shift>8)shift=7;
  shift+=zoom==PC_MAP_ZOOM_IN?-1:1;
  if(shift<4)shift=4;if(shift>8)shift=8;
  writemem(h,0x8009e904u,(uint32_t)shift,2);
 }
}
#endif

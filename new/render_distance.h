#ifndef HYBRID_RENDER_DISTANCE_H
#define HYBRID_RENDER_DISTANCE_H
#include "runtime.h"
/* Host-only controls; 1..4 are multipliers, 5 removes the corresponding limit.
 * Hooks are restricted to retail JP 5.877 rendering instructions. */
enum { PC_DISTANCE_DEFAULT=1, PC_DISTANCE_UNLIMITED=5 };
extern int pc_draw_distance, pc_fog_distance;
static inline int pc_distance_valid(int n){return n>=1&&n<=5;}
static inline int pc_distance_cycle(int n,int direction){if(!pc_distance_valid(n))n=1;return direction<0?(n==1?5:n-1):(n==5?1:n+1);}
static inline uint32_t pc_distance_register(const H*h,unsigned d,uint32_t original){
 if(d!=2||h->boot_phase||h->irq_active)return original;
 if(pc_draw_distance>1){
  /* Minimum squared horizontal room distance: original LUI 0x0040. */
  if(h->at==0x80065fa0u)return pc_draw_distance==5?0x7fffffffu:0x00400000u*(unsigned)pc_draw_distance*(unsigned)pc_draw_distance;
  /* Model face-distance bands, not projection or sorting depth. */
  if(h->at==0x8002a578u){uint32_t z=pc_draw_distance==5?0:h->r[7]/(unsigned)pc_draw_distance;return (z>32767?32767:z)<<16;}
 }
 /* Black replacement for a textured quad above depth 2000 is the
  * terminal fog shortcut. Retain it at a proportionally farther depth. */
 if(pc_fog_distance>1&&h->at==0x80032aa8u)return pc_fog_distance==5||(int32_t)h->r[2]<=2000*pc_fog_distance;
 return original;
}
static inline uint32_t pc_distance_ir0(const H*h,uint32_t original){
 if((pc_draw_distance<=1&&pc_fog_distance<=1)||h->boot_phase||h->irq_active)return original;
 uint32_t max_fog=4096;
 switch(h->at){
 case 0x80032bf4u:case 0x80032c34u:case 0x80032c70u:case 0x80032cb4u:
 case 0x8002bcf8u:case 0x8002c194u:case 0x8002cb28u:case 0x8002cf50u:
 case 0x8002a5e0u:break;
 /* Fixed model face fade is distance-selected, not ambient lighting.
  * With enhanced fog use the model's actual depth instead of this shortcut. */
 case 0x8002a634u:
  if(pc_fog_distance<=1)return original;
  /* The retail distant-face shortcut is IR0=3700 (0xe74). Do not
   * let a farther fog setting make this same face darker than retail. */
  max_fog=3700;original=h->r[7];break;
 default:return original;
 }
 if(pc_fog_distance==5)return 0;
 int32_t z=(int32_t)original;
 /* A draw-only enhancement must not change the signed near-depth
  * input. Positive newly admitted depths still saturate before the
  * GTE signed-16 register can wrap into a negative cue. */
 if(z<0)return pc_fog_distance==1?original:0;
 z/=pc_fog_distance>1?pc_fog_distance:1;
 return (uint32_t)z>max_fog?max_fog:(uint32_t)z;
}
#endif

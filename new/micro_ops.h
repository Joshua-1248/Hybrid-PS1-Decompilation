#ifndef HYBRID_MICRO_OPS_H
#define HYBRID_MICRO_OPS_H
#include "render_distance.h"
#include "geometry_provenance.h"
#include "geometry_model_tags.h"
#include "geometry_ecd_tags.h"
#include "runtime.h"
#include "pc_options.h"
#include "damage_indicators.h"
#include "movement_modifiers.h"
#include <string.h>
/* Exact R3000A load delay, instruction accounting and fail-closed behavior. */
static inline void micro_tick(H*h,unsigned d,uint32_t v,unsigned l,uint32_t lv){
 if(h->stopped)return;
 if(h->ldreg&&h->ldreg!=d)h->r[h->ldreg]=h->ldval;
 if(d)h->r[d]=pc_distance_register(h,d,v);
 h->ldreg=l;h->ldval=lv;h->steps++;
}
static inline int micro_ram(uint32_t a,unsigned n){
 return (n==1||n==2||n==4)&&!(a&(n-1))&&
 (a<RAM_SIZE||(a>=0x80000000u&&a<0x80000000u+RAM_SIZE)||(a>=0xa0000000u&&a<0xa0000000u+RAM_SIZE));
}
/* Direct ordinary RAM loads only. MMIO, bad addresses and control-specific
 * halfword overrides retain the original runtime implementation. */
static inline uint32_t micro_read(H*h,uint32_t a,unsigned n){
 if(pc_hide_damage_access(h,a,n))return 0;
 if((n==4&&(pc_options&(PC_STRAFE_BACK|PC_STRAFE_FORWARD))&&pc_strafe_read(a,h->at,pc_options))||!micro_ram(a,n)||(n==2&&(pc_options&(PC_MODERN|PC_ALWAYS_RUN))))return readmem(h,a,n);
 const uint8_t*p=h->ram+(a&0x1fffffffu);
 return n==1?p[0]:n==2?(uint32_t)p[0]|(uint32_t)p[1]<<8:
  (uint32_t)p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;
}
/* Generated from the immutable instruction ranges in reference/jp_layout.csv. */
extern const uint32_t micro_code_words[RAM_SIZE/128];
static inline void micro_write(H*h,uint32_t a,uint32_t v,unsigned n){
 if(h->stopped)return;
 if(pc_hide_damage_access(h,a,n))v=0;
 if(!micro_ram(a,n)||(n==4&&pc_saved_cheat_mask&&h->at>=0x8006c2a4u&&h->at<=0x8006c32cu)) {writemem(h,a,v,n);return;}
 uint32_t p=a&0x1fffffffu;
 if(micro_code_words[p>>7]&(1u<<((p>>2)&31))){stop(h,"write to immutable AOT code",a);return;}
 uint32_t word=p&~3u;
 vertex_erase(h,word);
 uint8_t*q=h->ram+p;
 q[0]=(uint8_t)v;
 if(n>=2)q[1]=(uint8_t)(v>>8);
 if(n==4){q[2]=(uint8_t)(v>>16);q[3]=(uint8_t)(v>>24);}
 pc_geometry_note_link(h,a,v,n);
 pc_model_note_copy(h,a,v,n);pc_ecd_note_copy(h,a,v,n);pc_billboard_note_link(h,a,v,n);
}
#undef W
#undef L
#undef T
#define W(n,v) micro_tick(h,n,(uint32_t)(v),0,0)
#define L(n,v) micro_tick(h,0,0,n,(uint32_t)(v))
#define T() micro_tick(h,0,0,0,0)
#define readmem micro_read
#define writemem micro_write
#endif

#ifndef HYBRID_MODEL_PACKET_BRIDGE_H
#define HYBRID_MODEL_PACKET_BRIDGE_H
#include "geometry_projection.h"
#include "vertex_cache.h"
#include "pc_options.h"
#include "model_geometry_policy.h"
/* Source-aware geometry bridge. Both the original MIPS store hooks and
 * semantic C renderer can explicitly identify model packet headers and
 * their source vertices. This adds only host metadata, never guest bytes. */
static inline void pc_model_packet_header(H*h,uint32_t a,uint32_t word){
 if(!(pc_true_3d||(pc_options&PC_GEOMETRY_CRACK_FIX))||h->stopped||h->boot_phase||h->irq_active)return;
 uint32_t p=a&0x1fffffffu;unsigned n=word>>24;
 if((a&3)||p>=RAM_SIZE||n<4||n>12)return;
 vertex_put(h,p,(PCVertex){0,0,pc_legacy_model_hole_repair()&&!pc_full_model_clip()?PC_GEOMETRY_LINK:PC_GEOMETRY_MODEL_LINK,word});
}
static inline void pc_model_packet_vertex(H*h,uint32_t dst,uint32_t source,uint32_t raw){
 if(!pc_capture_projection()||h->stopped||h->boot_phase||h->irq_active)return;
 uint32_t p=dst&0x1fffffffu;
 if((dst&3)||p>=RAM_SIZE||source<0x1f800020u||source>0x1f8003fcu||(source&3))return;
 if(readmem(h,source,4)!=raw||readmem(h,dst,4)!=raw)return;
 PCVertex v=vertex_get(h,source,raw);
 if(!(v.invz>0)&&!((pc_options&PC_GEOMETRY_CRACK_FIX)&&(v.invz==PC_GEOMETRY_SATURATED||pc_model_near_tag(v.invz)))&&!(pc_full_model_clip()&&pc_model_near_tag(v.invz)))return;
 vertex_put(h,p,v);
}
#endif

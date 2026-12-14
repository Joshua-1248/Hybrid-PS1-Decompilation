#ifndef HYBRID_GEOMETRY_PROVENANCE_H
#define HYBRID_GEOMETRY_PROVENANCE_H
#include "runtime.h"
#include "vertex_cache.h"
#include "geometry_projection.h"
#include "pc_options.h"
#include "model_packet_bridge.h"
/* JP 5.877 original ordering-table link writes. Each listed SW writes the
 * primitive's completed DMA header, not the ordering-table slot itself.
 * No depth is inferred: a negative invz on the header means provenance
 * only. Ordinary writes invalidate the marker just like a projection tag. */
static inline int pc_geometry_link_site(const H*h,unsigned n){
 if(n!=4||!(pc_true_3d||(pc_options&PC_GEOMETRY_CRACK_FIX))||h->boot_phase||h->irq_active||
    h->at<0x8002a304u||h->at>=0x80032dd4u)return 0;
 switch(h->at){
 case 0x8002a7c4u:case 0x8002a894u:case 0x8002a9d0u:case 0x8002ab74u:
 case 0x8002ad2cu:case 0x8002ae24u:case 0x8002af64u:case 0x8002b190u:
 case 0x8002b528u:case 0x8002b6e4u:case 0x8002b7e8u:case 0x8002b894u:
 case 0x8002b968u:case 0x8002b9dcu:case 0x8002bf9cu:case 0x8002c350u:
 case 0x8002c608u:case 0x8002cd1cu:case 0x8002d708u:case 0x8002d928u:
 case 0x8002d9bcu:case 0x8002da48u:case 0x8002dad4u:case 0x8002ffbcu:
 case 0x80031fd8u:case 0x80032120u:case 0x800325dcu:case 0x80032b58u:
 case 0x80032d9cu:return 1;
 default:return 0;
 }
}
static inline void pc_geometry_note_link(H*h,uint32_t a,uint32_t word,unsigned n){
 if(!pc_geometry_link_site(h,n))return;
 uint32_t p=a&0x1fffffffu;unsigned count=word>>24;
 if(p>=RAM_SIZE||count<4||count>12)return;
 /* Distinguish original model emitters from room and effect emitters. */
 if(h->at<0x8002b32cu){pc_model_packet_header(h,a,word);return;}
 vertex_put(h,p,(PCVertex){0,0,PC_GEOMETRY_LINK,word});
}
#endif

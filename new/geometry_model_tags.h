#ifndef HYBRID_GEOMETRY_MODEL_TAGS_H
#define HYBRID_GEOMETRY_MODEL_TAGS_H
#include "model_packet_bridge.h"
/* JP model renderer 8002a304: the eight face writers copy SXY from
 * scratchpad to ordering-table primitives. Preserve only those actual
 * source words; no coordinate lookup, inferred Z, or CPU state changes.
 * R86 uses the existing snapshot-compatible tag table. */
static inline int pc_model_scratch_address(uint32_t a){
 return a>=0x1f800020u&&a<=0x1f8003fcu&&!(a&3u);
}
static inline int pc_model_scratch_store(const H*h,uint32_t a,unsigned reg){
 return pc_capture_projection()&&!h->boot_phase&&!h->irq_active&&
  pc_model_scratch_address(a)&&h->r[11]==0x1f800020u&&reg>=12&&reg<=14&&
  h->at==0x8002a558u+4*(reg-12)&&a==h->r[4]+4*(reg-12);
}
static inline void pc_model_note_copy(H*h,uint32_t a,uint32_t raw,unsigned n){
 if(n!=4||!pc_capture_projection()||h->irq_active||h->boot_phase||
    h->r[11]!=0x1f800020u||h->at<0x8002a7ecu||h->at>0x8002b2dcu)return;
 unsigned src,dst,offset,indexed;
 /* Source is either the still-live vertex index or the original scratch
  * pointer. Verify each store's destination as well as its raw bytes. */
 #define COPY(pc,s,d,o,i) case pc:src=s;dst=d;offset=o;indexed=i;break
 switch(h->at){
 COPY(0x8002a7ec,7,4,8,1); COPY(0x8002a800,6,4,12,1); COPY(0x8002a814,25,4,16,1);
 COPY(0x8002a8bc,7,4,8,1); COPY(0x8002a8d0,6,4,12,1); COPY(0x8002a8e4,25,4,16,1); COPY(0x8002a8f8,17,4,20,1);
 COPY(0x8002aa88,7,5,8,0); COPY(0x8002aa94,6,5,16,0); COPY(0x8002aaa0,4,5,24,0);
 COPY(0x8002ac8c,8,5,8,0); COPY(0x8002ac98,7,5,16,0); COPY(0x8002aca4,6,5,24,0); COPY(0x8002acb0,4,5,32,0);
 COPY(0x8002ad54,7,4,8,1); COPY(0x8002ad68,6,4,16,1); COPY(0x8002ad7c,25,4,24,1);
 COPY(0x8002ae4c,7,4,8,1); COPY(0x8002ae60,6,4,16,1); COPY(0x8002ae74,25,4,24,1); COPY(0x8002ae88,17,4,32,1);
 COPY(0x8002b07c,7,4,8,0); COPY(0x8002b088,6,4,20,0); COPY(0x8002b094,5,4,32,0);
 COPY(0x8002b2b8,8,5,8,0); COPY(0x8002b2c4,7,5,20,0); COPY(0x8002b2d0,6,5,32,0); COPY(0x8002b2dc,4,5,44,0);
 default:return;
 }
 #undef COPY
 uint32_t s=h->r[src];
 if(indexed){if(s>=248)return;s=0x1f800020u+s*4;}
 uint32_t p=a&0x1fffffffu;
 if(!pc_model_scratch_address(s)||a!=h->r[dst]+offset||p>=RAM_SIZE||
    a<0x80000000u||a>=0x80200000u||h->r[2]!=raw)return;
 const uint8_t*b=h->scratchpad+(s-0x1f800000u);
 uint32_t word=(uint32_t)b[0]|(uint32_t)b[1]<<8|(uint32_t)b[2]<<16|(uint32_t)b[3]<<24;
 if(word!=raw)return;
 pc_model_packet_vertex(h,a,s,raw);
}
#endif

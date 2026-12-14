/* Retail room subdivision helpers. All temporary vertices live in the original
 * guest stack slots; the fourth halfword is padding and is not interpolated. */
#ifndef ROOM_SUBDIVISION_SHARED_H
#define ROOM_SUBDIVISION_SHARED_H
#include "rendering_draft_shared.h"
static inline void copy_vertex(H*h,uint32_t dst,uint32_t src){
 uint32_t xy=rd(h,src),zp=rd(h,src+4);w32(h,dst,xy);w32(h,dst+4,zp);
}
static inline void midpoint(H*h,uint32_t dst,uint32_t a,uint32_t b){
 for(unsigned i=0;i<6;i+=2)w16(h,dst+i,(s16(h,a+i)+s16(h,b+i))>>1);
}
static inline void center_vertex(H*h,uint32_t dst,uint32_t v){
 for(unsigned i=0;i<6;i+=2)w16(h,dst+i,(s16(h,v+i)+s16(h,v+8+i)+s16(h,v+16+i)+s16(h,v+24+i))>>2);
}
/* Original order: top left, top right, bottom right, bottom left. The
 * in-place copies preserve the original padding and guest stack writes. */
static inline void make_child(H*h,uint32_t q,uint32_t v,unsigned child){
 switch(child){
 case 0:copy_vertex(h,q,v);midpoint(h,q+8,v,v+8);midpoint(h,q+16,v,v+16);center_vertex(h,q+24,v);break;
 case 1:copy_vertex(h,q,q+8);copy_vertex(h,q+8,v+8);copy_vertex(h,q+16,q+24);midpoint(h,q+24,v+8,v+24);break;
 case 2:copy_vertex(h,q,q+16);copy_vertex(h,q+8,q+24);midpoint(h,q+16,v+16,v+24);copy_vertex(h,q+24,v+24);break;
 case 3:copy_vertex(h,q+8,q);copy_vertex(h,q+24,q+16);copy_vertex(h,q+16,v+16);midpoint(h,q,v,v+16);break;
 }
}
static inline int near_vertex(H*h,uint32_t v){for(unsigned i=0;i<4;i++)if(s16(h,v+4+8*i)<160)return 1;return 0;}
static inline int all_behind(H*h,uint32_t v){for(unsigned i=0;i<4;i++)if(s16(h,v+4+8*i)>=0)return 0;return 1;}
static inline void project_three(H*h,uint32_t v){for(unsigned i=0;i<6;i++)gte_write(h,i,0,rd(h,v+4*i));gte_cmd(h,0x00280030);}
static inline void project_fourth(H*h,uint32_t v){gte_write(h,0,0,rd(h,v+24));gte_write(h,1,0,rd(h,v+28));gte_cmd(h,0x00180001);}
static inline uint32_t link_room_packet(H*h,uint32_t p,uint32_t link_pc,uint32_t ot_pc){
 uint32_t ot=rd(h,0x8009e78c),slot=ot+128;
 h->r[5]=ot;h->at=link_pc;w32(h,p,(rd(h,p)&0xff000000u)|(rd(h,slot)&0xffffffu));
 uint32_t result=(rd(h,slot)&0xff000000u)|(p&0xffffffu);h->at=ot_pc;w32(h,slot,result);return result;
}
static inline uint32_t emit_black_room_quad(H*h,uint32_t v,uint32_t link_pc,uint32_t ot_pc){
 project_three(h,v);uint32_t p=rd(h,0x8009e888);w32(h,0x8009e888,p+24);w8(h,p+3,5);w32(h,p+4,0);w8(h,p+7,0x28);
 for(unsigned i=0;i<3;i++)pc_store_sxy(h,p+8+4*i,12+i);
 project_fourth(h,v);pc_store_sxy(h,p+20,14);h->r[4]=p;
 return link_room_packet(h,p,link_pc,ot_pc);
}
#endif

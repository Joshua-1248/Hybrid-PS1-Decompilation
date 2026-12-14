/* Unpromoted semantic reconstruction of JP ASM sections 0x8003abbc
 * (264 bytes) and 0x8005defc (324 bytes). Both use four NCLIP calls
 * with early rejection. Their record layouts and zero-edge rules differ.
 * Not historical compiler matches; no live dispatch integration. */
#include "runtime.h"
static int32_t edge_test(H*h,uint32_t a,uint32_t b,uint32_t point,uint32_t scratch){
 gte_write(h,12,0,a);gte_write(h,14,0,point);gte_write(h,13,0,b);
 gte_cmd(h,0x01400006u);uint32_t result=gte_read(h,24,0);writemem(h,scratch,result,4);return (int32_t)result;
}
static uint32_t packed(H*h,uint32_t p,unsigned x,unsigned y){
 uint32_t a=readmem(h,p+x,2),b=readmem(h,p+y,2);return a|(b<<16);
}
uint32_t quad_edges_strict_draft(H*h,uint32_t quad,uint32_t point_record){
 uint32_t point=packed(h,point_record,20,22),scratch=h->r[29]-24;
 for(unsigned i=0;i<4;i++){
  unsigned j=(i+1)&3;
  uint32_t a=packed(h,quad,16+2*i,24+2*i),b=packed(h,quad,16+2*j,24+2*j);
  if(edge_test(h,a,b,point,scratch)>=0)return 0;
 }
 return 1;
}
uint32_t quad_edges_inclusive_draft(H*h,uint32_t point,uint32_t quad){
 /* Original directed edges are (0,1), (2,0), (3,2), (1,3),
  * in exactly that evaluation order. */
 const unsigned xy[4]={0,8,16,24};const unsigned aidx[4]={0,2,3,1},bidx[4]={1,0,2,3};
 uint32_t scratch=h->r[29]-8;
 for(unsigned i=0;i<4;i++){
  unsigned a=xy[aidx[i]],b=xy[bidx[i]];
  if(edge_test(h,packed(h,quad,a,a+4),packed(h,quad,b,b+4),point,scratch)>0)return 0;
 }
 return 1;
}

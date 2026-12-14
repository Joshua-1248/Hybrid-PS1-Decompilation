/* JP 5.877 gpu_emit_world_line [0x8002e664,0x8002e7fc), 408 bytes.
 * Caller-level C reconstruction, not a matching compiler promotion. The
 * original tests endpoint B's Z only, not endpoint A's; do not 'fix' it.
 * Retain original stack stores, including unused upper VZ halfwords. */
#include "runtime.h"
static void relative_point(H*h,uint32_t p,uint32_t out){
 static const uint32_t origin[3]={0x8009e8c4,0x8009e8c6,0x8009e8ca};
 for(unsigned i=0;i<3;i++)writemem(h,out+2*i,readmem(h,p+2*i,2)-readmem(h,origin[i],2),2);
}
static void project(H*h,uint32_t p,uint32_t xy,uint32_t at){
 gte_write(h,0,0,readmem(h,p,4));gte_write(h,1,0,readmem(h,p+4,4));gte_cmd(h,0x00180001u);
 h->at=at;pc_store_sxy(h,xy,14);
}
uint32_t world_line_draft(H*h,uint32_t a,uint32_t b,uint32_t red,uint32_t green){
 uint32_t sp=h->r[29]-40;h->r[29]=sp;
 uint32_t p=readmem(h,0x8009e888,4),end=readmem(h,0x8009e860,4),blue=readmem(h,sp+56,1),result=0;
 if(p<end){
  relative_point(h,a,sp);relative_point(h,b,sp+8);
  project(h,sp+8,sp+24,0x8002e71c);
  uint32_t depth=gte_read(h,19,0);writemem(h,sp+32,depth,4);
  if((int32_t)depth<81)result=1;
  else{
   project(h,sp,sp+16,0x8002e754);
   p=readmem(h,0x8009e888,4);writemem(h,0x8009e888,p+16,4);
   writemem(h,p+3,3,1);writemem(h,p+7,0x40,1);
   for(unsigned i=0;i<2;i++)writemem(h,p+8+2*i,readmem(h,sp+16+2*i,2),2);
   writemem(h,p+12,readmem(h,sp+24,2),2);
   writemem(h,p+4,red,1);writemem(h,p+5,green,1);writemem(h,p+6,blue,1);
   uint32_t slot=readmem(h,0x8009e78c,4)+128;
   writemem(h,p+14,readmem(h,sp+26,2),2);
   uint32_t old=readmem(h,slot,4);writemem(h,p,(readmem(h,p,4)&0xff000000u)|(old&0xffffffu),4);
   result=(old&0xff000000u)|(p&0xffffffu);writemem(h,slot,result,4);
  }
 }
 h->r[29]=sp+40;return result;
}

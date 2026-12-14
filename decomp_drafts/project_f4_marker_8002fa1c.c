/* JP 5.877 gpu_project_emit_poly_f4_marker, 364 ASM bytes.
 * Semantic draft only, not a historical compiler match or native dispatch. */
#include "runtime.h"
uint32_t project_f4_marker_draft(H*h,uint32_t x,uint32_t z,uint32_t color){
 uint32_t sp=h->r[29]-16;h->r[29]=sp;
 writemem(h,sp,x,2);writemem(h,sp+4,z,2);
 gte_write(h,0,0,readmem(h,sp,4));gte_write(h,1,0,readmem(h,sp+4,4));
 gte_cmd(h,0x00486012u);
 for(unsigned i=0;i<3;i++)writemem(h,sp+8+2*i,gte_read(h,9+i,0),2);
 int sx=(int16_t)readmem(h,sp+8,2),sz=(int16_t)readmem(h,sp+12,2);
 uint32_t result=0;
 if(sx>-160&&sx<160&&(uint16_t)(sz+89)<239){
  uint32_t p=readmem(h,0x8009e888u,4);
  writemem(h,0x8009e888u,p+24,4);
  writemem(h,p+3,5,1);writemem(h,p+7,0x28,1);
  for(unsigned i=0;i<4;i++){
   writemem(h,p+8+i*4,sx+160+2*(i&1),2);
   writemem(h,p+10+i*4,150-sz+2*(i>>1),2);
  }
  writemem(h,p+4,readmem(h,color,4),4);
  uint32_t slot=readmem(h,0x8009e78cu,4)+0x74,old=readmem(h,slot,4);
  writemem(h,p,(readmem(h,p,4)&0xff000000u)|(old&0xffffffu),4);
  result=(old&0xff000000u)|(p&0xffffffu);writemem(h,slot,result,4);
 }
 h->r[29]=sp+16;return result;
}

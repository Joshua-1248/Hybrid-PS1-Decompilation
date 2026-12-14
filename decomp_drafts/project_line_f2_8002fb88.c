/* JP 5.877 gpu_project_emit_line_f2, [8002fb88,8002fd7c), 500 bytes.
 * Unpromoted semantic C: preserve asymmetric original endpoint tests,
 * RAM scratch, GTE state and observed v0. No matching-compiler claim. */
#include "runtime.h"
static void project_line_point(H*h,uint32_t sp,uint32_t point,int x,int z,unsigned shift){
 int px=(int16_t)readmem(h,point,2),pz=(int16_t)readmem(h,point+4,2);
 writemem(h,sp+32,(uint32_t)((px-x)>>shift),2);
 writemem(h,sp+36,(uint32_t)((pz-z)>>shift),2);
 gte_write(h,0,0,readmem(h,sp+32,4));gte_write(h,1,0,readmem(h,sp+36,4));
 gte_cmd(h,0x00486012u);
}
static int32_t abs_mips(int32_t x){return x<0?(int32_t)(0u-(uint32_t)x):x;}
uint32_t project_line_f2_draft(H*h,uint32_t xraw,uint32_t zraw,uint32_t shift_raw,uint32_t p1){
 uint32_t oldsp=h->r[29],sp=oldsp-40;h->r[29]=sp;
 uint32_t p2=readmem(h,oldsp+16,4),r=readmem(h,oldsp+20,1),g=readmem(h,oldsp+24,1),b=readmem(h,oldsp+28,1);
 int x=(int16_t)xraw,z=(int16_t)zraw;unsigned shift=shift_raw&31;
 project_line_point(h,sp,p1,x,z,shift);
 for(unsigned i=0;i<3;i++)writemem(h,sp+i*4,gte_read(h,25+i,0),4);
 project_line_point(h,sp,p2,x,z,shift);
 for(unsigned i=0;i<3;i++)writemem(h,sp+16+i*4,gte_read(h,25+i,0),4);
 int32_t ax=(int32_t)readmem(h,sp,4),az=(int32_t)readmem(h,sp+8,4),bx=(int32_t)readmem(h,sp+16,4),bz=(int32_t)readmem(h,sp+24,4);
 uint32_t ret;
 if(!(abs_mips(ax)<160&&((uint32_t)az+89u)<239u)){
  /* Retail second-endpoint rejection checks x<150, NOT z<150. */
  ret=bx<150;
  if(abs_mips(bx)>=160||!ret)goto done;
  ret=bz< -89;if(ret)goto done;
 }
 uint32_t p=readmem(h,0x8009e888u,4);
 writemem(h,0x8009e888u,p+16,4);writemem(h,p+3,3,1);writemem(h,p+7,0x40,1);
 writemem(h,p+8,(uint32_t)ax+160,2);writemem(h,p+10,150u-(uint32_t)az,2);
 writemem(h,p+12,(uint32_t)bx+160,2);writemem(h,p+4,r,1);writemem(h,p+5,g,1);writemem(h,p+6,b,1);writemem(h,p+14,150u-(uint32_t)bz,2);
 uint32_t slot=readmem(h,0x8009e78cu,4)+0x74,old=readmem(h,slot,4);
 writemem(h,p,(readmem(h,p,4)&0xff000000u)|(old&0xffffffu),4);
 ret=readmem(h,0x8009e75cu,4)+1u;writemem(h,0x8009e75cu,ret,4);writemem(h,slot,(old&0xff000000u)|(p&0xffffffu),4);
 done:h->r[29]=oldsp;return ret;
}

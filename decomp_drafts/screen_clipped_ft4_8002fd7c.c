/* JP 5.877 [0x8002fd7c,0x8002ffdc), 608 original ASM bytes.
 * Semantic host C draft: trivial screen rejection and FT4 ordering-table
 * submission. Not integrated in dispatch; no historical compiler match. */
#include "runtime.h"
void screen_clipped_ft4_draft(H*h,uint32_t uv,uint32_t a,uint32_t b,uint32_t c,uint32_t d){
 uint32_t v[4]={a,b,c,d};
 for(unsigned axis=0;axis<2;axis++){
  unsigned low=0,high=0;int limit=axis?240:320;
  for(unsigned i=0;i<4;i++){int x=(int16_t)readmem(h,v[i]+axis*2,2);low+=x<0;high+=x>=limit;}
  if(low==4||high==4)return;
 }
 uint32_t p=readmem(h,0x8009e888u,4);
 writemem(h,0x8009e888u,p+40,4);
 writemem(h,p+3,9,1);writemem(h,p+7,0x2e,1);
 for(unsigned i=0;i<4;i++){
  writemem(h,p+8+i*8,readmem(h,v[i],2),2);
  writemem(h,p+10+i*8,readmem(h,v[i]+2,2),2);
 }
 writemem(h,p+4,readmem(h,h->r[28]+0x17f8,1),1);
 writemem(h,p+5,readmem(h,0x8009e84d,1),1);
 writemem(h,p+6,readmem(h,0x8009e84e,1),1);
 writemem(h,p+22,readmem(h,uv,2),2);
 writemem(h,p+14,readmem(h,uv+2,2),2);
 uint32_t u0=readmem(h,uv+4,1),u1=readmem(h,uv+6,1),v0=readmem(h,uv+8,1),v1=readmem(h,uv+10,1);
 writemem(h,p+28,u0,1);writemem(h,p+12,u0,1);
 writemem(h,p+36,u1,1);writemem(h,p+20,u1,1);
 writemem(h,p+21,v0,1);writemem(h,p+13,v0,1);
 writemem(h,p+37,v1,1);writemem(h,p+29,v1,1);
 uint32_t slot=readmem(h,0x8009e78c,4)+128,old=readmem(h,slot,4);
 uint32_t header=(readmem(h,p,4)&0xff000000)|(old&0x00ffffff);
 /* Model the same host-side provenance as the original header write. */
 h->at=0x8002ffbcu;writemem(h,p,header,4);
 h->at=0x8002ffd0u;writemem(h,slot,(old&0xff000000)|(p&0x00ffffff),4);
}

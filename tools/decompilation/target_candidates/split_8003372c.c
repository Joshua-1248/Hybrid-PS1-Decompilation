#include "entity_target.h"
void DRAW_FN(ENVARG(list)){
 unsigned i,order=0,count=0;uint32_t e,r,p,idx;
 SHADE_SET(asr(R32(0x8008f91cu+16*sx16(ANGLE_GET())),9)+128);
 if(R32(0x8009e774u))for(i=0;i<ECD_COUNT;i++){e=ecd(i);W32(e+4,R32(e+4)&~0x1000u);}
 for(p=list;!(R16(p)&0x8000u);p+=2,order++){
  r=room(R16(p));W32(r+100,0);W16(r+68,order);
 }
 for(p=list;!(R16(p)&0x8000u);p+=2){
  for(e=R32(room(R16(p))+96);e;e=R32(e+32)){
   if(R32(0x8009e774u)&&count<40){W32(e+4,R32(e+4)|0x1000u);count++;}
   idx=(R32(e+4)&0x4000u)?CALL2(ecd_draw_room,0x800330c4u,e,p):R16(e+18);
   r=room(sx16(idx));W32(e,R32(r+100));W32(r+100,e);
  }
 }
 for(i=0;i<140;i++){
  e=0x800ebd20u+36*i;if(!R8(e+4))continue;
  idx=sx16(R16(e+18));
  if(R16(e+6)){
   p=list+2*sx16(R16(room(idx)+68));
   if(sx16(R16(p))!=idx)continue;
   idx=sx16(CALL2(secondary_draw_room,0x800331e4u,e,p));
  }
  r=room(idx);W32(e,R32(r+100));W32(r+100,e);
 }
}
#ifdef R179_HOST
void r178_build_draw_chains(H*h,uint32_t list,uint32_t gp,R178Call call,void*ctx){r179_host_draw_chains(h,list,gp,call,ctx);}
#endif

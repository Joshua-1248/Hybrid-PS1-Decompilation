#include "entity_target.h"
static __inline__ uint32_t retail_entity_index(uint32_t p){
 uint32_t d=p-ECD_BASE,t=(d*33u)*32u+d;
 t=t*32769u*32u+d;return asr((0u-t)<<14,16);
}
void FLAG_FN(ENVNOGP){
 unsigned i; uint32_t r,n,rec,flags,type,e,list,marker;
 if(!(R32(0x8009e980u)&31u)){
  for(i=0;i<ROOM_COUNT;i++){
   r=room(i);if(!(R32(r+64)&0x400000u))continue;
   for(n=sx16(R16(r+78));!(n>>31);){
    rec=0x800a0b94u+12*n;flags=R16(rec+8);
    if(!(flags&0x400u)&&(flags&0x200u)){
     type=R8(rec);
     for(e=R32(r+96);e;e=R32(e+32)){
      if(sx16(R16(e+26))==type){CALL1(entity_free,0x80033b90u,retail_entity_index(e));break;}
     }
    }
    n=sx16(R16(rec+10));
   }
   W32(r+64,R32(r+64)&~0x400000u);
  }
 }
 for(i=0;i<ECD_COUNT;i++){e=ecd(i);W32(e+4,R32(e+4)&~0x1000u);}
 list=CALL1(room_order,0x8006595cu,sx16(R16(ECD_BASE+18)));marker=0x80151348u;
 for(n=sx16(R16(list));!(n>>31);list+=2,marker++,n=sx16(R16(list))){
  r=room(n);
  if(!R8(marker))for(e=R32(r+96);e;e=R32(e+32))W32(e+4,R32(e+4)|0x1000u);
  if(!(R32(r+64)&0x400000u))CALL2(room_activate,0x800350a8u,r,0);
 }
}

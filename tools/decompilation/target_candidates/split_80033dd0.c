#include "entity_target.h"
void RET_FN(ENV){
 unsigned i; uint32_t e,r,n;
 for(i=0;i<ECD_COUNT;i++){
  e=ecd(i);
  if(!R32(e+4))continue;
  r=CALL2(room_lookup,0x80064090u,sx16(R16(e+20)),sx16(R16(e+22)));
  if((r>>31)&&i){W32(e+4,0);W16(e+26,255);continue;}
  W16(e+18,r);W32(e+32,0);W32(e,0);
 }
 FREE_SET(0);
 for(i=1;i<ECD_COUNT;i++){
  e=ecd(i);
  if(!R32(e+4)||R16(e+26)==255){n=FREE_GET();W16(0x800a09c0u+2*n,i);FREE_SET(n+1);}
 }
 for(i=0;i<ROOM_COUNT;i++){W32(room(i)+96,0);W32(room(i)+100,0);}
 for(i=0;i<ECD_COUNT;i++){
  e=ecd(i);if(!R32(e+4))continue;
  r=room(sx16(R16(e+18)));W32(e+32,R32(r+96));W32(r+96,e);
 }
 for(i=0;i<ECD_COUNT;i++)CALL1(entity_initialize,0x8002104cu,ecd(i));
}

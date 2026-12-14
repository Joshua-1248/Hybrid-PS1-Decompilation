#include "entity_target.h"
uint32_t MOVE_FN(ENVARG2(e,mode)){
 uint32_t scale=sx16(R16(e+68)),angle=sx16(R16(e+82));
 uint32_t amplitude=asr(sx16(R16(e+80))*scale,2);
 uint32_t x=asr(asr(R32(0x8008f91cu+4*angle),4)*amplitude,1);
 uint32_t z=asr(asr(R32(0x8008f91cu+4*((1024-angle)&4095u)),4)*amplitude,1);
 uint32_t dy=sx16(R16(e+78))*scale<<9;
 uint32_t oldroom=R16(e+18),upper=R16(e+88),lower=R16(e+90),saved_y=0,restore_counter=0;
 uint32_t target,d,height,high,minimum,maximum,y,adjust,ret;
 W32(e+44,R32(e+56)+x);W32(e+52,R32(e+64)+dy);W32(e+48,R32(e+60)+z);
 W16(e+24,R16(e+54));W16(e+20,R16(e+46));W16(e+22,R16(e+50));
 if(mode==1){
  target=R32(e+100);saved_y=R32(e+64);restore_counter=sx16(R16(e+86))+1;
  d=CALL2(distance_2d,0x800445e8u,sx16(R16(e+20))-sx16(R16(target+20)),sx16(R16(e+22))-sx16(R16(target+22)));
  height=R32(target+52)-(R32(0x8008fc3cu)*d+0xffd80000u);
  high=asr(height,16);minimum=sx16(R16(e+90))+restore_counter;maximum=sx16(R16(e+88));
  if(slt(high,minimum))height=minimum<<16;
  if(slt(maximum,high))height=maximum<<16;
  y=R32(e+64);W16(e+106,asr(height,16));
  if(slt(height,y))adjust=asr(y-height,16);
  else{adjust=asr(height-y,16);W32(e+52,height);W32(e+64,height);W16(e+24,asr(height,16));}
  W16(e+86,R16(e+86)+adjust);
 }
 ret=CALL1(collision_check,0x800211ccu,e);
 if(mode==1){W16(e+86,restore_counter);W32(e+64,saved_y);}
 W16(e+88,upper);W16(e+90,lower);W16(e+18,oldroom);
 W32(e+44,R32(e+56));W32(e+48,R32(e+60));W32(e+52,R32(e+64));
 W16(e+20,R16(e+58));W16(e+22,R16(e+62));W16(e+24,R16(e+66));
 if(ret&65535u)return 1;
 W32(e+4,R32(e+4)|0x20000u);return 0;
}

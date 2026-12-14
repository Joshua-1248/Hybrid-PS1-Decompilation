#include "r177_packet_emitters.h"
/* Capacity-guarded translucent FT4, texture record stride 20. */
void auto_leaf_80057144(CTX uint32_t x,uint32_t y,uint32_t index,uint32_t intensity){
 uint32_t p,t,u,v,w,height,mode,sw,sh,skew,topx,topy;
 if(R32(PACKET_CURSOR)>=R32(0x8009e860u))return;
 p=allocate_packet(PASS 9,0x2e);t=0x80101d90u+20u*sign16(index);
 u=R16(t+10);v=R16(t+12);w=R16(t+14);height=R16(t+16);
 quad_uv(PASS p,u,v,u+w-1u,v+height-1u);
 mode=R32(0x80156dbcu);y+=sign8(R8(0x80089c64u+mode));
 sw=w*2u;sh=height*2u;
 if((int32_t)mode>=21){sw+=sw>>1;sh+=sh>>1;}
 x-=sw>>1;
 skew=R32(0x80156efcu);intensity-=abs_bits(skew);
 if(intensity&0x8000u)intensity=8;
 y-=sh;skew<<=2;
 topx=x-skew;topy=y+abs_bits(asr1(skew));
 xy(PASS p+8,topx,topy);xy(PASS p+16,topx+sw,topy);
 xy(PASS p+24,x,y+sh);xy(PASS p+32,x+sw,y+sh);
 rgb(PASS p,intensity,intensity,intensity);
 W16(p+14,R16(t+6));W16(p+22,R16(t+8));link_packet(PASS p,124);
}

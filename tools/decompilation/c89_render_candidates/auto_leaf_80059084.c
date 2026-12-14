#include "r177_packet_emitters.h"
/* FT4 plus two vertical border lines, or three at display width 640.
 * gp is explicit because the historical GP-relative CLUT field is not a C argument. */
void auto_leaf_80059084(CTX uint32_t index,uint32_t x,uint32_t y,uint32_t gp){
 uint32_t p=allocate_packet(PASS 9,0x2d),t=0x800a5e40u+8u*index;
 uint32_t w=R8(t+2),height=R8(t+3),u=R8(t),v=R8(t+1);
 uint32_t right,bottom;
 quad_uv(PASS p,u,v,u+w,v+height);
 if(R32(R32(DRAW_CONTEXT)+152)==640)w*=2;
 right=x+w;bottom=y+height;
 xy(PASS p+8,x,y);xy(PASS p+16,right,y);xy(PASS p+24,x,bottom);xy(PASS p+32,right,bottom);
 W16(p+14,R16(gp+0x161c));W16(p+22,R16(t+4));
 line(PASS right-1,y+1,right-1,bottom-1,84,84,84);
 line(PASS right,y+1,right,bottom-1,84,84,84);
 if(R32(R32(DRAW_CONTEXT)+152)==640)line(PASS right+1,y+1,right+1,bottom-1,84,84,84);
 link_packet(PASS p,128);
}

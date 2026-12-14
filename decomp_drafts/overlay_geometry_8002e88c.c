/* JP [8002e88c,8002ef20), 1684 bytes. Original target-overlay geometry:
 * projected point, timed rectangular line effect, then a textured marker.
 * Retained AOT calls for draw-mode state and Psy-Q SetDrawMode. */
#include "rendering_draft_shared.h"
static uint32_t overlay_packet(H*h,unsigned bytes){uint32_t p=rd(h,0x8009e888);w32(h,0x8009e888,p+bytes);return p;}
static uint32_t overlay_link(H*h,uint32_t p){uint32_t ot=rd(h,0x8009e78c)+0x7c;uint32_t prev=rd(h,ot);w32(h,p,(rd(h,p)&0xff000000u)|(prev&0xffffffu));uint32_t next=(prev&0xff000000u)|(p&0xffffffu);w32(h,ot,next);return next;}
static uint32_t overlay_line(H*h,uint32_t r,uint32_t g,int32_t x0,int32_t y0,int32_t x1,int32_t y1){uint32_t p=overlay_packet(h,16);w8(h,p+3,3);w32(h,p+4,0x42000000u|(g<<8)|r);w16(h,p+8,x0);w16(h,p+10,y0);w16(h,p+12,x1);w16(h,p+14,y1);return overlay_link(h,p);}
static int32_t fixed_step(uint32_t n){uint32_t q=n<<16;if((int32_t)q<0)q+=15;return (int32_t)q>>4;}
uint32_t overlay_geometry_draft(H*h,int32_t count,uint32_t entity){
 uint32_t sp=h->r[29]-128,saved[10],ret=0,gp=h->r[28],red=48,green=112;
 for(unsigned i=0;i<8;i++){saved[i]=h->r[16+i];w32(h,sp+88+4*i,saved[i]);}saved[8]=h->r[30];saved[9]=h->r[31];w32(h,sp+120,saved[8]);w32(h,sp+124,saved[9]);h->r[29]=sp;h->r[18]=entity;
 uint32_t bottom=rd(h,rd(h,0x8009e78c)+0x94)-1;
 if(rd(h,0x8009e888)>=rd(h,0x8009e860))goto done;
 uint32_t x,y,z;
 if(entity&&rd(h,entity+4)){
  x=(uint32_t)s16(h,entity+0x14);z=(uint32_t)s16(h,entity+0x16);y=(uint32_t)(s16(h,entity+0x18)-(s16(h,entity+0x56)>>1));
  w16(h,sp+24,x-u16(h,0x8009e8c4));w16(h,sp+28,z-u16(h,0x8009e8ca));w32(h,gp+0x1528,x);w32(h,gp+0x152c,z);w32(h,gp+0x1530,y);w16(h,sp+26,y-u16(h,0x8009e8c6));w32(h,0x8009e8d0,1);
  if(s16(h,entity+0x48)>0){red=60;green=144;}
 }else{
  w16(h,sp+24,rd(h,gp+0x1528)-u16(h,0x8009e8c4));w16(h,sp+28,rd(h,gp+0x152c)-u16(h,0x8009e8ca));w16(h,sp+26,rd(h,gp+0x1530)-u16(h,0x8009e8c6));
 }
 uint32_t timer=rd(h,0x8009e8d0);if((int32_t)timer>=9){timer=0;w32(h,0x8009e8d0,0);}ret=timer+1;if(!timer)goto done;w32(h,0x8009e8d0,ret);
 gte_write(h,0,0,rd(h,sp+24));gte_write(h,1,0,rd(h,sp+28));gte_cmd(h,0x00180001);h->at=0x8002ea1c;pc_store_sxy(h,sp+32,14);uint32_t depth=gte_read(h,19,0);w32(h,sp+40,depth);ret=(int32_t)depth<81;if(ret)goto done;
 int32_t sx=s16(h,sp+32),sy=s16(h,sp+34);if(sx<0){sx=0;w16(h,sp+32,0);}if(sx>=320){sx=319;w16(h,sp+32,319);}if(sy<0){sy=0;w16(h,sp+34,0);}if(sy>(int32_t)bottom){w16(h,sp+34,bottom);sy=s16(h,sp+34);}
 if(count<32){
  int32_t first=count-9,iterations=count<16?count-1:15;
  int32_t dx0=fixed_step(sx),dx1=fixed_step(319u-sx),dy0=fixed_step(sy),dy1=fixed_step(bottom-sy);
  w32(h,sp+48,dx0);w32(h,sp+56,dx1);w32(h,sp+64,dy0);w32(h,sp+72,dy1);
  h->r[4]=0;h->r[16]=red;h->r[17]=green;h->r[23]=iterations;h->r[30]=first;
  if(!call(h,0x8004790c,0x8002eb30))goto done;
  uint32_t left=0,right=319u<<16,top=0,bot=bottom<<16;
  for(int32_t i=0;i<iterations;i++){
   if(i>=first){int32_t l=(int32_t)left>>16,r=(int32_t)right>>16,t=(int32_t)top>>16,b=(int32_t)bot>>16;overlay_line(h,red,green,l,t,l,b);overlay_line(h,red,green,r,t,r,b);overlay_line(h,red,green,l,t,r,t);overlay_line(h,red,green,l,b,r,b);}
   left+=dx0;right-=dx1;top+=dy0;bot-=dy1;
  }
 }
 h->r[16]=red;h->r[17]=green;h->r[4]=1;if(!call(h,0x8004790c,0x8002ed58))goto done;
 ret=(int32_t)rd(h,0x8009e8d0)<3;if(!ret)goto done;
 if(entity&&rd(h,entity+4)&&s16(h,entity+0x48)>0){red+=12;green+=64;}
 uint32_t p=overlay_packet(h,20);w8(h,p+3,4);w32(h,p+4,0x66000000u|(green<<8)|red);uint32_t width=u16(h,0x8010526e),height=u16(h,0x80105270);w16(h,p+8,u16(h,sp+32)-(width>>1)+1);w16(h,p+10,u16(h,sp+34)-(height>>1));w16(h,p+16,width);w16(h,p+18,height);w8(h,p+12,u16(h,0x8010526a));w8(h,p+13,u16(h,0x8010526c));w16(h,p+14,u16(h,0x80105266));overlay_link(h,p);
 p=overlay_packet(h,12);w32(h,sp+16,0);h->r[16]=p;h->r[17]=0xffffff;h->r[18]=0xff000000;h->r[4]=p;h->r[5]=0;h->r[6]=1;h->r[7]=(u16(h,0x80105268)&0xff9f)|0x20;if(!call(h,0x80070bdc,0x8002eeb8))goto done;ret=overlay_link(h,p);
 done:for(unsigned i=0;i<8;i++)h->r[16+i]=saved[i];h->r[30]=saved[8];h->r[31]=saved[9];h->r[29]=sp+128;return ret;
}

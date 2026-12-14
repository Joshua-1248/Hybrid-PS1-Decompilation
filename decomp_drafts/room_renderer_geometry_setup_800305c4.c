/* Partial visible-room renderer, retail JP [800305c4,80030884).
 * The entry path has already selected the room and updated lighting.
 * Scratchpad layout is preserved for the original subdivision helpers. */
#include "renderer_entry_shared.h"
#define S 0x1f800000u
uint32_t room_renderer_geometry_setup_draft(H*h){
 uint32_t *r=h->r,sp=r[29],gp=r[28],room=r[18];
 w32(h,S+0x140,rd(h,0x8008a3c4+4u*(uint32_t)s16(h,0x8009e824)));
 w32(h,S+0x134,u8(h,room+57));w32(h,S+0x138,u8(h,room+58));
 w16(h,sp+24,rd(h,0x8009e7b8));w16(h,sp+26,0);w16(h,sp+28,0);
 r[4]=sp+24;r[5]=sp+32;r[17]=0;
 if(!call(h,0x8006e8ac,0x80030624))return h->pc;
 uint32_t y0=s16(h,room+32)-s16(h,0x8009e8c6),y1=s16(h,room+34)-s16(h,0x8009e8c6);
 w32(h,gp+0x1550,y0);w32(h,gp+0x1554,y1);
 for(unsigned i=0;i<4;i++){w16(h,r[22]+8*i+2,y0);w16(h,S+0xb4+8*i+2,y1);}
 r[15]=0x801014c8;renderer_matrix(h,r[15],5);
 r[8]=S+0x8c;
 for(unsigned i=0;i<4;i++){
  uint32_t p=room+8*i,t=r[8];
  w16(h,t,u16(h,p)-u16(h,0x8009e8c4));w16(h,t+2,0);w16(h,t+4,u16(h,p+4)-u16(h,0x8009e8ca));
  gte_write(h,0,0,rd(h,t));gte_write(h,1,0,rd(h,t+4));gte_cmd(h,0x486012);
  for(unsigned j=0;j<3;j++){r[12+j]=gte_read(h,9+j,0);w16(h,t+2*j,r[12+j]);}
  uint32_t x=u16(h,t),z=u16(h,t+4);r[4]=S+0xb4+8*i;
  w16(h,r[4],x);w16(h,r[22]+8*i,x);w32(h,S+8*i,x<<16);
  w16(h,r[4]+4,z);w16(h,r[22]+8*i+4,z);w32(h,S+8*i+4,z<<16);
  w32(h,S+0xf4+4*i,(z<<16)|x);
 }
 renderer_matrix(h,sp+32,5);
 r[4]=s16(h,r[22]+4);uint32_t bits=rd(h,room+64),mask=(bits>>8)&15;
 w32(h,S+0x130,mask);w32(h,S+0x12c,((bits>>12)&255)&((mask<<4)|15));
 w32(h,gp+0x154c,r[4]);
 for(unsigned i=1;i<4;i++){r[3]=s16(h,r[22]+8*i+4);if((int32_t)r[3]<(int32_t)rd(h,gp+0x154c))w32(h,gp+0x154c,r[3]);}
 r[17]=4;r[5]=r[22]+32;r[6]=S+32;r[7]=S+0x104;r[1]=S;
 r[3]=rd(h,0x8009e860);r[2]=rd(h,0x8009e888)<r[3];
 if(!r[2])return h->pc=0x80032018;
 r[15]=rd(h,sp+88);r[2]=(int8_t)u8(h,r[15]);return h->pc=r[2]?0x80030884:0x80030bb8;
}
/* Previously visited room: flat floor/ceiling and four side pairs.
 * Calls the same original subdivision routine for each selected surface. */
static void room_copy8(H*h,uint32_t d,uint32_t s){uint32_t a=rd(h,s),b=rd(h,s+4);w32(h,d,a);w32(h,d+4,b);}
uint32_t room_renderer_revisit_draft(H*h){
 uint32_t *r=h->r,sp=r[29],gp=r[28],room=r[18];
 r[2]=rd(h,gp+0x1550);
 if((int32_t)r[2]>=0){r[4]=S+0x94;r[5]=0;if(!call(h,0x8003213c,0x800308a4))return h->pc;}
 r[2]=rd(h,gp+0x1554);
 if((int32_t)r[2]<=0){r[3]=(int8_t)u8(h,room+37);r[2]=rd(h,S+0x140);if(r[3]!=r[2]){r[4]=S+0xb4;r[5]=0;if(!call(h,0x8003213c,0x800308dc))return h->pc;}}
 r[2]=rd(h,S+0x12c);if(!r[2])return h->pc=0x80031f84;
 r[21]=S+0xf4;r[23]=sp+64;r[16]=S+0xd4;r[20]=S+0xb4;r[19]=room;r[2]=0x8008a3f0;r[30]=r[2]+4;r[17]=r[30];r[18]=r[2];
 for(unsigned i=0;i<4;i++){
  r[2]=rd(h,S+0x12c)&0x11;r[15]=0;
  if(r[2]){
   uint32_t a=rd(h,r[18]),b=rd(h,r[17]),q=r[16];
   r[2]=rd(h,r[21]+4*a);r[3]=rd(h,r[21]+4*b);gte_write(h,12,0,r[2]);gte_write(h,14,0,0);gte_write(h,13,0,r[3]);gte_cmd(h,0x01400006);w32(h,r[23],gte_read(h,24,0));r[2]=rd(h,sp+64);
   if((int32_t)r[2]<0){
    r[2]=rd(h,S+0x12c)&1;
    if(r[2]){
     r[2]=r[20]+8*a;r[3]=rd(h,r[2]);r[4]=rd(h,r[2]+4);room_copy8(h,q,r[2]);
     r[2]=r[20]+8*b;r[3]=rd(h,S+0x130)&1;r[4]=rd(h,r[2]);r[5]=rd(h,r[2]+4);room_copy8(h,q+8,r[2]);
     if(r[3]){r[2]=u16(h,0x8009e8c6);r[3]=u16(h,r[19]+2)-r[2];w16(h,q+2,r[3]);w16(h,q+10,r[3]);}
     r[4]=q;r[2]=r[22]+8*a;r[3]=rd(h,r[2]);r[5]=rd(h,r[2]+4);room_copy8(h,q+16,r[2]);
     r[2]=r[22]+8*b;r[3]=rd(h,r[2]);r[6]=rd(h,r[2]+4);room_copy8(h,q+24,r[2]);r[5]=0;
     if(!call(h,0x8003213c,0x80030a94))return h->pc;
    }
    r[2]=rd(h,S+0x12c)&16;
    if(r[2]){
     r[2]=r[20]+8*a;r[3]=rd(h,r[2]);r[4]=rd(h,r[2]+4);room_copy8(h,q,r[2]);room_copy8(h,q+16,q);
     r[4]=q;r[2]=r[20]+8*b;r[3]=rd(h,r[2]);r[5]=rd(h,r[2]+4);room_copy8(h,q+8,r[2]);room_copy8(h,q+24,q+8);
     r[3]=s16(h,0x8009e8c6);r[2]=s16(h,r[19]+6)-r[3];r[5]=0;w32(h,gp+0x1558,r[2]);w16(h,q+18,r[2]);w16(h,q+26,r[2]);
     if(!call(h,0x8003213c,0x80030b70))return h->pc;
    }
   }
  }
  r[19]+=8;r[17]+=4;r[18]+=4;r[3]=rd(h,S+0x130)>>1;w32(h,S+0x12c,rd(h,S+0x12c)>>1);r[1]=S;w32(h,S+0x130,r[3]);r[2]=i<3;
 }
 return h->pc=0x80031ff0;
}
/* First-visit texture setup, [80030bb8,80030f4c).
 * Signed texture IDs select an indirection table for animated textures.
 * Grid steps round positive differences upward, negative toward zero. */
static void room_surface_texture(H*h,uint32_t room,unsigned side){
 uint32_t *r=h->r;int32_t id=(int8_t)u8(h,room+36+side);
 r[4]=(uint32_t)id;r[5]=0x8009e5b8;
 if(id<0){r[3]=s16(h,0x80101038-2u*(uint32_t)id);r[4]=0x80101d90;r[2]=r[4]+20*r[3];}
 else {r[3]=0x80101d90;r[2]=r[3]+20*r[4];}
 w32(h,r[5],r[2]);uint32_t t=rd(h,r[28]+0x1564),out=S+0x10c+8*side;
 w16(h,out+4,u16(h,t+8));w16(h,out+6,u16(h,t+6));w8(h,out,u16(h,t+10));w8(h,out+1,u16(h,t+12));w8(h,out+2,63);w8(h,out+3,63);
}
static int room_grid_step(H*h,uint32_t out,uint32_t delta,uint32_t n){
 w32(h,out,delta);if((int32_t)delta>0){delta+=n-1;w32(h,out,delta);}
 md(h,delta,n,1,1);if(!n){stop(h,"room grid divide by zero",h->pc);return 0;}w32(h,out,h->lo);return 1;
}
uint32_t room_renderer_texture_grid_draft(H*h){
 uint32_t *r=h->r,room=r[18];room_surface_texture(h,room,0);room_surface_texture(h,room,1);
 for(unsigned j=0;j<2;j++)w32(h,S+0x28+4*j,rd(h,S+4*j));
 uint32_t n=rd(h,S+0x138);
 if(!room_grid_step(h,S+0x40,rd(h,S+0x10)-rd(h,S+0x28),n))return h->pc;
 if(!room_grid_step(h,S+0x44,rd(h,S+0x14)-rd(h,S+0x2c),n))return h->pc;
 for(unsigned j=0;j<2;j++)w32(h,S+0x38+4*j,rd(h,S+8+4*j));
 if(!room_grid_step(h,S+0x48,rd(h,S+0x18)-rd(h,S+0x38),n))return h->pc;
 r[3]=h->lo;r[4]=rd(h,S+0x1c);r[5]=n;
 if(!room_grid_step(h,S+0x4c,r[4]-rd(h,S+0x3c),n))return h->pc;
 r[2]=h->lo;r[1]=S;w32(h,S+0x124,0);return h->pc=0x80030f4c;
}
/* Final draw-mode packet, room-list advance and function epilogue.
 * Entry 80031ff0 is also reachable directly from the revisited-room path. */
uint32_t room_renderer_tail_draft(H*h){
 uint32_t *r=h->r,sp=r[29];
 if(h->pc==0x80031f84){
  r[5]=r[6]=1;r[7]=0;r[16]=rd(h,0x8009e888);w32(h,sp+16,0);r[2]=r[16]+12;r[1]=0x800a0000;w32(h,0x8009e888,r[2]);r[4]=r[16];
  if(!call(h,0x80070bdc,0x80031fb0))return h->pc;
  r[5]=0xffffff;r[6]=0xff000000;r[4]=rd(h,0x8009e78c);
  r[3]=(rd(h,r[16])&r[6])|(rd(h,r[4]+128)&r[5]);w32(h,r[16],r[3]);
  r[16]&=r[5];r[2]=(rd(h,r[4]+128)&r[6])|r[16];w32(h,r[4]+128,r[2]);
 }
 if(h->pc!=0x80032018){r[15]=rd(h,sp+88)+1;w32(h,sp+88,r[15]);r[15]=rd(h,sp+80);r[2]=s16(h,r[15]);r[4]=u16(h,r[15]);if((int32_t)r[2]>=0)return h->pc=0x800302d0;}
 r[15]=0x801014c8;renderer_matrix(h,r[15],5);r[31]=rd(h,sp+164);r[30]=rd(h,sp+160);for(unsigned i=16;i<=23;i++)r[i]=rd(h,sp+128+4*(i-16));r[29]=sp+168;return h->pc=r[31];
}
#undef S

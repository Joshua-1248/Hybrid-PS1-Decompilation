/* JP retail [80030f4c,800314bc): first-visit floor/ceiling tile traversal.
 * The same tile X/Z coordinates are used at the two room heights. The
 * original signed fixed-point division and per-surface depth tests remain.
 * Stage exits at the first wall setup, room advance, or buffer exhaustion. */
#include "renderer_entry_shared.h"
#define S 0x1f800000u
static void pair_copy(H*h,unsigned dst,unsigned src){for(unsigned j=0;j<8;j+=4)w32(h,S+dst+j,rd(h,S+src+j));}
static int step(H*h,unsigned dst,uint32_t delta,uint32_t n){
 w32(h,S+dst,delta);if((int32_t)delta>0){delta+=n-1;w32(h,S+dst,delta);}
 md(h,delta,n,1,1);if(!n||(delta==0x80000000u&&n==0xffffffffu)){stop(h,"room horizontal division trap",h->pc);return 0;}w32(h,S+dst,h->lo);return 1;
}
static void horizontal_texture(H*h,unsigned off){
 uint32_t *r=h->r;r[2]=rd(h,S+off+4);
 merge_store(h,0x8009e973,r[2],1);merge_store(h,r[28]+0x191c,r[2],0);
 r[1]=0x800a0000;
}
static int32_t abs16(int32_t v){return v<0?-v:v;}
uint32_t room_renderer_horizontal_draft(H*h){
 uint32_t *r=h->r,gp=r[28];r[16]=S+0xb4;r[17]=S+0xb8;
 do{
  pair_copy(h,0x20,0x28);pair_copy(h,0x30,0x38);
  for(unsigned j=0;j<8;j+=4){w32(h,S+0x28+j,rd(h,S+0x28+j)+rd(h,S+0x40+j));w32(h,S+0x38+j,rd(h,S+0x38+j)+rd(h,S+0x48+j));}
  uint32_t n=rd(h,S+0x134);
  if(!step(h,0x70,rd(h,S+0x30)-rd(h,S+0x20),n)||!step(h,0x74,rd(h,S+0x34)-rd(h,S+0x24),n))return h->pc;
  pair_copy(h,0x58,0x20);
  if(!step(h,0x78,rd(h,S+0x38)-rd(h,S+0x28),n)||!step(h,0x7c,rd(h,S+0x3c)-rd(h,S+0x2c),n))return h->pc;
  r[2]=h->lo;r[4]=rd(h,0x8009e860);r[3]=rd(h,0x8009e888)<r[4];r[5]=rd(h,S+0x28);r[6]=rd(h,S+0x2c);pair_copy(h,0x68,0x28);r[1]=S;
  if(!r[3])return h->pc=0x80032018;
  r[2]=n;w32(h,S+0x120,0);
  for(unsigned i=0;i<n;i++){
   pair_copy(h,0x50,0x58);pair_copy(h,0x60,0x68);
   for(unsigned j=0;j<8;j+=4){w32(h,S+0x58+j,rd(h,S+0x58+j)+rd(h,S+0x70+j));w32(h,S+0x68+j,rd(h,S+0x68+j)+rd(h,S+0x78+j));}
   uint32_t x[4]={u16(h,S+0x52),u16(h,S+0x5a),u16(h,S+0x62),u16(h,S+0x6a)};
   uint32_t z[4]={u16(h,S+0x56),u16(h,S+0x5e),u16(h,S+0x66),u16(h,S+0x6e)};
   r[10]=(int16_t)x[0];r[9]=(int16_t)z[0];r[7]=x[1];r[6]=z[1];r[8]=x[3];r[4]=x[2];r[5]=z[2];r[3]=z[3];r[2]=rd(h,gp+0x1550);
   for(unsigned j=0;j<4;j++){w16(h,r[22]+8*j,x[j]);w16(h,r[22]+8*j+4,z[j]);w16(h,r[16]+8*j,x[j]);w16(h,r[16]+8*j+4,z[j]);}
   if((int32_t)r[2]>=0){int32_t zz=(int32_t)r[9];r[2]=zz+720;if(zz>0)r[3]=abs16((int32_t)r[10])<(int32_t)r[2];
    if(zz<=0||r[3]){horizontal_texture(h,0x10c);r[4]=r[22];r[5]=0;r[6]=S+0x10c;if(!call(h,0x80032610,0x800313e0))return h->pc;}}
   r[3]=(int8_t)u8(h,r[18]+37);r[2]=rd(h,S+0x140);
   if(r[3]!=r[2]){int32_t zz=s16(h,r[17]);r[3]=zz+720;if(zz>0)r[2]=abs16(s16(h,r[17]-4))<(int32_t)r[3];
    if(zz<=0||r[2]){horizontal_texture(h,0x114);r[4]=r[17]-4;r[5]=0;r[6]=S+0x114;if(!call(h,0x80032610,0x80031458))return h->pc;}}
   r[3]=rd(h,S+0x134);uint32_t count=rd(h,S+0x120)+1;w32(h,S+0x120,count);r[2]=count<r[3];r[1]=S;
  }
  r[3]=rd(h,S+0x138);uint32_t count=rd(h,S+0x124)+1;w32(h,S+0x124,count);r[2]=count<r[3];r[1]=S;
 }while(r[2]);
 r[2]=rd(h,S+0x12c);return h->pc=r[2]?0x800314bc:0x80031ff0;
}
#undef S

/* JP retail [800314bc,80031f84): first-visit vertical surfaces.
 * Both wall bands share the same horizontal strip construction and
 * recursive textured subdivision, including partial-height UV handling. */
#define S 0x1f800000u
static void wall_y(H*h,uint32_t low,uint32_t high){uint32_t v=h->r[16];w16(h,v+2,low);w16(h,v+10,low);w16(h,v+18,high);w16(h,v+26,high);}
static void wall_texture(H*h,unsigned field){uint32_t *r=h->r,gp=r[28];int32_t id=(int8_t)u8(h,r[18]+r[17]+field);
 if(id<0)id=s16(h,0x80101038-2u*(uint32_t)id);
 w32(h,r[30],r[23]+20u*(uint32_t)id);uint32_t t=rd(h,gp+0x1564);
 w16(h,gp+0x191c,u16(h,t+8));w16(h,0x8009e972,u16(h,t+6));w8(h,S+0x11c,u16(h,t+10));w8(h,S+0x11d,u16(h,t+12));w8(h,S+0x11e,63);w8(h,S+0x11f,63);
}
static int wall_strip(H*h,uint32_t resume){uint32_t *r=h->r;uint32_t v=r[16];r[2]=rd(h,S+0x108);r[3]=rd(h,S+0x30);r[4]=rd(h,S+0x34);pair_copy(h,0x28,0x30);w32(h,S+0x120,0);r[1]=S;
 while(rd(h,S+0x120)<rd(h,S+0x108)){
  pair_copy(h,0x20,0x28);
  uint32_t x=rd(h,S+0x28)+rd(h,S+0x40),z=rd(h,S+0x2c)+rd(h,S+0x44);
  w32(h,S+0x28,x);w32(h,S+0x2c,z);r[5]=x>>16;r[6]=z>>16;r[4]=s16(h,S+0x22);r[3]=s16(h,S+0x26);
  w16(h,v,r[4]);w16(h,v+16,r[4]);w16(h,v+8,r[5]);w16(h,v+24,r[5]);w16(h,v+12,r[6]);w16(h,v+28,r[6]);w16(h,v+4,r[3]);w16(h,v+20,r[3]);
  int32_t zz=(int32_t)r[3];r[2]=zz+720;if(zz>0)r[3]=abs16((int32_t)r[4])<(int32_t)r[2];
  if(zz<=0||r[3]){r[4]=v;r[5]=0;r[6]=S+0x11c;if(!call(h,0x80032610,resume))return 0;}
  r[3]=rd(h,S+0x108);uint32_t count=rd(h,S+0x120)+1;w32(h,S+0x120,count);r[2]=count<r[3];r[1]=S;
 }
 return 1;
}
static int wall_band(H*h,int upper){uint32_t *r=h->r,gp=r[28],v=r[16];uint32_t delta,base,other;
 wall_texture(h,upper?38:42);
 if(upper){base=rd(h,gp+0x1550);other=(rd(h,S+0x130)&1)?(uint32_t)(s16(h,r[18]+8*r[17]+2)-s16(h,0x8009e8c6)):rd(h,gp+0x1554);delta=base-other;}
 else{other=s16(h,r[18]+8*r[17]+6)-s16(h,0x8009e8c6);base=rd(h,gp+0x1554);delta=other-base;w32(h,gp+0x1558,other);}
 w32(h,gp+0x155c,delta);uint32_t rows=(int32_t)delta>>8,rem=delta&255;w32(h,gp+0x1560,rem);w32(h,S+0x104,rows);
 if(upper){r[3]=other;r[4]=other+256;r[5]=rd(h,0x8009e860);r[6]=rows;wall_y(h,r[3],r[4]);r[2]=rd(h,0x8009e888)<r[5];}
 else{r[3]=other;r[4]=rd(h,0x8009e860);r[5]=rows;wall_y(h,other-256,other);r[2]=rd(h,0x8009e888)<r[4];}r[1]=S;
 if(!r[2]){h->pc=0x80032018;return 0;}w32(h,S+0x128,0);
 for(unsigned row=0;row<rows;row++){
  if(!wall_strip(h,upper?0x8003190c:0x80031d28))return 0;
  uint32_t inc=upper?256u:-256u;wall_y(h,u16(h,v+10)+inc,u16(h,v+26)+inc);r[3]=rd(h,S+0x104);uint32_t count=rd(h,S+0x128)+1;w32(h,S+0x128,count);r[2]=count<r[3];r[1]=S;
 }
 r[3]=rd(h,0x8009e860);r[2]=rd(h,0x8009e888)<r[3];if(!r[2]){h->pc=0x80032018;return 0;}
 rem=rd(h,gp+0x1560);r[2]=rem>>2;if(!upper)r[5]=rem;
 if(!rem)return 1;
 w8(h,S+0x11f,r[2]);
 if(upper){r[3]=u16(h,gp+0x1550);w16(h,v+18,r[3]);w16(h,v+26,r[3]);if(!r[2])w8(h,S+0x11f,1);}
 else{uint32_t bottom=u16(h,v+26)-rem;w16(h,v+2,bottom);w16(h,v+10,bottom);uint32_t t=u8(h,S+0x11d)+63-r[2];w8(h,S+0x11d,t);if(!r[2]){w8(h,S+0x11f,1);w8(h,S+0x11d,t-1);}}
 return wall_strip(h,upper?0x80031adc:0x80031f20);
}
uint32_t room_renderer_wall_draft(H*h){uint32_t *r=h->r;r[17]=0;r[21]=S;r[30]=0x8009e5b8;r[23]=0x80101d90;r[16]=S+0xd4;r[2]=0x8008a3f0;r[19]=r[2];r[20]=r[2]+4;
 for(unsigned edge=0;edge<4;edge++){
  r[2]=rd(h,S+0x12c)&0x11;r[15]=0;
  if(r[2]){
   uint32_t a=rd(h,r[19]),b=rd(h,r[20]);r[3]=rd(h,S+0xf4+4*a);r[2]=rd(h,S+0xf4+4*b);r[4]=r[29]+64;
   gte_write(h,12,0,r[3]);gte_write(h,14,0,0);gte_write(h,13,0,r[2]);gte_cmd(h,0x01400006);w32(h,r[4],gte_read(h,24,0));int32_t clip;
   clip=(int32_t)rd(h,r[4]);r[2]=r[17]&1;
   if(clip<0){uint32_t n=rd(h,S+(r[2]?0x138:0x134));w32(h,S+0x108,n);
    if(!step(h,0x40,rd(h,S+8*b)-rd(h,S+8*a),n)||!step(h,0x44,rd(h,S+8*b+4)-rd(h,S+8*a+4),n))return h->pc;
    r[4]=rd(h,S+8*a);r[5]=rd(h,S+8*a+4);w32(h,S+0x30,r[4]);w32(h,S+0x34,r[5]);
    if((rd(h,S+0x12c)&1)&&!wall_band(h,1))return h->pc;
    r[2]=r[18]+r[17];if((rd(h,S+0x12c)&16)&&!wall_band(h,0))return h->pc;
   }
  }
  r[19]+=4;r[20]+=4;r[17]++;r[3]=rd(h,S+0x130)>>1;w32(h,S+0x12c,rd(h,S+0x12c)>>1);w32(h,S+0x130,r[3]);r[2]=r[17]<4;r[1]=S;
 }
 return h->pc=0x80031f84;
}
#undef S

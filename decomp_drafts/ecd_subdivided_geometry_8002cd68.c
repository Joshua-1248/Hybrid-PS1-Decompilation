/* JP ECD 3x3 horizontal geometry [8002cd68,8002d454), 1772 bytes.
 * Four original FT4 sub-quads, shared original clipping/emission callee.
 * Semantic host draft; preserve guest scratch state and fixed-point operations. */
#include "rendering_draft_shared.h"
static int32_t mult_shift16(H*h,int32_t a,int32_t b){int64_t v=(int64_t)a*b;h->lo=(uint32_t)v;h->hi=(uint32_t)((uint64_t)v>>32);return (int32_t)h->lo>>16;}
static void vertex(H*h,uint32_t p){gte_write(h,0,0,rd(h,p));gte_write(h,1,0,rd(h,p+4));}
uint32_t ecd_subdivided_geometry_draft(H*h,uint32_t e,uint32_t d,uint32_t scale){
 uint32_t sp=h->r[29]-184,saved[7],grid=0x800a0448;
 for(unsigned i=0;i<6;i++){saved[i]=h->r[16+i];w32(h,sp+152+4*i,saved[i]);}saved[6]=h->r[31];w32(h,sp+176,saved[6]);h->r[29]=sp;h->r[18]=e;
 h->r[2]=0;if(rd(h,0x8009e888)>=rd(h,0x8009e860))goto done;
 int32_t idx=s16(h,d+2);uint32_t texture=0x80101d90+20u*(uint32_t)idx;h->r[21]=idx;h->r[2]=idx;if(!rd(h,texture))goto done;
 uint32_t mode=u16(h,d);uint32_t y=(s16(h,e+0x1a)!=91&&(mode&0x40))?u16(h,0x801575c0+104u*(uint32_t)s16(h,e+0x12)):u16(h,e+0x18);
 w16(h,grid+34,y-u16(h,0x8009e8c6));w16(h,grid+32,u16(h,e+0x14)-u16(h,0x8009e8c4));w16(h,grid+36,u16(h,e+0x16)-u16(h,0x8009e8ca));
 vertex(h,grid+32);gte_cmd(h,0x00180001);uint32_t flag=gte_read(h,31,1);w32(h,sp+112,flag);h->r[2]=sp+116;if(flag&0x40000)goto done;
 uint32_t depth=gte_read(h,19,0),rgb=rd(h,0x8009e84c);w32(h,sp+116,depth);w32(h,sp+24,rgb);
 if(mode&0x300){uint32_t shade=ecd_uniform_shade(h,mode);for(unsigned i=0;i<3;i++)w8(h,0x8009e84e - i,shade);}
 else {gte_write(h,6,0,rgb);gte_write(h,8,0,depth*2);gte_cmd(h,0x00780010);uint32_t color=gte_read(h,22,0);w32(h,sp+104,color);w32(h,0x8009e84c,color);}
 w16(h,sp+90,u16(h,texture+6));uint32_t tpage=u16(h,texture+8);w16(h,sp+88,tpage);tpage&=0xff9f;if((mode&0x1800)==0x800)tpage|=0x20;else if((mode&0x1800)==0x1000)tpage|=0x40;w16(h,sp+88,tpage);
 int32_t height=s16(h,texture+16),width=s16(h,texture+14);h->r[20]=height;h->r[19]=width;
 int32_t halfz=mult_shift16(h,height,(int32_t)scale),halfx=mult_shift16(h,width,(int32_t)scale);uint32_t relative_y=u16(h,grid+34);
 for(unsigned row=0;row<3;row++)for(unsigned col=0;col<3;col++){uint32_t p=grid+8*(row*3+col);w16(h,p,((int)col-1)*halfx);w16(h,p+2,relative_y);w16(h,p+4,(1-(int)row)*halfz);}
 if(!call(h,0x8006e44c,0x8002d120))goto restore;
 uint32_t matrix=sp+56;h->r[16]=matrix;w16(h,sp+32,0);w16(h,sp+34,u16(h,e+0x1e));w16(h,sp+36,0);h->r[4]=sp+32;h->r[5]=matrix;
 if(!call(h,0x8006e8ac,0x8002d140))goto restore;
 for(unsigned i=0;i<3;i++)w32(h,sp+40+4*i,0);h->r[4]=matrix;h->r[5]=sp+40;if(!call(h,0x8006e69c,0x8002d158))goto restore;
 h->r[4]=matrix;if(!call(h,0x8006e6cc,0x8002d160))goto restore;
 h->r[4]=matrix;if(!call(h,0x8006e72c,0x8002d168))goto restore;
 for(unsigned i=0;i<9;i++){uint32_t p=grid+8*i;vertex(h,p);gte_cmd(h,0x00486012);for(unsigned j=0;j<3;j++)w16(h,p+2*j,gte_read(h,9+j,0));}
 h->r[17]=0;if(!call(h,0x8006e4ec,0x8002d218))goto restore;
 uint32_t dx=u16(h,e+0x14)-u16(h,0x8009e8c4),dz=u16(h,e+0x16)-u16(h,0x8009e8ca),mask=0;
 for(unsigned i=0;i<9;i++){uint32_t p=grid+8*i;w16(h,p,u16(h,p)+dx);w16(h,p+4,u16(h,p+4)+dz);vertex(h,p);gte_cmd(h,0x00180001);h->at=0x8002d27c;pc_store_sxy(h,p,14);flag=gte_read(h,31,1);w32(h,sp+112,flag);mask|=(flag&0x40000)>>(17-i);}
 h->r[17]=mask;h->r[16]=texture;h->r[18]=width>>1;
 uint32_t u=u16(h,texture+10),v=u16(h,texture+12);uint32_t uh=u+(width>>1)-1,vh=v+(height>>1)-1;
 w16(h,sp+92,u);w16(h,sp+94,uh);w16(h,sp+96,v);w16(h,sp+98,vh);
 const unsigned masks[4]={0xb,0x26,0x1a0,0xc8},offsets[4]={0,8,32,24};
 const uint32_t resumes[4]={0x8002d338,0x8002d380,0x8002d3c8,0x8002d410};
 for(unsigned i=0;i<4;i++){
  if(i==1){w16(h,sp+92,uh);w16(h,sp+94,u+width-1);}else if(i==2){w16(h,sp+96,vh);w16(h,sp+98,v+height-1);}else if(i==3){w16(h,sp+92,u);w16(h,sp+94,uh);}
  if(!(mask&masks[i])){uint32_t p=grid+offsets[i];h->r[4]=sp+88;h->r[5]=p;h->r[6]=p+8;h->r[7]=p+24;w32(h,sp+16,p+32);if(!call(h,0x8002fd7c,resumes[i]))goto restore;}
 }
 restore:w32(h,0x8009e84c,rgb);h->r[2]=rgb;
 done:for(unsigned i=0;i<6;i++)h->r[16+i]=saved[i];h->r[31]=saved[6];h->r[29]=sp+184;return h->r[2];
}

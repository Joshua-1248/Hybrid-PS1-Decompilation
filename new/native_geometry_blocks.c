#include "native_geometry_blocks.h"
#include "model_geometry_policy.h"
#include "pc_options.h"
#include "render_distance.h"
#include <stdlib.h>
#include <string.h>
static uint64_t hits[5];
void native_geometry_stats(uint64_t counts[5]){memcpy(counts,hits,sizeof hits);}
static int ram(uint32_t p,unsigned n,unsigned align){return p>=0x80000000u&&p<=0x80200000u-n&&!(p&(align-1));}
static int inside(uint32_t p,unsigned n,uint32_t lo,uint32_t hi){return p>=lo&&p<=hi-n;}
static uint32_t rd(H*h,uint32_t p,unsigned n){return readmem(h,p,n);}
static void wr(H*h,uint32_t p,uint32_t v,unsigned n){writemem(h,p,v,n);}
static void finish(H*h,unsigned n,uint32_t at,uint32_t next){h->at=at;h->steps+=n;h->ldreg=0;h->ldval=0;if(!h->stopped)h->pc=next;}
static int stack_writable(uint32_t p,unsigned n);
/* Original model transform loop: [8002a46c,8002a4b4), 18 instructions.
 * Read and write through original memory services; direct register assignments
 * reproduce all live registers, including caller-saved temporaries. */
static int transform(H*h){
 uint32_t *r=h->r,src=r[24],dst=r[3]+8,sp=r[29]+16;
 if(!ram(src,8,4)||!inside(dst,8,0x8009fc48u,0x800a0448u)||dst%8||!stack_writable(sp,4)||!((sp<dst||sp>=dst+8)))return 0;
 /* The stack count must be ordinary RAM and not immutable executable code. */
 if(code_overlap(dst&0x1fffffffu,6))return 0;
 h->at=0x8002a46c;gte_write(h,0,0,rd(h,src,4));h->at=0x8002a470;gte_write(h,1,0,rd(h,src+4,4));
 h->at=0x8002a47c;gte_cmd(h,0x480012);r[24]+=12;r[3]=dst;
 for(unsigned i=0;i<3;i++)r[12+i]=gte_read(h,9+i,0);
 for(unsigned i=0;i<3;i++){h->at=0x8002a494+4*i;wr(h,dst+2*i,r[12+i],2);}
 r[2]=rd(h,sp,4)-1;h->at=0x8002a4b0;wr(h,sp,r[2],4);
 finish(h,18,0x8002a4b0,r[2]?0x8002a46c:0x8002a4b4);return 1;
}
/* Original model projection loop [8002a52c,8002a578), 19 instructions.
 * Exact original PC provenance is essential for precision/near-plane tags. */
static int project(H*h){
 uint32_t *r=h->r,src=r[3],dst=r[4]+12,sp=r[29]+16;
 if(!inside(src,24,0x8009fc48u,0x800a0448u)||(src&3)||!inside(dst,12,0x1f800020u,0x1f800400u)||(dst&3)||r[11]!=0x1f800020u||!stack_writable(sp,4)||!(sp+4<=dst||sp>=dst+12))return 0;
 for(unsigned i=0;i<6;i++){h->at=0x8002a52c+4*i;gte_write(h,i,0,rd(h,src+4*i,4));}
 h->at=0x8002a54c;gte_cmd(h,0x280030);r[3]+=24;r[4]=dst;
 for(unsigned i=0;i<3;i++){h->at=0x8002a558+4*i;pc_store_sxy(h,dst+4*i,12+i);}
 r[2]=rd(h,sp,4)-1;h->at=0x8002a574;wr(h,sp,r[2],4);
 finish(h,19,0x8002a574,r[2]?0x8002a52c:0x8002a578);return 1;
}
/* Room corner transform [800306c0,800307a0), 56 instructions.
 * The scratchpad destinations and iteration state are exactly those of the
 * original loop. Preserve both the packed 2D and fixed-point grid forms. */
static int room(H*h){
 uint32_t *r=h->r,i=r[17],p=r[5],s=0x1f800000u,t=s+0x8c;
 if(i>=4||!ram(p,6,2)||r[8]!=t||r[22]!=s+0x94||r[6]!=s+8*i||r[7]!=s+0xf4+4*i)return 0;
 uint32_t x=rd(h,p,2)-rd(h,0x8009e8c4,2),z=rd(h,p+4,2)-rd(h,0x8009e8ca,2);
 h->at=0x800306d8;wr(h,t,x,2);h->at=0x800306ec;wr(h,t+2,0,2);h->at=0x800306fc;wr(h,t+4,z,2);
 h->at=0x80030700;gte_write(h,0,0,rd(h,t,4));h->at=0x80030704;gte_write(h,1,0,rd(h,t+4,4));h->at=0x80030710;gte_cmd(h,0x486012);
 for(unsigned j=0;j<3;j++)r[12+j]=gte_read(h,9+j,0);
 for(unsigned j=0;j<3;j++){h->at=0x80030720+4*j;wr(h,t+2*j,r[12+j],2);}
 r[5]+=8;r[4]=s+0xb4+8*i;uint32_t low=s+0x94+8*i;
 x=rd(h,t,2);z=rd(h,t+4,2);
 h->at=0x80030748;wr(h,r[4],x,2);h->at=0x8003074c;wr(h,low,x,2);h->at=0x80030754;wr(h,r[6],x<<16,4);
 r[17]++;h->at=0x80030764;wr(h,r[4]+4,z,2);h->at=0x80030768;wr(h,low+4,z,2);h->at=0x80030770;wr(h,r[6]+4,z<<16,4);r[6]+=8;
 r[3]=(z<<16)|x;r[1]=s;h->at=0x80030790;wr(h,r[7],r[3],4);r[2]=r[17]<4;r[7]+=4;
 finish(h,56,0x8003079c,r[2]?0x800306c0:0x800307a0);return 1;
}
/* Native room GT4 allocation and initial projection. The branch to the
 * original near-plane recovery hook must retain the authentic final PC. */
static int guest(uint32_t a,unsigned n,unsigned align){return ram(a,n,align)||(inside(a,n,0x1f800000u,0x1f800400u)&&!(a&(align-1)));}
static int disjoint(uint32_t a,unsigned n,uint32_t b,unsigned m){return a+n<=b||b+m<=a;}
static int writable(uint32_t a,unsigned n){return ram(a,n,4)&&!code_overlap(a&0x1fffffffu,n);}
static int gt4_project(H*h){
 uint32_t *r=h->r,v=r[18],sp=r[29]+56;
 if(!guest(v,24,4)||!writable(sp,4))return 0;
 uint32_t p=rd(h,0x8009e888,4);
 if(!writable(p,52)||!disjoint(p,52,sp,4)||!disjoint(p,52,v,24)||!disjoint(p,52,0x8009e888,4)||!disjoint(sp,4,0x8009e888,4))return 0;
 for(unsigned i=0;i<6;i++){h->at=0x80032b6c+4*i;gte_write(h,i,0,rd(h,v+4*i,4));}
 h->at=0x80032b8c;gte_cmd(h,0x280030);
 r[7]=p;r[5]=sp;r[1]=0x800a0000u;h->at=0x80032ba4;wr(h,0x8009e888,p+52,4);
 h->at=0x80032bac;wr(h,p+3,12,1);r[12]=gte_read(h,31,1);h->at=0x80032bb8;wr(h,sp,r[12],4);
 for(unsigned i=0;i<3;i++){h->at=0x80032bbc+4*i;pc_store_sxy(h,p+8+12*i,12+i);}
 r[8]=0x40000;r[2]=rd(h,sp,4)&r[8];finish(h,28,0x80032bd8,r[2]?0x80032d58:0x80032bdc);return 1;
}
/* Four lit textured vertices and fourth projection. Use shared GTE/texture
 * services; do not duplicate shading or bypass host precision hooks. */
static int gt4_shade(H*h){
 uint32_t *r=h->r,v=r[18],uv=r[6],p=r[7],sp=r[29]+56,gp=r[28]+0x191c;
 if(!guest(v,32,4)||!guest(uv,4,1)||!writable(p,52)||!writable(sp,4)||!ram(gp,2,2)||r[5]!=sp||r[8]!=0x40000||!disjoint(p,52,sp,4)||!disjoint(p,52,v,32)||!disjoint(p,52,uv,4)||!disjoint(p,52,gp,2)||!disjoint(p,52,0x8009e84c,4)||!disjoint(p,52,0x8009e972,2)||!disjoint(sp,4,uv,4))return 0;
 r[9]=0x8009e84c;h->at=0x80032be4;gte_write(h,6,0,rd(h,r[9],4));
 static const uint32_t irpc[4]={0x80032bf4,0x80032c34,0x80032c70,0x80032cb4},cmdpc[4]={0x80032c00,0x80032c40,0x80032c7c,0x80032cc0},rgbpc[4]={0x80032c24,0x80032c60,0x80032ca4,0x80032ce8};
 for(unsigned i=0;i<4;i++){
  r[2]=(uint32_t)(int32_t)(int16_t)rd(h,v+4+8*i,2)<<1;h->at=irpc[i];gte_write(h,8,0,r[2]);h->at=cmdpc[i];gte_cmd(h,0x780010);
  if(i==0){h->at=0x80032c10;wr(h,p+14,rd(h,0x8009e972,2),2);h->at=0x80032c1c;wr(h,p+26,rd(h,gp,2),2);}
  else{static const uint32_t upc[]={0,0x80032c4c,0x80032c90,0x80032ccc},vpc[]={0,0x80032c58,0x80032c9c,0x80032ce0};unsigned j=i-1;h->at=upc[i];wr(h,p+12*i,rd(h,uv,1)+(j&1?rd(h,uv+2,1):0),1);h->at=vpc[i];wr(h,p+12*i+1,rd(h,uv+1,1)+(j&2?rd(h,uv+3,1):0),1);}
  h->at=rgbpc[i];wr(h,p+4+12*i,gte_read(h,22,0),4);
 }
 h->at=0x80032cf0;wr(h,p+7,0x3e,1);r[4]=v+24;h->at=0x80032cf4;gte_write(h,0,0,rd(h,r[4],4));h->at=0x80032cf8;gte_write(h,1,0,rd(h,r[4]+4,4));h->at=0x80032d04;gte_cmd(h,0x180001);
 h->at=0x80032d18;wr(h,p+48,rd(h,uv,1)+rd(h,uv+2,1),1);r[3]=rd(h,uv+3,1);h->at=0x80032d2c;wr(h,p+49,rd(h,uv+1,1)+r[3],1);
 r[12]=gte_read(h,31,1);h->at=0x80032d38;wr(h,sp,r[12],4);h->at=0x80032d40;pc_store_sxy(h,p+44,14);
 r[2]=rd(h,sp,4)&r[8];r[4]=0xff0000u;finish(h,95,0x80032d54,r[2]?0x80032d58:0x80032d78);return 1;
}
/* R117: shared native child construction for the four textured subdivision
 * call sites. Reproduce aligned LWL/LWR and SWL/SWR pairs as ordinary words;
 * leave the padding halfword untouched on interpolated vertices. Each call
 * still enters the original recursive routine through the scheduler. */
static uint64_t subdiv_hits[4];
void native_subdivision_stats(uint64_t counts[4]){memcpy(counts,subdiv_hits,sizeof subdiv_hits);}
static int32_t coord(H*h,uint32_t a){return (int16_t)rd(h,a,2);}
static void subcopy(H*h,uint32_t d,uint32_t s,uint32_t pc){
 uint32_t a=rd(h,s,4),b=rd(h,s+4,4);
 h->at=pc+20;wr(h,d,a,4);h->at=pc+28;wr(h,d+4,b,4);
 h->r[2]=a;h->r[3]=b;
}
static void submid(H*h,uint32_t d,uint32_t a,uint32_t b,uint32_t first){
 for(unsigned j=0;j<3;j++){int32_t z=coord(h,b+2*j);int32_t m=(coord(h,a+2*j)+z)>>1;h->r[2]=(uint32_t)m;h->r[3]=(uint32_t)z;h->at=first+24*j;wr(h,d+2*j,(uint32_t)m,2);}
}
static int subdiv(H*h,unsigned k){
 static const uint32_t start[]={0x800326fc,0x80032860,0x8003291c,0x800329dc};
 static const uint32_t next[]={0x80032860,0x8003291c,0x800329dc,0x80032a98};
 uint32_t *r=h->r,v=r[18],sp=r[29],q=sp+16,t=sp+48;
 if(!writable(q,36)||!guest(v,32,4)||!disjoint(q,36,v,32))return 0;
 if(k==0){if(!guest(r[6],4,1)||!disjoint(q,36,r[6],4))return 0;}
 else if(r[16]!=q||r[17]!=t)return 0;
 switch(k){
 case 0:{
  uint32_t uv=r[6];subcopy(h,q,v,start[0]);submid(h,q+8,v,v+8,0x80032730);submid(h,q+16,v,v+16,0x80032778);
  for(unsigned j=0;j<3;j++){unsigned off=2*j;int32_t a=coord(h,v+off),b=coord(h,v+8+off),c=coord(h,v+16+off),d=coord(h,v+24+off);h->r[3]=(uint32_t)c;h->at=0x800327d0+40*j;wr(h,q+24+off,(uint32_t)((a+b+c+d)>>2),2);}
  r[19]++;r[16]=q;r[17]=t;r[4]=q;r[5]=r[19];r[6]=t;
  for(unsigned j=0;j<4;j++){r[2]=rd(h,uv+j,1)>>(j>=2);static const uint32_t sites[]={0x8003282c,0x80032838,0x80032848,0x8003285c};h->at=sites[j];wr(h,t+j,r[2],1);}break;}
 case 1:
  subcopy(h,q,q+8,start[1]);subcopy(h,q+8,v+8,start[1]+32);subcopy(h,q+16,q+24,start[1]+64);
  for(unsigned j=0;j<2;j++){h->at=0x800328dc+24*j;wr(h,q+24+2*j,(uint32_t)((coord(h,v+8+2*j)+coord(h,v+24+2*j))>>1),2);}
  r[7]=rd(h,t+2,1);r[8]=(uint32_t)coord(h,v+28);r[3]=(uint32_t)((coord(h,v+12)+(int32_t)r[8])>>1);r[2]=rd(h,t,1)+r[7];h->at=0x80032910;wr(h,t,r[2],1);h->at=0x80032918;wr(h,q+28,r[3],2);break;
 case 2:
  subcopy(h,q,q+16,start[2]);subcopy(h,q+8,q+24,start[2]+32);submid(h,q+16,v+16,v+24,0x80032970);subcopy(h,q+24,v+24,0x800329a4);
  r[3]=rd(h,t+3,1);r[2]=rd(h,t+1,1)+r[3];h->at=0x800329d8;wr(h,t+1,r[2],1);break;
 case 3:
  subcopy(h,q+8,q,start[3]);subcopy(h,q+24,q+16,start[3]+32);subcopy(h,q+16,v+16,start[3]+64);
  for(unsigned j=0;j<2;j++){h->at=0x80032a58+24*j;wr(h,q+2*j,(uint32_t)((coord(h,v+2*j)+coord(h,v+16+2*j))>>1),2);}
  r[7]=rd(h,t+2,1);r[8]=(uint32_t)coord(h,v+20);r[3]=(uint32_t)((coord(h,v+4)+(int32_t)r[8])>>1);r[2]=rd(h,t,1)-r[7];h->at=0x80032a8c;wr(h,t,r[2],1);h->at=0x80032a94;wr(h,q+4,r[3],2);break;
 }
 r[4]=q;r[5]=r[19];r[6]=t;r[31]=next[k];finish(h,(next[k]-start[k])/4,next[k]-4,0x80032610);subdiv_hits[k]++;return 1;
}
/* R118: flat subdivision uses the same aligned copies and signed midpoint
 * helpers as textured subdivision. Keep each original recursive call boundary. */
static uint64_t flat_hits[4],model_face_hits[4];
void native_flat_stats(uint64_t counts[4]){memcpy(counts,flat_hits,sizeof flat_hits);}
void native_model_face_stats(uint64_t counts[4]){memcpy(counts,model_face_hits,sizeof model_face_hits);}
static int flat_subdiv(H*h,unsigned k){
 static const uint32_t start[]={0x800321fc,0x80032328,0x800323d4,0x80032484};
 static const uint32_t next[]={0x80032328,0x800323d4,0x80032484,0x80032530};
 uint32_t *r=h->r,v=r[17],q=r[29]+16;
 if(!writable(q,32)||!guest(v,32,4)||!disjoint(q,32,v,32)||(k&&r[16]!=q))return 0;
 switch(k){
 case 0:
  subcopy(h,q,v,start[k]);submid(h,q+8,v,v+8,0x80032230);submid(h,q+16,v,v+16,0x80032278);
  for(unsigned j=0;j<3;j++){unsigned o=2*j;int32_t a=coord(h,v+o),b=coord(h,v+8+o),c=coord(h,v+16+o),d=coord(h,v+24+o);r[2]=(uint32_t)((a+b+c+d)>>2);r[3]=(uint32_t)c;r[6]=(uint32_t)d;h->at=0x800322d0+40*j;wr(h,q+24+o,r[2],2);}
  r[18]++;r[16]=q;break;
 case 1:
  subcopy(h,q,q+8,start[k]);subcopy(h,q+8,v+8,start[k]+32);subcopy(h,q+16,q+24,start[k]+64);submid(h,q+24,v+8,v+24,0x8003239c);break;
 case 2:
  subcopy(h,q,q+16,start[k]);subcopy(h,q+8,q+24,start[k]+32);submid(h,q+16,v+16,v+24,0x80032428);subcopy(h,q+24,v+24,0x8003245c);break;
 case 3:
  subcopy(h,q+8,q,start[k]);subcopy(h,q+24,q+16,start[k]+32);subcopy(h,q+16,v+16,start[k]+64);submid(h,q,v,v+16,0x800324f8);break;
 }
 r[4]=q;r[5]=r[18];r[31]=next[k];finish(h,(next[k]-start[k])/4,next[k]-4,0x8003213c);flat_hits[k]++;return 1;
}
/* Four flat-lit model packet writers share the allocation, GTE lighting,
 * ordering-table link and original vertex-copy hooks. Keep exact store PCs
 * and live registers so precision metadata follows the original packets. */
static int model_face(H*h,unsigned k){
 static const uint32_t starts[]={0x8002a75c,0x8002a82c,0x8002acc4,0x8002adbc};
 static const unsigned counts[]={52,57,62,70};
 uint32_t *r=h->r,pc=starts[k],normal=r[18],face=r[9];
 unsigned tex=k>=2,n=3+(k&1),stride=tex?8:4,bytes=8+n*stride;
 uint32_t p=rd(h,0x8009e888,4),ot=rd(h,0x8009e78c,4)+128;
 if(!writable(p,bytes)||!writable(ot,4)||!guest(normal,6,2)||!guest(face,tex?20:16,4)||r[11]!=0x1f800020u||!disjoint(p,bytes,ot,4))return 0;
 static const uint32_t globals[]={0x8009e888,0x8009e78c};
 for(unsigned j=0;j<2;j++)if(!disjoint(p,bytes,globals[j],4)||!disjoint(ot,4,globals[j],4))return 0;
 if(!disjoint(p,bytes,normal,6)||!disjoint(p,bytes,face,tex?20:16)||!disjoint(ot,4,normal,6)||!disjoint(ot,4,face,tex?20:16))return 0;
 /* Allocation changes this global before loading the normal/color. */
 if(!disjoint(0x8009e888,4,normal,6)||!disjoint(0x8009e888,4,face,tex?20:16))return 0;
 static const unsigned inds[]={7,6,25,17};
 for(unsigned j=0;j<n;j++)if(r[inds[j]]>=248)return 0;
 r[4]=p;r[1]=0x800a0000u;r[2]=p+bytes;h->at=pc+20;wr(h,0x8009e888,r[2],4);
 r[2]=bytes/4-1;h->at=pc+28;wr(h,p+3,r[2],1);
 for(unsigned j=0;j<3;j++)r[12+j]=rd(h,normal+2*j,2);
 for(unsigned j=0;j<3;j++){h->at=pc+44+4*j;gte_write(h,9+j,0,r[12+j]);}
 r[2]=face+(tex?16:12);h->at=pc+60;gte_write(h,6,0,rd(h,r[2],4));h->at=pc+72;gte_cmd(h,0x680029);
 r[5]=ot-128;r[3]=(rd(h,p,4)&r[16])|(rd(h,ot,4)&r[15]);h->at=pc+104;wr(h,p,r[3],4);
 r[3]=p&r[15];r[2]=(rd(h,ot,4)&r[16])|r[3];h->at=pc+124;wr(h,ot,r[2],4);
 for(unsigned j=0;j<n;j++){r[2]=rd(h,r[11]+4*r[inds[j]],4);h->at=pc+144+20*j;wr(h,p+8+stride*j,r[2],4);}
 uint32_t tail=pc+148+20*(n-1);
 if(tex){
  for(unsigned j=0;j<n;j++){r[2]=rd(h,face+4+2*j,2);if(j==n-1){h->at=tail+12*j+4;wr(h,p+14,r[21],2);h->at+=4;wr(h,p+22,r[20],2);h->at+=4;}else h->at=tail+12*j+8;wr(h,p+12+8*j,r[2],2);}
  tail+=12*n+4;
 }
 r[2]=p+4;h->at=tail+4;wr(h,p+4,gte_read(h,22,0),4);r[2]=(tex?0x24:0x20)+(k&1?8:0);h->at=pc+4*counts[k]-4;wr(h,p+7,r[2],1);
 finish(h,counts[k],h->at,0x8002b2e8);model_face_hits[k]++;return 1;
}
/* R119: common Gouraud packet writer. Original Japanese model writer sites
 * retained for provenance hooks and guest GTE/instruction accounting. The
 * per-vertex normal is staged in the original stack slot (including its
 * untouched padding), then lit through the shared GTE implementation. */
static uint64_t gouraud_hits[4];
void native_gouraud_stats(uint64_t counts[4]){memcpy(counts,gouraud_hits,sizeof gouraud_hits);}
typedef struct {
 uint32_t start,link,cmd,finish;
 unsigned count;
 uint32_t normal[4],light[4],color[4],xy[4],uv[4],clut,tpage;
} GouraudSites;
static const GouraudSites gouraud_sites[4]={
 {0x8002a910,0x8002a9d0,0x8002aa48,0x8002aab0,105,
  {0x8002a948,0x8002a9a0,0x8002aa28},{0x8002a964,0x8002a9f0,0x8002aa54},
  {0x8002a9ec,0x8002aa50,0x8002aaa8},{0x8002aa88,0x8002aa94,0x8002aaa0},{0},0,0},
 {0x8002aab4,0x8002ab74,0x8002abec,0x8002acc0,132,
  {0x8002aaec,0x8002ab44,0x8002abcc,0x8002ac30},{0x8002ab08,0x8002ab94,0x8002abf8,0x8002ac54},
  {0x8002ab90,0x8002abf4,0x8002ac50,0x8002acb8},{0x8002ac8c,0x8002ac98,0x8002aca4,0x8002acb0},{0},0,0},
 {0x8002aed4,0x8002af64,0x8002b000,0x8002b0a4,117,
  {0x8002af0c,0x8002af94,0x8002b01c},{0x8002af28,0x8002afdc,0x8002b048},
  {0x8002afd8,0x8002b044,0x8002b09c},{0x8002b07c,0x8002b088,0x8002b094},
  {0x8002afb8,0x8002afc4,0x8002afd0},0x8002b03c,0x8002b040},
 {0x8002b0a8,0x8002b190,0x8002b208,0x8002b2e4,144,
  {0x8002b0e0,0x8002b134,0x8002b1e8,0x8002b254},{0x8002b0fc,0x8002b1b0,0x8002b214,0x8002b280},
  {0x8002b1ac,0x8002b210,0x8002b27c,0x8002b2e4},{0x8002b2b8,0x8002b2c4,0x8002b2d0,0x8002b2dc},
  {0x8002b158,0x8002b164,0x8002b170,0x8002b238},0x8002b274,0x8002b278}
};
static void gouraud_link(H*h,uint32_t p,uint32_t ot,uint32_t site){
 uint32_t*r=h->r;
 r[3]=(rd(h,p,4)&r[16])|(rd(h,ot,4)&r[15]);h->at=site;wr(h,p,r[3],4);
 r[3]=p&r[15];r[2]=(rd(h,ot,4)&r[16])|r[3];h->at=site+20;wr(h,ot,r[2],4);
}
static int gouraud_face(H*h,unsigned k){
 const GouraudSites*s=&gouraud_sites[k];uint32_t*r=h->r;
 unsigned n=3+(k&1),tex=k>=2,stride=tex?12:8,bytes=4+n*stride,pr=k==2?4:5,or=k==2?5:4;
 uint32_t p=rd(h,0x8009e888,4),otbase=rd(h,0x8009e78c,4),ot=otbase+128,sp=r[29],face=r[9];
 unsigned ids[4]={r[7]&255,r[6]&255,r[25]&255,r[17]&255},regs[4]={7,6,k==2?5:4,4};
 if(n==4){regs[0]=8;regs[1]=7;regs[2]=6;}
 uint32_t normals[4];
 if(!writable(p,bytes)||!writable(ot,4)||!stack_writable(sp,8)||!guest(face,12+4*n,4)||r[11]!=0x1f800020u||ot<otbase)return 0;
 uint32_t writes[]={p,ot,sp,0x8009e888},sizes[]={bytes,4,8,4};
 for(unsigned i=0;i<4;i++){
  if(!disjoint(writes[i],sizes[i],face,12+4*n)||!disjoint(writes[i],sizes[i],0x8009e78c,4))return 0;
  for(unsigned j=0;j<i;j++)if(!disjoint(writes[i],sizes[i],writes[j],sizes[j]))return 0;
 }
 for(unsigned i=0;i<n;i++){
  uint64_t a=(uint64_t)r[24]+12*ids[i]+6;
  if(ids[i]>=248||a>UINT32_MAX||!guest((uint32_t)a,6,2)||!disjoint(sp,8,r[11]+4*ids[i],4))return 0;
  normals[i]=(uint32_t)a;
  for(unsigned j=0;j<4;j++)if(!disjoint(writes[j],sizes[j],normals[i],6))return 0;
 }
 r[pr]=p;r[1]=0x800a0000;r[2]=p+bytes;h->at=s->start+20;wr(h,0x8009e888,r[2],4);
 r[2]=bytes/4-1;h->at=s->start+28;wr(h,p+3,r[2],1);
 for(unsigned i=0;i<n;i++){
  r[regs[i]]=ids[i];
  if(i==1&&k==2){r[or]=otbase;gouraud_link(h,p,ot,s->link);}
  for(unsigned j=0;j<3;j++){
   uint32_t v=rd(h,normals[i]+2*j,2);r[j==2?2:3]=v;h->at=s->normal[i]+12*j;wr(h,sp+2*j,v,2);
  }
  if(i==1&&tex)for(unsigned j=0;j<3;j++){r[2]=rd(h,face+4+2*j,2);h->at=s->uv[j];wr(h,p+12+stride*j,r[2],2);}
  if(i==1&&k!=2){r[or]=otbase;gouraud_link(h,p,ot,s->link);}
  if(i==2){r[2]=(tex?0x36:0x30)+(n==4?8:0);h->at=s->cmd;wr(h,p+7,r[2],1);}
  if(i==3&&tex){r[2]=rd(h,face+10,2);h->at=s->uv[3];wr(h,p+48,r[2],2);}
  if(i==n-1&&tex){h->at=s->clut;wr(h,p+14,r[21],2);h->at=s->tpage;wr(h,p+26,r[20],2);}
  if(i){r[2]=p+4+stride*(i-1);h->at=s->color[i-1];wr(h,r[2],gte_read(h,22,0),4);}
  h->at=s->light[i];gte_write(h,0,0,rd(h,sp,4));h->at+=4;gte_write(h,1,0,rd(h,sp+4,4));
  r[2]=face+12+4*i;h->at=s->light[i]+12;gte_write(h,6,0,rd(h,r[2],4));h->at=s->light[i]+24;gte_cmd(h,0xe80413);
 }
 for(unsigned i=0;i<n;i++)r[regs[i]]=r[11]+4*ids[i];
 for(unsigned i=0;i<n;i++){r[2]=rd(h,r[regs[i]],4);h->at=s->xy[i];wr(h,p+8+stride*i,r[2],4);}
 r[pr]=p+4+stride*(n-1);h->at=s->color[n-1];wr(h,r[pr],gte_read(h,22,0),4);
 finish(h,s->count,s->finish,0x8002b2e8);gouraud_hits[k]++;return 1;
}

/* R120: model traversal, NCLIP and selector dispatch. Preserve each original
 * block boundary (including the legacy model-hole recovery hook). Only normal
 * RAM/scratchpad layouts enter the fast path; all other states stay in AOT. */
static uint64_t traversal_hits[6];
void native_model_traversal_stats(uint64_t counts[6]){memcpy(counts,traversal_hits,sizeof traversal_hits);}
static uint32_t read_le32(const uint8_t *p){return (uint32_t)p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;}
static int model_traverse(H*h,unsigned k){
 uint32_t *r=h->r,sp=r[29],next=0; unsigned count=0;
 static const uint32_t last[]={0x8002a68c,0x8002a718,0x8002a728,0x8002a740,0x8002a758,0x8002b2f8};
 switch(k){
 case 0: /* Packet budget check. Both globals are fixed ordinary RAM. */
  r[2]=read_le32(h->ram+0x9e888)<read_le32(h->ram+0x9e860);r[3]=r[5]&255u;
  next=r[2]?0x8002a690:0x8002b2fc;count=8;break;
 case 1:{ /* Face record and original GTE NCLIP. */
  if(r[3]>255u||r[11]!=0x1f800020u||!guest(sp,20,4)||(!writable(sp+16,4)&&!inside(sp+16,4,0x1f800000u,0x1f800400u)))return 0;
  uint64_t addr=(uint64_t)r[30]+28u*r[3];if(addr>UINT32_MAX||!ram((uint32_t)addr,28,1))return 0;
  const uint8_t *face=h->ram+((uint32_t)addr&0x1fffffffu);
  if(face[0]>=248||face[1]>=248||face[2]>=248)return 0;
  r[9]=(uint32_t)addr;r[19]++;r[4]=(~(uint32_t)face[27]&(1u<<(r[22]&31)))<<16;
  r[7]=face[0];r[6]=face[1];r[25]=face[2];r[10]=face[19];r[17]=face[3];
  r[5]=read_le32(h->scratchpad+32+4*r[7]);r[3]=read_le32(h->scratchpad+32+4*r[6]);r[2]=read_le32(h->scratchpad+32+4*r[25]);
  h->at=0x8002a6f0;gte_write(h,12,0,r[5]);h->at=0x8002a6f4;gte_write(h,14,0,r[2]);h->at=0x8002a6f8;gte_write(h,13,0,r[3]);
  h->at=0x8002a704;gte_cmd(h,0x01400006u);r[2]=sp+16;h->at=0x8002a70c;wr(h,r[2],gte_read(h,24,0),4);
  next=r[4]?0x8002a72c:0x8002a71c;count=35;break;}
 case 2: /* Keep original post-AOT near-plane recovery when explicitly enabled. */
  if(pc_legacy_model_hole_repair()||pc_full_model_clip()||!guest(sp,20,4))return 0;
  h->at=0x8002a71c;r[2]=rd(h,sp+16,4);next=(int32_t)r[2]<=0?0x8002b2e8:0x8002a72c;count=4;break;
 case 3: /* Select a primitive type; invalid types skip the face. */
  if(!guest(sp,28,4))return 0;
  h->at=0x8002a72c;r[23]=rd(h,sp+24,4);r[3]=r[10]&r[23];r[2]=r[3]<<2;
  next=r[3]<8?0x8002a744:0x8002b2e8;count=6;break;
 case 4: /* Read the actual retail jump table, including mutable test fixtures. */
  if(r[2]>28||(r[2]&3))return 0;
  r[1]=0x80010000u+r[2];r[2]=read_le32(h->ram+0x11ca0+(r[1]-0x80010000u));next=r[2];count=6;break;
 case 5: /* Next primitive byte or end-of-list sentinel. */
  if(!ram(r[19],1,1))return 0;
  r[5]=h->ram[r[19]&0x1fffffffu];r[2]=255;r[3]=r[5];next=r[3]!=r[2]?0x8002a670:0x8002b2fc;count=5;break;
 default:return 0;
 }
 finish(h,count,last[k],next);traversal_hits[k]++;return 1;
}

/* R121: remaining model setup/exit blocks. Derived from authenticated JP
 * instruction ranges and staged model renderer; no external code imported.
 * Each adapter returns at the original block boundary, with exact budget. */
static const unsigned setup_n[]={18,9,15,8,14,1,25,30,21,1,3,1,15,4,5,3,6,3,12};
static uint64_t setup_hits[19];
void native_model_setup_stats(uint64_t counts[19]){memcpy(counts,setup_hits,sizeof setup_hits);}
static int stack_writable(uint32_t p,unsigned n){return writable(p,n)||(inside(p,n,0x1f800000u,0x1f800400u)&&!(p&3));}
static void model_matrix(H*h,uint32_t p,uint32_t first){
 static const unsigned offsets[]={8,12,28,32,36,48,56,60};
 /* Eight control registers, original load slots and last live temporaries. */
 for(unsigned i=0;i<8;i++){h->at=first+offsets[i];uint32_t v=rd(h,p+4*i,4);gte_write(h,i,1,v);if(i>=5)h->r[7+i]=v;}
}
static void model_mult(H*h,uint32_t a,uint32_t b){uint64_t v=(uint64_t)((int64_t)(int32_t)a*(int64_t)(int32_t)b);h->lo=(uint32_t)v;h->hi=(uint32_t)(v>>32);}
static int model_setup(H*h,unsigned k){
 uint32_t*r=h->r,sp=r[29],m=r[6],p=0,q=0,next=0;
 static const uint32_t last[]={0x8002a348,0x8002a36c,0x8002a3a8,0x8002a3c8,0x8002a400,0x8002a404,0x8002a468,0x8002a528,0x8002a5c8,0x8002a5cc,0x8002a5d8,0x8002a5dc,0x8002a618,0x8002a628,0x8002a63c,0x8002a648,0x8002a660,0x8002a66c,0x8002b328};
 switch(k){
 case 0:{
  if(sp<72||!stack_writable(sp-72,72)||!guest(sp+16,12,4)||sp>UINT32_MAX-28)return 0;
  sp-=72;r[29]=sp;h->at=0x8002a308;wr(h,sp+56,r[22],4);r[22]=r[6];r[6]=r[4];r[15]=r[5];r[3]=rd(h,sp+88,4);r[9]=rd(h,sp+92,4);r[5]=rd(h,sp+96,4);r[4]&=128;
  static const unsigned regs[]={30,23,21,20,19,18,17,16};for(unsigned i=0;i<8;i++){h->at=i==7?0x8002a348:0x8002a328+4*i;unsigned off=regs[i]==30?64:32+4*(regs[i]-16);wr(h,sp+off,r[regs[i]],4);}next=r[4]?0x8002a370:0x8002a34c;break;}
 case 1:case 2:{
  if(!guest(r[9],12,4)||!stack_writable(sp+8,8)||!disjoint(r[9],12,sp+8,6))return 0;
  for(unsigned i=0;i<3;i++){r[2]=rd(h,r[9]+4*i,4);if(k==2)r[2]=2*r[2]+1024;h->at=k==1?0x8002a354+12*i:0x8002a380+20*i;wr(h,sp+8+2*i,r[2],2);}next=0x8002a3ac;break;}
 case 3:
  r[2]=(m&127)*4;r[1]=0x80100000+r[2];r[6]=rd(h,r[1]+0x18d8,4);r[11]=0x1f800000;next=r[6]?0x8002a3cc:0x8002b2fc;break;
 case 4:
  if(!guest(m,12,4)||!stack_writable(r[5]+24,4)||!disjoint(m,12,r[5]+24,4))return 0;
  r[2]=rd(h,m+8,4);model_mult(h,r[2],r[3]);r[11]|=32;r[4]=0x8009fc48;r[21]=rd(h,m+6,2);r[20]=rd(h,m+4,2);r[23]=h->lo;r[3]=(int32_t)r[23]>>17;r[2]=rd(h,r[5]+24,4)-r[3];h->at=0x8002a400;wr(h,r[5]+24,r[2],4);next=(int32_t)r[2]>=0?0x8002a408:0x8002a404;break;
 case 5:r[22]+=4;next=0x8002a408;break;
 case 6:
  if(!guest(r[5],32,4)||!guest(m,16,4)||!stack_writable(sp+16,4))return 0;
  p=rd(h,m+12,4)+4u*(uint32_t)(int32_t)(int16_t)r[15];if(!guest(p,4,4))return 0;
  model_matrix(h,r[5],0x8002a408);r[2]=p;r[24]=rd(h,p,4);r[2]=rd(h,m+1,1);r[3]=r[4]-8;h->at=0x8002a468;wr(h,sp+16,r[2],4);next=r[2]?0x8002a46c:0x8002a4b4;break;
 case 7:
  if(!guest(m,2,1)||!stack_writable(sp+16,4))return 0;
  model_matrix(h,0x801014c8,0x8002a4bc);r[2]=rd(h,m+1,1)+3;model_mult(h,r[2],0x55555556);r[3]=r[4];r[4]=r[11]-12;r[23]=h->hi;r[2]=r[23];h->at=0x8002a528;wr(h,sp+16,r[2],4);next=r[2]?0x8002a52c:0x8002a578;break;
 case 8:{
  if(!guest(m,24,4))return 0;uint32_t frame=(uint32_t)(int32_t)(int16_t)r[15],view=(uint32_t)(int32_t)(int16_t)r[22];
  p=rd(h,m+12,4)+4*frame;q=rd(h,m+20,4)+32*frame+4*view;if(!guest(p,4,4)||!guest(q,4,4))return 0;
  h->at=0x8002a578;r[2]=pc_distance_register(h,2,r[7]<<16);r[5]=(uint32_t)((int32_t)r[2]>>21)+60;r[12]=r[5];r[8]=(int32_t)r[2]>>22;r[5]=(int32_t)r[5]<256;r[24]=rd(h,p,4);r[4]=rd(h,m+20,4);r[3]=r[4]+32*frame;r[2]=q;r[19]=rd(h,q,4);r[10]=r[8];next=r[5]?0x8002a5d0:0x8002a5cc;break;}
 case 9:r[12]=255;next=0x8002a5d0;break;
 case 10:r[2]=(int32_t)r[8]<256;next=r[2]?0x8002a5e0:0x8002a5dc;break;
 case 11:r[10]=255;next=0x8002a5e0;break;
 case 12:
  if(!guest(r[9],12,4)||!guest(r[19],1,1)||!guest(m,20,4))return 0;
  p=rd(h,m+16,4)+4*rd(h,r[19],1);if(!guest(p,4,4))return 0;q=rd(h,p,4);if(!guest(q,24,1))return 0;
  h->at=0x8002a5e0;gte_write(h,8,0,r[7]);for(unsigned i=0;i<3;i++){h->at=0x8002a5e4+4*i;gte_write(h,9+i,0,rd(h,r[9]+4*i,4));}
  r[9]=q;r[3]=rd(h,q+23,1);next=(int32_t)r[3]<(int16_t)r[10]?0x8002b2fc:0x8002a61c;r[2]=r[12]<<16;break;
 case 13:r[2]=(int32_t)r[3]<((int32_t)r[2]>>16);r[23]=1;next=r[2]?0x8002a62c:0x8002a640;break;
 case 14:case 15:
  if(!stack_writable(sp+24,4))return 0;
  if(k==15)r[23]=7;h->at=k==14?0x8002a62c:0x8002a644;wr(h,sp+24,r[23],4);if(k==14){r[23]=0xe74;h->at=0x8002a634;gte_write(h,8,0,r[23]);}r[4]=255;next=0x8002a64c;break;
 case 16:
  if(!guest(r[19],1,1)||!guest(m,20,4))return 0;p=rd(h,m+16,4);if(!guest(p,4,4))return 0;
  r[5]=rd(h,r[19],1);r[3]=p;r[2]=r[5]&255;r[30]=rd(h,p,4);r[18]=sp+8;next=r[2]==r[4]?0x8002b2fc:0x8002a664;break;
 case 17:r[15]=0xffffff;r[16]=0xff000000;next=0x8002a670;break;
 case 18:
  if(!guest(sp,68,4))return 0;r[30]=rd(h,sp+64,4);for(unsigned i=16;i<=23;i++)r[i]=rd(h,sp+32+4*(i-16),4);r[29]=sp+72;next=r[31];break;
 default:return 0;
 }
 finish(h,setup_n[k],last[k],next);setup_hits[k]++;return 1;
}

#include "native_room_blocks.inc"
#include "native_room_grid.inc"
#include "native_room_lighting.inc"
#include "native_room_surfaces.inc"
#include "native_room_wall_grid.inc"
#include "native_room_finish.inc"
#include "native_room_route.inc"
int native_geometry_block(H*h){
 if(h->stopped||h->boot_phase||h->irq_active||(h->ldreg&&!(h->pc==0x80030374u&&h->ldreg==2)&&!(h->pc==0x800304bcu&&h->ldreg==6)&&!(h->pc==0x80031580u&&h->ldreg==2)&&!(h->pc==0x8003179cu&&h->ldreg==3))||h->r[0]||h->steps>=h->limit)return 0;
 if(h->pc>=0x80030224u&&h->pc<0x8003207cu&&h->pc!=0x800306c0u)return native_room_route(h);
 unsigned k,n;int (*fn)(H*)=NULL;
 switch(h->pc){case 0x8002a46c:k=0;n=18;fn=transform;break;case 0x8002a52c:k=1;n=19;fn=project;break;case 0x800306c0:k=2;n=56;fn=room;break;case 0x80032b6c:k=3;n=28;fn=gt4_project;break;case 0x80032bdc:k=4;n=95;fn=gt4_shade;break;case 0x800326fc:k=5;n=89;break;case 0x80032860:k=6;n=47;break;case 0x8003291c:k=7;n=48;break;case 0x800329dc:k=8;n=47;break;case 0x800321fc:k=9;n=75;break;case 0x80032328:k=10;n=43;break;case 0x800323d4:k=11;n=44;break;case 0x80032484:k=12;n=43;break;case 0x8002a75c:k=13;n=52;break;case 0x8002a82c:k=14;n=57;break;case 0x8002acc4:k=15;n=62;break;case 0x8002adbc:k=16;n=70;break;case 0x8002a910:k=17;n=105;break;case 0x8002aab4:k=18;n=132;break;case 0x8002aed4:k=19;n=117;break;case 0x8002b0a8:k=20;n=144;break;case 0x8002a670:k=21;n=8;break;case 0x8002a690:k=22;n=35;break;case 0x8002a71c:k=23;n=4;break;case 0x8002a72c:k=24;n=6;break;case 0x8002a744:k=25;n=6;break;case 0x8002b2e8:k=26;n=5;break;
case 0x8002a304:k=27;n=0;break;
case 0x8002a34c:k=28;n=0;break;
case 0x8002a370:k=29;n=0;break;
case 0x8002a3ac:k=30;n=0;break;
case 0x8002a3cc:k=31;n=0;break;
case 0x8002a404:k=32;n=0;break;
case 0x8002a408:k=33;n=0;break;
case 0x8002a4b4:k=34;n=0;break;
case 0x8002a578:k=35;n=0;break;
case 0x8002a5cc:k=36;n=0;break;
case 0x8002a5d0:k=37;n=0;break;
case 0x8002a5dc:k=38;n=0;break;
case 0x8002a5e0:k=39;n=0;break;
case 0x8002a61c:k=40;n=0;break;
case 0x8002a62c:k=41;n=0;break;
case 0x8002a640:k=42;n=0;break;
case 0x8002a64c:k=43;n=0;break;
case 0x8002a664:k=44;n=0;break;
case 0x8002b2fc:k=45;n=0;break;
default:return 0;}
 if(k>=27){unsigned j=k-27;static int enabled=-1;if(enabled<0){const char*a=getenv("HYBRID_NATIVE_GEOMETRY"),*b=getenv("HYBRID_NATIVE_MODEL_SETUP");enabled=(!a||strcmp(a,"0"))&&(!b||strcmp(b,"0"));}return enabled&&h->limit-h->steps>=setup_n[j]&&model_setup(h,j);}
 /* GTE command costs are included in the original instruction budget. */
 if(h->limit-h->steps<n+(k>=21?(k==22?4u:0u):k>=17?9u*(3u+((k-17u)&1u)):k>=13?8u:k>=5?0u:k==1||k==3?11u:k==4?23u:4u))return 0;
 /* Kill switch for baseline/paired retail profiling. */
 static int enabled=-1;if(enabled<0){const char*s=getenv("HYBRID_NATIVE_GEOMETRY");enabled=!s||strcmp(s,"0");}
 if(!enabled)return 0;
 if(k>=21){static int traverse_enabled=-1;if(traverse_enabled<0){const char*s=getenv("HYBRID_NATIVE_MODEL_TRAVERSAL");traverse_enabled=!s||strcmp(s,"0");}return traverse_enabled&&model_traverse(h,k-21);}
 if(k>=17){static int gouraud_enabled=-1;if(gouraud_enabled<0){const char*s=getenv("HYBRID_NATIVE_GOURAUD");gouraud_enabled=!s||strcmp(s,"0");}return gouraud_enabled&&gouraud_face(h,k-17);}
 if(k>=13){static int face_enabled=-1;if(face_enabled<0){const char*s=getenv("HYBRID_NATIVE_MODEL_FACE");face_enabled=!s||strcmp(s,"0");}return face_enabled&&model_face(h,k-13);}
 if(k>=9){static int flat_enabled=-1;if(flat_enabled<0){const char*s=getenv("HYBRID_NATIVE_FLAT_SUBDIVISION");flat_enabled=!s||strcmp(s,"0");}return flat_enabled&&flat_subdiv(h,k-9);}
 if(k>=5){static int split_enabled=-1;if(split_enabled<0){const char*s=getenv("HYBRID_NATIVE_SUBDIVISION");split_enabled=!s||strcmp(s,"0");}return split_enabled&&subdiv(h,k-5);}
 if(!fn(h))return 0;
 hits[k]++;return 1;
}

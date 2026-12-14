#include "runtime.h"
#include "pc_options.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include "retained_oracle.h"
uint32_t overlay_geometry_draft(H*,int32_t,uint32_t);
static uint32_t seed=0x982e88c;static uint32_t rng(void){seed=1664525u*seed+1013904223u;return seed;}
static void w(H*h,uint32_t a,uint32_t v,unsigned n){writemem(h,a,v,n);}
int main(int argc,char**argv){assert(argc==2);oracle_open(argv[1]);H*a=calloc(1,sizeof*a),*b=malloc(sizeof*b);assert(a&&b);unsigned full=0,lines=0,markers=0,empty=0;
 for(unsigned k=0;k<1024;k++){
  memset(a,0,sizeof*a);pc_options=(k&1?PC_GEOMETRY_CRACK_FIX:0)|(k&2?PC_NO_WARP:0)|(k&4?PC_NO_AFFINE:0);
  uint32_t sp=0x801ff000,p=0x80160020,ot=0x80165000,e=0x80166000,gp=0x8009d054;
  for(unsigned i=0;i<128;i++)w(a,sp-512+4*i,rng(),4);
  for(unsigned i=0;i<512;i++)w(a,p+4*i,rng(),4);
  w(a,0x8009e888,p,4);w(a,0x8009e860,k%32==0?p:p+2048,4);w(a,0x8009e78c,ot,4);w(a,ot+124,rng(),4);w(a,ot+0x94,(k&8)?240:256,4);
  int16_t ox=(int)(rng()%2000)-1000,oy=(int)(rng()%2000)-1000,oz=(int)(rng()%2000)-1000;w(a,0x8009e8c4,ox,2);w(a,0x8009e8c6,oy,2);w(a,0x8009e8ca,oz,2);
  int z=(int[]){-128,0,80,81,128,512,1024,8192}[(k>>3)&7];int dx=(int)(rng()%2001)-1000,dy=(int)(rng()%1201)-600;
  w(a,e+0x14,ox+dx,2);w(a,e+0x16,oz+z,2);w(a,e+0x18,oy+dy,2);w(a,e+0x56,(int16_t)(rng()%256),2);w(a,e+0x48,(k&16)?1:-1,2);w(a,e+4,(k&128)?1:0,4);
  w(a,gp+0x1528,ox+dx,4);w(a,gp+0x152c,oz+z,4);w(a,gp+0x1530,oy+dy,4);w(a,0x8009e8d0,(k>>6)%12,4);for(unsigned i=0;i<6;i++)w(a,0x80105266+2*i,rng(),2);
  w(a,0x8010526e,16+k%32,2);w(a,0x80105270,12+k%24,2);
  for(unsigned i=0;i<32;i++)a->gte_data[i]=rng();gte_write(a,0,1,4096);gte_write(a,2,1,4096);gte_write(a,4,1,4096);gte_write(a,24,1,160u<<16);gte_write(a,25,1,120u<<16);gte_write(a,26,1,256);
  for(unsigned i=16;i<=23;i++)a->r[i]=rng();a->r[30]=rng();a->r[4]=(k*17)%40;a->r[5]=(k&256)?0:e;a->r[28]=gp;a->r[29]=sp;a->r[31]=RETURN_PC;a->pc=0x8002e88c;a->limit=1000000;
  memcpy(b,a,sizeof*b);for(unsigned i=0;i<100000&&a->pc!=RETURN_PC&&!a->stopped;i++)assert(aot_dispatch(a));uint32_t ret=overlay_geometry_draft(b,b->r[4],b->r[5]);
  if(a->stopped||b->stopped||a->pc!=RETURN_PC||a->r[29]!=b->r[29]||a->r[2]!=ret){fprintf(stderr,"case %u ret original=%x draft=%x reason=%s/%s pc=%x/%x\n",k,a->r[2],ret,a->reason,b->reason,a->pc,b->pc);abort();}
  if(memcmp(a->ram,b->ram,sizeof a->ram)){for(unsigned i=0;i<RAM_SIZE;i++)if(a->ram[i]!=b->ram[i]){fprintf(stderr,"case %u RAM %x original=%02x draft=%02x\n",k,i,a->ram[i],b->ram[i]);break;}abort();}
  assert(!memcmp(a->gte_data,b->gte_data,sizeof a->gte_data)&&!memcmp(a->gte_ctrl,b->gte_ctrl,sizeof a->gte_ctrl)&&a->gte_cmds==b->gte_cmds);
  for(unsigned i=0;i<3;i++){const PCVertex*x=&a->pc_sxy[i],*y=&b->pc_sxy[i];assert(x->word==y->word&&x->x==y->x&&x->y==y->y&&x->invz==y->invz);}
  for(unsigned i=0;i<PC_VERTEX_TAGS;i++){const PCVertexTag*x=&a->pc_vertex_tags[i],*y=&b->pc_vertex_tags[i];assert(x->addr==y->addr&&x->frame==y->frame&&x->v.word==y->v.word&&x->v.x==y->v.x&&x->v.y==y->v.y&&x->v.invz==y->v.invz);}
  assert(!memcmp(a->scratchpad,b->scratchpad,sizeof a->scratchpad));assert(a->hi==b->hi&&a->lo==b->lo);for(unsigned i=16;i<=23;i++)assert(a->r[i]==b->r[i]);assert(a->r[30]==b->r[30]&&a->r[31]==b->r[31]);
  uint32_t delta=readmem(a,0x8009e888,4)-p;if(k%32==0){assert(!delta);full++;}else if(delta){for(unsigned off=0;off<delta;){uint32_t words=readmem(a,p+off+3,1);assert(words>=2&&words<=4);if(words==3)lines++;if(words==4)markers++;off+=4*(words+1);assert(off<=delta);}}else empty++;
 }
 assert(full&&lines&&markers&&empty);printf("1024 overlay comparisons PASS: %u full, %u no packet, %u line packets, %u marker packets\n",full,empty,lines,markers);free(a);free(b);return 0;}

#include "runtime.h"
#include "pc_options.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
uint32_t ecd_wireframe_draft(H*,uint32_t,uint32_t,uint32_t,uint32_t);
static uint32_t seed=0x922d454u;static uint32_t rng(void){seed=1664525u*seed+1013904223u;return seed;}
int main(int argc,char**argv){assert(argc==2);H*base=calloc(1,sizeof*base),*a=malloc(sizeof*a),*b=malloc(sizeof*b);assert(base&&a&&b&&load_exe(base,argv[1]));unsigned full=0,emitted=0,rejected=0,partial=0;
 for(unsigned k=0;k<512;k++){
  memcpy(a,base,sizeof*a);pc_options=(k&1?PC_GEOMETRY_CRACK_FIX:0)|(k&2?PC_NO_WARP:0)|(k&4?PC_NO_AFFINE:0);
  const uint32_t sp=0x801ff000,p=0x80160020,ot=0x80161000,e=0x80162000;
  for(int i=0;i<24;i++)writemem(a,sp-96+4*i,rng(),4);
  for(int i=0;i<64;i++)writemem(a,p+4*i,rng(),4);
  writemem(a,0x8009e888,p,4);writemem(a,0x8009e860,(k%16)==0?p:p+256,4);writemem(a,0x8009e78c,ot,4);writemem(a,ot+128,rng(),4);
  int16_t ox=rng(),oy=rng(),oz=rng();writemem(a,0x8009e8c4,ox,2);writemem(a,0x8009e8c6,oy,2);writemem(a,0x8009e8ca,oz,2);
  int16_t radius=(int[]){-32768,-1,0,1,2,16,64,127}[(k>>3)&7],height=(int[]){-32768,-32,-1,0,1,32,64,32767}[(k>>6)&7];
  int32_t z=(int[]){-512,-32,0,32,64,128,512,8192}[(k>>3)&7];
  if((k&0x20u)&&(k&0x10u))z=0;
  writemem(a,e+0x14,ox+(int)(rng()%161)-80,2);writemem(a,e+0x16,oz+z,2);writemem(a,e+0x18,oy+(int)(rng()%81)-40,2);writemem(a,e+0x1c,radius,2);writemem(a,e+0x56,height,2);
  memset(a->gte_ctrl,0,sizeof a->gte_ctrl);for(unsigned i=0;i<32;i++)a->gte_data[i]=rng();
  gte_write(a,0,1,(k&0x20u)?(uint16_t)-4096:4096);gte_write(a,2,1,4096);gte_write(a,4,1,(k&0x20u)?(uint16_t)-4096:4096);gte_write(a,24,1,160u<<16);gte_write(a,25,1,120u<<16);gte_write(a,26,1,256);
  uint32_t red=rng(),green=rng(),blue=rng();for(unsigned i=16;i<22;i++)a->r[i]=rng();a->r[4]=e;a->r[5]=red;a->r[6]=green;a->r[7]=blue;a->r[29]=sp;a->r[31]=RETURN_PC;a->pc=0x8002d454;a->limit=100000;
  memcpy(b,a,sizeof*b);execute(a,0);uint32_t ret=ecd_wireframe_draft(b,e,red,green,blue);
  if(a->stopped||b->stopped||a->pc!=RETURN_PC||a->r[29]!=b->r[29]||a->r[2]!=ret){fprintf(stderr,"case %u ret original=%x draft=%x reason=%s/%s\n",k,a->r[2],ret,a->reason,b->reason);abort();}
  if(memcmp(a->ram,b->ram,sizeof a->ram)){for(unsigned i=0;i<RAM_SIZE;i++)if(a->ram[i]!=b->ram[i]){fprintf(stderr,"case %u RAM %x original=%02x draft=%02x\n",k,i,a->ram[i],b->ram[i]);break;}abort();}
  assert(!memcmp(a->gte_data,b->gte_data,sizeof a->gte_data)&&!memcmp(a->gte_ctrl,b->gte_ctrl,sizeof a->gte_ctrl)&&a->gte_cmds==b->gte_cmds);
  assert(!memcmp(a->pc_sxy,b->pc_sxy,sizeof a->pc_sxy)&&!memcmp(a->pc_vertex_tags,b->pc_vertex_tags,sizeof a->pc_vertex_tags));
  assert(a->hi==b->hi&&a->lo==b->lo);uint32_t end=readmem(a,0x8009e888,4);if(k%16==0)full++;else if(end==p+256)emitted++;else if(end!=p)partial++;else rejected++;
 }
 assert(emitted&&partial&&rejected&&full);
 printf("512 ECD wireframe comparisons PASS: %u complete, %u partial, %u depth rejected, %u full buffer; RAM, GTE, metadata and return\n",emitted,partial,rejected,full);free(base);free(a);free(b);return 0;
}

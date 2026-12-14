#include "runtime.h"
#include "pc_options.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
uint32_t world_debug_label_draft(H*,uint32_t,uint32_t);
static uint32_t seed=0x872e584u;static uint32_t rng(void){seed=1664525u*seed+1013904223u;return seed;}
int main(int argc,char**argv){assert(argc==2);H*base=calloc(1,sizeof*base),*a=malloc(sizeof*a),*b=malloc(sizeof*b);assert(base&&a&&b&&load_exe(base,argv[1]));
 unsigned rejected=0,full=0,emitted=0;
 for(unsigned n=0;n<1024;n++){
  memcpy(a,base,sizeof*a);pc_options=(n&1)?PC_GEOMETRY_CRACK_FIX:0;
  const uint32_t sp=0x801ff000,p=0x80160020,ot=0x80161000,v=0x80162000;
  for(unsigned i=0;i<224;i++)writemem(a,sp-896+4*i,rng(),4);
  for(unsigned i=0;i<64;i++)writemem(a,p+4*i,rng(),4);
  writemem(a,0x8009e888,p,4);writemem(a,0x8009e860,n%8==0?p:p+1024,4);writemem(a,0x8009e78c,ot,4);writemem(a,ot+128,0x00ffffff,4);
  uint32_t origin[3];for(unsigned i=0;i<3;i++)origin[i]=rng()>>16;
  writemem(a,0x8009e8c4,origin[0],2);writemem(a,0x8009e8c6,origin[1],2);writemem(a,0x8009e8ca,origin[2],2);
  writemem(a,0x8009e828,0x10a,2);writemem(a,0x8009e8d8,31,2);
  memset(a->gte_ctrl,0,sizeof a->gte_ctrl);for(unsigned i=0;i<32;i++)a->gte_data[i]=rng();
  gte_write(a,0,1,0x1000);gte_write(a,2,1,0x1000);gte_write(a,4,1,0x1000);gte_write(a,24,1,160u<<16);gte_write(a,25,1,120u<<16);gte_write(a,26,1,256);
  for(unsigned i=0;i<3;i++){int d=(int16_t)(rng()>>16);if(i==2)d=(int[]){-500,0,80,81,82,512,32767,-32768}[(n/8)%8];writemem(a,v+2*i,origin[i]+d,2);}
  uint32_t value=n%16==1?0:n%16==2?0x80000000u:n%16==3?0x7fffffffu:rng();
  for(unsigned i=1;i<28;i++)a->r[i]=rng();
  a->r[4]=v;a->r[5]=value;a->r[29]=sp;a->r[31]=RETURN_PC;a->pc=0x8002e584;a->limit=100000;
  memcpy(b,a,sizeof*b);execute(a,0);uint32_t ret=world_debug_label_draft(b,v,value);
  if(a->stopped||b->stopped||a->pc!=RETURN_PC||a->r[29]!=b->r[29]||a->r[2]!=ret){fprintf(stderr,"case %u ret original=%08x draft=%08x reason=%s/%s\n",n,a->r[2],ret,a->reason,b->reason);abort();}
  if(memcmp(a->ram,b->ram,sizeof a->ram)){for(unsigned i=0;i<RAM_SIZE;i++)if(a->ram[i]!=b->ram[i]){fprintf(stderr,"case %u RAM %x original=%02x draft=%02x\n",n,i,a->ram[i],b->ram[i]);break;}abort();}
  assert(!memcmp(a->gte_data,b->gte_data,sizeof a->gte_data)&&!memcmp(a->gte_ctrl,b->gte_ctrl,sizeof a->gte_ctrl)&&a->gte_cmds==b->gte_cmds);
  assert(a->hi==b->hi&&a->lo==b->lo);assert(!memcmp(a->pc_sxy,b->pc_sxy,sizeof a->pc_sxy)&&!memcmp(a->pc_vertex_tags,b->pc_vertex_tags,sizeof a->pc_vertex_tags));
  if(readmem(a,0x8009e888,4)>p)emitted++;else if(n%8==0)full++;else rejected++;
 }
 printf("1024 original world debug label comparisons PASS: %u emitted, %u depth-rejected, %u buffer-full; RAM, GTE, tags, HI/LO and return\n",emitted,rejected,full);free(base);free(a);free(b);return 0;}

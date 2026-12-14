#include "runtime.h"
#include "pc_options.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
uint32_t room_render_gte_setup_draft(H*);
static uint32_t seed=0x852f7f4u;static uint32_t rng(void){seed=1664525u*seed+1013904223u;return seed;}
int main(int argc,char**argv){assert(argc==2);H*base=calloc(1,sizeof*base),*a=malloc(sizeof*a),*b=malloc(sizeof*b);assert(base&&a&&b&&load_exe(base,argv[1]));
 for(unsigned n=0;n<1024;n++){
  memcpy(a,base,sizeof*a);pc_options=(n&1)?PC_GEOMETRY_CRACK_FIX:0;
  uint32_t sp=0x801ff000,gp=0x80100000;
  for(int i=0;i<24;i++)writemem(a,sp-96+4*i,rng(),4);
  for(int i=0;i<8;i++){writemem(a,0x801014c8u+4*i,rng(),4);writemem(a,0x80101838u+4*i,rng(),4);}
  unsigned pitch=rng(),yaw=rng()>>16,focal=1+(rng()%65535u);
  if(n%4==0){pitch=(unsigned[]){0,1024,2048,3072,4095,32767,32768,65535}[(n/4)%8];yaw=(unsigned[]){0,1024,2048,3072,4095,32767,32768,65535}[(n/32)%8];focal=(unsigned[]){1,127,128,255,256,512,1024,65535}[(n/256+n/4)%8];}
  writemem(a,0x8009e7b8u,pitch,4);writemem(a,0x8009e826u,yaw,2);writemem(a,0x8009d308u,focal,4);
  for(unsigned i=0;i<32;i++){a->gte_ctrl[i]=rng();a->gte_data[i]=rng();a->r[i]=rng();}a->r[0]=0;
  a->r[28]=gp;a->r[29]=sp;a->r[31]=RETURN_PC;a->pc=0x8002f7f4u;a->limit=10000;
  memcpy(b,a,sizeof*b);execute(a,0);uint32_t ret=room_render_gte_setup_draft(b);
  if(a->stopped||b->stopped||a->pc!=RETURN_PC||a->r[29]!=b->r[29]||a->r[2]!=ret){fprintf(stderr,"case %u return original=%08x draft=%08x reason=%s/%s\n",n,a->r[2],ret,a->reason,b->reason);abort();}
  if(memcmp(a->ram,b->ram,sizeof a->ram)){for(unsigned i=0;i<RAM_SIZE;i++)if(a->ram[i]!=b->ram[i]){fprintf(stderr,"case %u RAM %x original=%02x draft=%02x\n",n,i,a->ram[i],b->ram[i]);break;}abort();}
  assert(!memcmp(a->gte_data,b->gte_data,sizeof a->gte_data)&&!memcmp(a->gte_ctrl,b->gte_ctrl,sizeof a->gte_ctrl)&&a->gte_cmds==b->gte_cmds);
  assert(a->hi==b->hi&&a->lo==b->lo);
  assert(!memcmp(a->pc_sxy,b->pc_sxy,sizeof a->pc_sxy)&&!memcmp(a->pc_vertex_tags,b->pc_vertex_tags,sizeof a->pc_vertex_tags));
 }
 puts("JP room GTE setup: 1024 full RAM/GTE/tag/HI-LO/return comparisons PASS; RotMatrix delegated to original library");free(base);free(a);free(b);return 0;
}

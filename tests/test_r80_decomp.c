#include "runtime.h"
#include "pc_options.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
uint32_t gte_nclip_positive_draft(H*,uint32_t,uint32_t,uint32_t);
static uint32_t seed=0x29d6c;static uint32_t rng(void){seed=1664525u*seed+1013904223u;return seed;}
int main(int argc,char**argv){assert(argc==2);H*base=calloc(1,sizeof *base),*a=malloc(sizeof *a),*b=malloc(sizeof *b);assert(base&&a&&b&&load_exe(base,argv[1]));
 unsigned pos=0,nonpos=0;
 for(unsigned n=0;n<1024;n++){
  memcpy(a,base,sizeof *a);pc_options=(n&1)?PC_GEOMETRY_CRACK_FIX:0;
  uint32_t v[3];for(int i=0;i<3;i++){uint32_t x=rng()>>16,y=rng()>>16;v[i]=x|(y<<16);}
  if(n%7==0)v[2]=v[1];if(n%11==0)v[0]=v[1]=v[2];
  a->pc=0x80029d6c;a->r[4]=v[0];a->r[5]=v[1];a->r[6]=v[2];a->r[31]=RETURN_PC;a->r[29]=0x801ff000;a->limit=1000;
  memcpy(b,a,sizeof *b);execute(a,0);uint32_t ret=gte_nclip_positive_draft(b,v[0],v[1],v[2]);
  assert(!a->stopped&&!b->stopped&&a->pc==RETURN_PC&&a->r[2]==ret&&a->r[29]==b->r[29]);
  assert(!memcmp(a->ram,b->ram,sizeof a->ram));assert(!memcmp(a->gte_data,b->gte_data,sizeof a->gte_data));assert(!memcmp(a->gte_ctrl,b->gte_ctrl,sizeof a->gte_ctrl));assert(a->gte_cmds==b->gte_cmds);assert(!memcmp(a->pc_sxy,b->pc_sxy,sizeof a->pc_sxy));
  if(ret)pos++;else nonpos++;
 }
 assert(pos&&nonpos);printf("1024 JP NCLIP semantic cases PASS: %u positive, %u nonpositive; RAM, GTE, stack and return\n",pos,nonpos);free(base);free(a);free(b);return 0;}

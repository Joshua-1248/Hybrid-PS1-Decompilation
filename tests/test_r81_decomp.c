#include "runtime.h"
#include "pc_options.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
uint32_t quad_edges_strict_draft(H*,uint32_t,uint32_t);
uint32_t quad_edges_inclusive_draft(H*,uint32_t,uint32_t);
static uint32_t seed=0x81;static uint32_t rng(void){seed=1664525u*seed+1013904223u;return seed;}
static void half(H*h,uint32_t a,int v){writemem(h,a,(uint16_t)v,2);assert(!h->stopped);}
int main(int argc,char**argv){assert(argc==2);H*base=calloc(1,sizeof*base),*a=malloc(sizeof*a),*b=malloc(sizeof*b);assert(base&&a&&b&&load_exe(base,argv[1]));
 for(int which=0;which<2;which++){
 unsigned returns[2]={0},commands[5]={0};
 for(unsigned n=0;n<1024;n++){
  memcpy(a,base,sizeof*a);pc_options=(n&1)?PC_GEOMETRY_CRACK_FIX:0;uint32_t q=0x80160000,p=0x80160100;
  int xs[4]={-100,-100,100,100},ys[4]={-100,100,100,-100};
  int x=(int)(rng()%401)-200,y=(int)(rng()%401)-200;
  if(n%4==0){for(int i=0;i<4;i++){xs[i]=(int)(rng()>>16)-32768;ys[i]=(int)(rng()>>16)-32768;}}
  else if(n%4==1){x=0;y=0;}else if(n%4==2){x=100;y=0;}
  
  if(which){for(int i=0;i<4;i++){unsigned j=(unsigned[]){0,1,3,2}[i];half(a,q+i*8,xs[j]);half(a,q+i*8+4,ys[j]);}}
  else{for(int i=0;i<4;i++){half(a,q+16+2*i,xs[i]);half(a,q+24+2*i,ys[i]);}half(a,p+20,x);half(a,p+22,y);}
  uint32_t point=(uint16_t)x|((uint32_t)(uint16_t)y<<16);
  a->pc=which?0x8005defc:0x8003abbc;a->r[4]=which?point:q;a->r[5]=which?q:p;a->r[31]=RETURN_PC;a->r[29]=0x801ff000;a->limit=1000;
  memcpy(b,a,sizeof*b);execute(a,0);uint32_t ret=which?quad_edges_inclusive_draft(b,point,q):quad_edges_strict_draft(b,q,p);
  if(a->r[2]!=ret||a->gte_cmds!=b->gte_cmds){fprintf(stderr,"which=%d n=%u original=%u draft=%u commands=%llu/%llu\n",which,n,a->r[2],ret,(unsigned long long)a->gte_cmds,(unsigned long long)b->gte_cmds);abort();}
  assert(!a->stopped&&!b->stopped&&a->pc==RETURN_PC&&a->r[29]==b->r[29]&&ret<=1);assert(!memcmp(a->ram,b->ram,sizeof a->ram));assert(!memcmp(a->gte_data,b->gte_data,sizeof a->gte_data));assert(!memcmp(a->gte_ctrl,b->gte_ctrl,sizeof a->gte_ctrl));assert(!memcmp(a->pc_sxy,b->pc_sxy,sizeof a->pc_sxy));
  if(n%4==1)assert(ret==1);if(n%4==2)assert(ret==(unsigned)which);
  returns[ret]++;assert(a->gte_cmds>=1&&a->gte_cmds<=4);commands[a->gte_cmds]++;
 }
 assert(returns[0]&&returns[1]);printf("JP %08x: 1024 differential cases PASS, false=%u true=%u NCLIP counts=%u/%u/%u/%u\n",which?0x8005defc:0x8003abbc,returns[0],returns[1],commands[1],commands[2],commands[3],commands[4]);
 }
 free(base);free(a);free(b);return 0;}

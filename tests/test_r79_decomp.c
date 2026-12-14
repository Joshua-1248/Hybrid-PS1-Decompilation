#include "runtime.h"
#include "pc_options.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
uint32_t room_emit_black_quad_draft(H*,uint32_t);
static uint32_t seed=0x723207c;static uint32_t rng(void){seed=1664525u*seed+1013904223u;return seed;}
static void write32(H*h,uint32_t addr,uint32_t val){writemem(h,addr,val,4);assert(!h->stopped);}
int main(int argc,char**argv){assert(argc==2);H*base=calloc(1,sizeof *base),*a=malloc(sizeof *a),*b=malloc(sizeof *b);assert(base&&a&&b&&load_exe(base,argv[1]));
 for(unsigned n=0;n<512;n++){
  memcpy(a,base,sizeof *a);pc_options=(n&1)?PC_GEOMETRY_CRACK_FIX:0;
  uint32_t v=0x80160000,p=0x80161000+(n%16)*24,ot=0x80163000;
  for(int i=0;i<4;i++){
   uint32_t x=(uint16_t)(int16_t)((int)(rng()%2048)-1024),y=(uint16_t)(int16_t)((int)(rng()%2048)-1024);
   write32(a,v+8*i,x|(y<<16));write32(a,v+8*i+4,(rng()%1800)+1);
  }
  write32(a,0x8009e888,p);write32(a,0x8009e78c,ot);write32(a,ot+128,rng());for(int i=0;i<6;i++)write32(a,p+4*i,rng());
  gte_write(a,0,1,0x1000);gte_write(a,2,1,0x1000);gte_write(a,4,1,0x1000);gte_write(a,5,1,rng()%100);gte_write(a,6,1,rng()%100);gte_write(a,7,1,rng()%100);gte_write(a,24,1,(rng()%320)<<16);gte_write(a,25,1,(rng()%240)<<16);gte_write(a,26,1,64+rng()%512);
  a->pc=0x8003207c;a->r[4]=v;a->r[31]=RETURN_PC;a->r[29]=0x801ff000;a->limit=1000;a->vblanks=5;
  memcpy(b,a,sizeof *b);execute(a,0);uint32_t ret=room_emit_black_quad_draft(b,v);
  assert(!a->stopped&&!b->stopped&&a->pc==RETURN_PC&&a->r[2]==ret);
  assert(!memcmp(a->ram,b->ram,sizeof a->ram));assert(!memcmp(a->gte_data,b->gte_data,sizeof a->gte_data));assert(!memcmp(a->gte_ctrl,b->gte_ctrl,sizeof a->gte_ctrl));assert(a->gte_cmds==b->gte_cmds);
  assert(!memcmp(a->pc_sxy,b->pc_sxy,sizeof a->pc_sxy));
  for(unsigned i=0;i<PC_VERTEX_TAGS;i++){PCVertexTag*x=&a->pc_vertex_tags[i],*y=&b->pc_vertex_tags[i];assert(x->addr==y->addr&&x->frame==y->frame&&x->v.word==y->v.word&&x->v.x==y->v.x&&x->v.y==y->v.y&&x->v.invz==y->v.invz);}
 }
 puts("512 JP 0x8003207c semantic draft comparisons PASS: complete guest RAM, GTE data/control, projection and ordering-table provenance, observed v0");free(base);free(a);free(b);return 0;}

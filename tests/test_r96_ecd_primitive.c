#include "runtime.h"
#include "pc_options.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#ifdef RETAINED_ORACLE
#include "retained_oracle.h"
#endif
uint32_t ecd_primitive_draft(H*,uint32_t,uint32_t);
static uint32_t seed=0x962b32c;static uint32_t rng(void){seed=1664525u*seed+1013904223u;return seed;}
int main(int argc,char**argv){assert(argc==2);H*base=calloc(1,sizeof*base),*a=malloc(sizeof*a),*b=malloc(sizeof*b);assert(base&&a&&b);
#ifdef RETAINED_ORACLE
 oracle_open(argv[1]);
#else
 assert(load_exe(base,argv[1]));
#endif
 /* Deliberate synthetic data on both paths: no disc bytes required by retained oracle. */
 for(unsigned i=0;i<4096;i++)writemem(base,0x8008f91c+i*4,(uint32_t)(int32_t)lround(65536*sin(i*6.283185307179586/4096)),4);
 unsigned full=0,emitted=0,rejected=0,wide=0,rotating=0;uint64_t iterations=0;
 for(unsigned k=0;k<512;k++){
  memcpy(a,base,sizeof*a);pc_options=(k&1?PC_GEOMETRY_CRACK_FIX:0)|(k&2?PC_NO_WARP:0)|(k&4?PC_NO_AFFINE:0);
  uint32_t sp=0x801ff000,p=0x80160020,ot=0x80165000,e=0x80166000,d=0x80167000;
  for(unsigned i=0;i<64;i++)writemem(a,sp-256+4*i,rng(),4);
  for(unsigned i=0;i<1024;i++)writemem(a,p+4*i,rng(),4);
  writemem(a,0x8009e888,p,4);writemem(a,0x8009e860,k%32==0?p:p+4096,4);writemem(a,0x8009e78c,ot,4);writemem(a,ot+124,rng(),4);
  int16_t ox=rng(),oy=rng(),oz=rng();writemem(a,0x8009e8c4,ox,2);writemem(a,0x8009e8c6,oy,2);writemem(a,0x8009e8ca,oz,2);
  int z=(int[]){-512,-1,0,32,128,512,1024,8192}[(k>>3)&7];
  writemem(a,e+0x14,ox+(int)(rng()%161)-80,2);writemem(a,e+0x16,oz+z,2);writemem(a,e+0x18,oy+(int)(rng()%81)-40,2);writemem(a,e+0x44,rng(),2);
  unsigned segments=(unsigned[]){1,2,3,4,5,7,8,16}[(k>>6)&7];
  writemem(a,d,(k&16)?0x2000:0,2);writemem(a,d+2,segments,2);writemem(a,d+4,(k>>4)%5,2);writemem(a,d+6,(int[]){-200,-1,0,1,30,160,400,1000}[(k>>2)&7],2);writemem(a,d+8,rng(),2);writemem(a,d+10,rng(),2);writemem(a,d+12,rng(),2);
  for(unsigned i=0;i<15;i++)writemem(a,0x80096c3c+4*i,rng(),4);for(unsigned i=0;i<6;i++)writemem(a,0x801031aa+2*i,rng(),2);
  memset(a->gte_ctrl,0,sizeof a->gte_ctrl);for(unsigned i=0;i<32;i++)a->gte_data[i]=rng();gte_write(a,0,1,4096);gte_write(a,2,1,4096);gte_write(a,4,1,4096);gte_write(a,24,1,160u<<16);gte_write(a,25,1,120u<<16);gte_write(a,26,1,256);
  for(unsigned i=16;i<=23;i++)a->r[i]=rng();a->r[30]=rng();a->r[4]=e;a->r[5]=d;a->r[29]=sp;a->r[31]=RETURN_PC;a->pc=0x8002b32c;a->limit=1000000;
  memcpy(b,a,sizeof*b);for(unsigned i=0;i<100000&&a->pc!=RETURN_PC&&!a->stopped;i++)assert(aot_dispatch(a));uint32_t ret=ecd_primitive_draft(b,e,d);
  if(a->stopped||b->stopped||a->pc!=RETURN_PC||a->r[29]!=b->r[29]||a->r[2]!=ret){fprintf(stderr,"case %u ret original=%x draft=%x reason=%s/%s pc=%x/%x\n",k,a->r[2],ret,a->reason,b->reason,a->pc,b->pc);abort();}
  if(memcmp(a->ram,b->ram,sizeof a->ram)){for(unsigned i=0;i<RAM_SIZE;i++)if(a->ram[i]!=b->ram[i]){fprintf(stderr,"case %u RAM %x original=%02x draft=%02x\n",k,i,a->ram[i],b->ram[i]);break;}abort();}
  assert(!memcmp(a->gte_data,b->gte_data,sizeof a->gte_data)&&!memcmp(a->gte_ctrl,b->gte_ctrl,sizeof a->gte_ctrl)&&a->gte_cmds==b->gte_cmds);
  for(unsigned i=0;i<3;i++){const PCVertex*x=&a->pc_sxy[i],*y=&b->pc_sxy[i];assert(x->word==y->word&&x->x==y->x&&x->y==y->y&&x->invz==y->invz);}
  for(unsigned i=0;i<PC_VERTEX_TAGS;i++){const PCVertexTag*x=&a->pc_vertex_tags[i],*y=&b->pc_vertex_tags[i];if(!(x->addr==y->addr&&x->frame==y->frame&&x->v.word==y->v.word&&x->v.x==y->v.x&&x->v.y==y->v.y&&x->v.invz==y->v.invz)){fprintf(stderr,"tag mismatch case %u slot %u A %x %u %x B %x %u %x\n",k,i,x->addr,x->frame,x->v.word,y->addr,y->frame,y->v.word);abort();}}
  assert(a->hi==b->hi&&a->lo==b->lo);for(unsigned i=16;i<=23;i++)assert(a->r[i]==b->r[i]);assert(a->r[30]==b->r[30]&&a->r[31]==b->r[31]);
  uint32_t delta=readmem(a,0x8009e888,4)-p;
  if(k%32==0){assert(!delta);full++;}else if(delta){unsigned step=4096/segments,n=(4096+step-1)/step;assert(delta==64+76*n);emitted++;iterations+=n;if(k&16)rotating++;}else {rejected++;if(z>0)wide++;}
 }
 assert(full&&emitted&&rejected&&wide&&rotating);printf("512 complete ECD primitive comparisons PASS: %u emitted (%u rotating), %u rejected (%u positive-depth), %u full; %llu fan iterations\n",emitted,rotating,rejected,wide,full,(unsigned long long)iterations);free(base);free(a);free(b);return 0;
}

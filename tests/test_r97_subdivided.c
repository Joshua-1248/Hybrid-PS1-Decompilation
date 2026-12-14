#include "runtime.h"
#include "pc_options.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#ifdef RETAINED_ORACLE
#include "retained_oracle.h"
#endif
uint32_t ecd_subdivided_geometry_draft(H*,uint32_t,uint32_t,uint32_t);
static uint32_t seed=0x972cd68;static uint32_t rng(void){seed=1664525u*seed+1013904223u;return seed;}
int main(int argc,char**argv){assert(argc==2);H*base=calloc(1,sizeof*base),*a=malloc(sizeof*a),*b=malloc(sizeof*b);assert(base&&a&&b);
#ifdef RETAINED_ORACLE
 oracle_open(argv[1]);
#else
 assert(load_exe(base,argv[1]));
#endif
 /* Deliberate synthetic data on both paths: no disc bytes required by retained oracle. */
 for(unsigned i=0;i<4096;i++)writemem(base,0x8008f91c+i*4,(uint32_t)(int32_t)lround(65536*sin(i*6.283185307179586/4096)),4);
 /* Synthetic Q12 sin/cos pairs for original Psy-Q matrix routines. */
 for(unsigned i=0;i<4096;i++){double a=i*6.283185307179586/4096;uint32_t pair=(uint16_t)(int16_t)lround(4096*sin(a))|((uint32_t)(uint16_t)(int16_t)lround(4096*cos(a))<<16);writemem(base,0x80098120+4*i,pair,4);}
 unsigned full=0,missing=0,emitted=0,rejected=0,quads=0,partial=0;
 for(unsigned k=0;k<512;k++){
  memcpy(a,base,sizeof*a);pc_options=(k&1?PC_GEOMETRY_CRACK_FIX:0)|(k&2?PC_NO_WARP:0)|(k&4?PC_NO_AFFINE:0);
  uint32_t sp=0x801ff000,p=0x80160020,ot=0x80165000,e=0x80166000,d=0x80167000;
  for(unsigned i=0;i<64;i++)writemem(a,sp-256+4*i,rng(),4);
  for(unsigned i=0;i<1024;i++)writemem(a,p+4*i,rng(),4);
  writemem(a,0x8009e888,p,4);writemem(a,0x8009e860,k%32==0?p:p+4096,4);writemem(a,0x8009e78c,ot,4);writemem(a,ot+128,rng(),4);a->r[28]=0x8009d054;for(unsigned i=0;i<32;i++)writemem(a,0x800a0448+4*i,rng(),4);
  int16_t ox=rng(),oy=rng(),oz=rng();writemem(a,0x8009e8c4,ox,2);writemem(a,0x8009e8c6,oy,2);writemem(a,0x8009e8ca,oz,2);
  int z=(int[]){-512,-1,0,32,128,512,1024,8192}[(k>>3)&7];
  writemem(a,e+0x14,ox+(int)(rng()%641)-320,2);writemem(a,e+0x16,oz+z,2);writemem(a,e+0x18,oy+(int)(rng()%81)-40,2);writemem(a,e+0x44,rng(),2);
  uint32_t idx=(k>>5)%16,texture=0x80101d90+20*idx,mode=((k>>6)&3)*0x800|((k>>4)&3)*0x100|((k&4)?0x40:0);
  uint32_t scale=(uint32_t[]){16384,32768,65536,98304,131072,196608,262144,524288}[(k>>6)&7];
  writemem(a,d,mode,2);writemem(a,d+2,idx,2);writemem(a,e+0x12,k%16,2);writemem(a,e+0x1a,(k&8)?91:90,2);writemem(a,e+0x1e,(k*31)&4095,2);writemem(a,0x801575c0+104*(k%16),oy+(int)(k%81)-40,2);
  for(unsigned i=0;i<5;i++)writemem(a,texture+4*i,rng(),4);writemem(a,texture,k%32==1?0:1,4);writemem(a,texture+14,16+(k%128),2);writemem(a,texture+16,16+(k%96),2);
  writemem(a,0x8009e84c,rng(),4);writemem(a,0x80101005,rng(),1);writemem(a,0x8009e748,(int[]){-1,0,112,113,127,255,32767,-32768}[(k>>6)&7],2);
  memset(a->gte_ctrl,0,sizeof a->gte_ctrl);for(unsigned i=0;i<32;i++)a->gte_data[i]=rng();gte_write(a,0,1,4096);gte_write(a,2,1,4096);gte_write(a,4,1,4096);gte_write(a,24,1,160u<<16);gte_write(a,25,1,120u<<16);gte_write(a,26,1,256);
  for(unsigned i=16;i<=23;i++)a->r[i]=rng();a->r[30]=rng();a->r[4]=e;a->r[5]=d;a->r[6]=scale;a->r[29]=sp;a->r[31]=RETURN_PC;a->pc=0x8002cd68;a->limit=1000000;
  memcpy(b,a,sizeof*b);for(unsigned i=0;i<100000&&a->pc!=RETURN_PC&&!a->stopped;i++)assert(aot_dispatch(a));uint32_t ret=ecd_subdivided_geometry_draft(b,e,d,scale);
  if(a->stopped||b->stopped||a->pc!=RETURN_PC||a->r[29]!=b->r[29]||a->r[2]!=ret){fprintf(stderr,"case %u ret original=%x draft=%x reason=%s/%s pc=%x/%x\n",k,a->r[2],ret,a->reason,b->reason,a->pc,b->pc);abort();}
  if(memcmp(a->ram,b->ram,sizeof a->ram)){for(unsigned i=0;i<RAM_SIZE;i++)if(a->ram[i]!=b->ram[i]){fprintf(stderr,"case %u RAM %x original=%02x draft=%02x\n",k,i,a->ram[i],b->ram[i]);break;}abort();}
  assert(!memcmp(a->gte_data,b->gte_data,sizeof a->gte_data)&&!memcmp(a->gte_ctrl,b->gte_ctrl,sizeof a->gte_ctrl)&&a->gte_cmds==b->gte_cmds);
  for(unsigned i=0;i<3;i++){const PCVertex*x=&a->pc_sxy[i],*y=&b->pc_sxy[i];assert(x->word==y->word&&x->x==y->x&&x->y==y->y&&x->invz==y->invz);}
  for(unsigned i=0;i<PC_VERTEX_TAGS;i++){const PCVertexTag*x=&a->pc_vertex_tags[i],*y=&b->pc_vertex_tags[i];if(!(x->addr==y->addr&&x->frame==y->frame&&x->v.word==y->v.word&&x->v.x==y->v.x&&x->v.y==y->v.y&&x->v.invz==y->v.invz)){fprintf(stderr,"tag mismatch case %u slot %u A %x %u %x B %x %u %x\n",k,i,x->addr,x->frame,x->v.word,y->addr,y->frame,y->v.word);abort();}}
  assert(!memcmp(a->scratchpad,b->scratchpad,sizeof a->scratchpad));assert(a->hi==b->hi&&a->lo==b->lo);for(unsigned i=16;i<=23;i++)assert(a->r[i]==b->r[i]);assert(a->r[30]==b->r[30]&&a->r[31]==b->r[31]);
  uint32_t delta=readmem(a,0x8009e888,4)-p;
  if(k%32==0){assert(!delta);full++;}else if(k%32==1){assert(!delta);missing++;}else if(delta){assert(delta<=160&&delta%40==0);emitted++;quads+=delta/40;if(delta<160)partial++;}else rejected++;
 }
 assert(full&&missing&&emitted&&rejected&&partial);printf("512 subdivided ECD comparisons PASS: %u emitted (%u partial), %u rejected, %u full, %u missing texture; %u FT4 packets\n",emitted,partial,rejected,full,missing,quads);free(base);free(a);free(b);return 0;
}

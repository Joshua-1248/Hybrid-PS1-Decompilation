#include "runtime.h"
#include "pc_options.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
uint32_t project_f4_marker_draft(H*,uint32_t,uint32_t,uint32_t);
static uint32_t seed=0x83;static uint32_t rng(void){seed=1664525u*seed+1013904223u;return seed;}
int main(int argc,char**argv){assert(argc==2);H*base=calloc(1,sizeof*base),*a=malloc(sizeof*a),*b=malloc(sizeof*b);assert(base&&a&&b&&load_exe(base,argv[1]));unsigned yes=0,no=0;
 for(unsigned n=0;n<1024;n++){
  memcpy(a,base,sizeof*a);pc_options=(n&1)?PC_GEOMETRY_CRACK_FIX:0;
  uint32_t p=0x80160020,ot=0x80161000,col=0x80162000,sp=0x801ff000;
  writemem(a,0x8009e888,p,4);writemem(a,0x8009e78c,ot,4);writemem(a,ot+0x74,rng(),4);writemem(a,col,rng(),4);
  for(int i=0;i<6;i++)writemem(a,p+i*4,rng(),4);
  for(int i=0;i<4;i++)writemem(a,sp-16+i*4,rng(),4);
  gte_write(a,0,1,0x1000);gte_write(a,2,1,0x1000);gte_write(a,4,1,0x1000);
  /* MVMVA uses rotation matrix and translation; vary both positions and
   * translation, with explicit screen-boundary cases under identity. */
  int x=(int)(rng()%601)-300,z=(int)(rng()%601)-300;
  if(n%4==0){x=(int[]){-160,-159,159,160,0,0,0,0}[(n/4)%8];z=(int[]){0,0,0,0,-90,-89,149,150}[(n/4)%8];}
  else{gte_write(a,5,1,(rng()%21)-10);gte_write(a,6,1,(rng()%21)-10);gte_write(a,7,1,(rng()%21)-10);}
  a->r[4]=(uint32_t)x;a->r[5]=(uint32_t)z;a->r[6]=col;a->r[29]=sp;a->r[31]=RETURN_PC;a->pc=0x8002fa1c;a->limit=1000;a->vblanks=10;
  memcpy(b,a,sizeof*b);execute(a,0);uint32_t ret=project_f4_marker_draft(b,x,z,col);
  assert(!a->stopped&&!b->stopped&&a->pc==RETURN_PC&&a->r[29]==b->r[29]&&a->r[2]==ret);
  if(memcmp(a->ram,b->ram,sizeof a->ram)){for(unsigned i=0;i<RAM_SIZE;i++)if(a->ram[i]!=b->ram[i]){fprintf(stderr,"case %u RAM %x original=%02x draft=%02x\n",n,i,a->ram[i],b->ram[i]);break;}abort();}
  assert(!memcmp(a->gte_data,b->gte_data,sizeof a->gte_data)&&!memcmp(a->gte_ctrl,b->gte_ctrl,sizeof a->gte_ctrl)&&a->gte_cmds==b->gte_cmds);
  assert(!memcmp(a->pc_sxy,b->pc_sxy,sizeof a->pc_sxy)&&!memcmp(a->pc_vertex_tags,b->pc_vertex_tags,sizeof a->pc_vertex_tags));
  if(readmem(a,0x8009e888,4)==p+24)yes++;else no++;
 }
 assert(yes&&no);printf("JP projected F4 marker: %u emitted, %u rejected, 1024 RAM/GTE/return comparisons PASS\n",yes,no);free(base);free(a);free(b);return 0;}

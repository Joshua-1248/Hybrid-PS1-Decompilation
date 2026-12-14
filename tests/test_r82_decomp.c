#include "runtime.h"
#include "pc_options.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
void screen_clipped_ft4_draft(H*,uint32_t,uint32_t,uint32_t,uint32_t,uint32_t);
static uint32_t seed=0x82;static uint32_t rng(void){seed=1664525u*seed+1013904223u;return seed;}
int main(int argc,char**argv){assert(argc==2);H*base=calloc(1,sizeof*base),*a=malloc(sizeof*a),*b=malloc(sizeof*b);assert(base&&a&&b&&load_exe(base,argv[1]));unsigned emitted=0,rejected=0;
 for(unsigned n=0;n<1024;n++){
  memcpy(a,base,sizeof*a);pc_options=(n&1)?PC_GEOMETRY_CRACK_FIX:0;
  const uint32_t packet=0x80160020,ot=0x80161000,uv=0x80162000,xy=0x80162100;
  a->r[28]=0x80100000;a->r[29]=0x801ff000;a->r[31]=RETURN_PC;
  writemem(a,0x8009e888,packet,4);writemem(a,0x8009e78c,ot,4);writemem(a,ot+128,rng(),4);
  for(int i=0;i<10;i++)writemem(a,packet+i*4,rng(),4);
  for(int i=0;i<3;i++)writemem(a,uv+i*4,rng(),4);
  writemem(a,0x8009e84c,rng(),4);writemem(a,a->r[28]+0x17f8,rng(),4);
  for(int i=0;i<4;i++){
   int x=(int)(rng()%1801)-900,y=(int)(rng()%1801)-900;
   switch(n%8){case 0:x=-1;break;case 1:x=320;break;case 2:y=-1;break;case 3:y=240;break;case 4:x=i&1?319:0;y=i&2?239:0;break;case 5:x=i&1?400:-400;y=i&2?300:-300;break;default:break;}
   writemem(a,xy+4*i,(uint16_t)x|((uint32_t)(uint16_t)y<<16),4);
  }
  a->r[4]=uv;a->r[5]=xy;a->r[6]=xy+4;a->r[7]=xy+8;writemem(a,a->r[29]+16,xy+12,4);a->pc=0x8002fd7c;a->limit=1000;a->vblanks=10;
  memcpy(b,a,sizeof*b);execute(a,0);screen_clipped_ft4_draft(b,uv,xy,xy+4,xy+8,xy+12);
  assert(!a->stopped&&!b->stopped&&a->pc==RETURN_PC&&a->r[29]==b->r[29]);
  if(memcmp(a->ram,b->ram,sizeof a->ram)){for(unsigned i=0;i<RAM_SIZE;i++)if(a->ram[i]!=b->ram[i]){fprintf(stderr,"case %u RAM %x original=%02x draft=%02x\n",n,i,a->ram[i],b->ram[i]);break;}abort();}
  assert(!memcmp(a->gte_data,b->gte_data,sizeof a->gte_data)&&!memcmp(a->gte_ctrl,b->gte_ctrl,sizeof a->gte_ctrl));
  assert(!memcmp(a->pc_vertex_tags,b->pc_vertex_tags,sizeof a->pc_vertex_tags));
  int accept=readmem(a,0x8009e888,4)==packet+40;if(n%8<4)assert(!accept);if(n%8==4||n%8==5)assert(accept);if(accept)emitted++;else rejected++;
 }
 printf("JP screen-clipped FT4: %u accepted, %u rejected, 1024 RAM/GTE/tag comparisons PASS\n",emitted,rejected);free(base);free(a);free(b);return 0;}

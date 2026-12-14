#include "runtime.h"
#include "pc_options.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
uint32_t project_line_f2_draft(H*,uint32_t,uint32_t,uint32_t,uint32_t);
static uint32_t seed=0x84;static uint32_t rng(void){seed=1664525u*seed+1013904223u;return seed;}
int main(int argc,char**argv){assert(argc==2);H*base=calloc(1,sizeof*base),*a=malloc(sizeof*a),*b=malloc(sizeof*b);assert(base&&a&&b&&load_exe(base,argv[1]));unsigned yes=0,no=0;
 for(unsigned n=0;n<1024;n++){
  memcpy(a,base,sizeof*a);pc_options=(n&1)?PC_GEOMETRY_CRACK_FIX:0;
  uint32_t p=0x80160020,ot=0x80161000,p1=0x80162000,p2=p1+8,sp=0x801ff000;
  writemem(a,0x8009e888,p,4);writemem(a,0x8009e78c,ot,4);writemem(a,ot+0x74,rng(),4);writemem(a,0x8009e75c,rng(),4);
  for(int i=0;i<4;i++)writemem(a,p+4*i,rng(),4);
  /* Random upper halfwords and scratch must be preserved exactly. */
  for(int i=0;i<10;i++)writemem(a,sp-40+4*i,rng(),4);
  writemem(a,sp+16,p2,4);for(int i=0;i<3;i++)writemem(a,sp+20+4*i,rng(),4);
  int x=(int)(rng()%61)-30,z=(int)(rng()%61)-30;unsigned shift=rng()%4;
  int ax=(int)(rng()%1601)-800,az=(int)(rng()%1601)-800,bx=(int)(rng()%1601)-800,bz=(int)(rng()%1601)-800;
  if(n%4==0){x=z=0;shift=0;ax=(int[]){-160,-159,159,160,0,0,0,0}[(n/4)%8];az=(int[]){0,0,0,0,-90,-89,149,150}[(n/4)%8];bx=(int[]){149,150,-160,-159,0,160,0,0}[(n/32)%8];bz=(int[]){-90,-89,0,150,1000,0,149,150}[(n/128)%8];}
  writemem(a,p1,(uint16_t)ax,2);writemem(a,p1+4,(uint16_t)az,2);writemem(a,p2,(uint16_t)bx,2);writemem(a,p2+4,(uint16_t)bz,2);
  gte_write(a,0,1,0x1000);gte_write(a,2,1,0x1000);gte_write(a,4,1,0x1000);
  if(n%4!=0){gte_write(a,5,1,(rng()%21)-10);gte_write(a,6,1,(rng()%21)-10);gte_write(a,7,1,(rng()%21)-10);}
  a->r[4]=x;a->r[5]=z;a->r[6]=shift;a->r[7]=p1;a->r[29]=sp;a->r[31]=RETURN_PC;a->pc=0x8002fb88;a->limit=1000;a->vblanks=10;
  memcpy(b,a,sizeof*b);execute(a,0);uint32_t ret=project_line_f2_draft(b,x,z,shift,p1);
  if(a->stopped||b->stopped||a->pc!=RETURN_PC||a->r[29]!=b->r[29]||a->r[2]!=ret){fprintf(stderr,"case %u original return %08x draft %08x\n",n,a->r[2],ret);abort();}
  if(memcmp(a->ram,b->ram,sizeof a->ram)){for(unsigned i=0;i<RAM_SIZE;i++)if(a->ram[i]!=b->ram[i]){fprintf(stderr,"case %u RAM %x original=%02x draft=%02x\n",n,i,a->ram[i],b->ram[i]);break;}abort();}
  assert(!memcmp(a->gte_data,b->gte_data,sizeof a->gte_data)&&!memcmp(a->gte_ctrl,b->gte_ctrl,sizeof a->gte_ctrl)&&a->gte_cmds==b->gte_cmds);
  assert(!memcmp(a->pc_sxy,b->pc_sxy,sizeof a->pc_sxy)&&!memcmp(a->pc_vertex_tags,b->pc_vertex_tags,sizeof a->pc_vertex_tags));
  if(readmem(a,0x8009e888,4)==p+16)yes++;else no++;
 }
 assert(yes&&no);printf("JP projected F2 line: %u emitted, %u rejected, 1024 full RAM/GTE/return comparisons PASS\n",yes,no);free(base);free(a);free(b);return 0;}

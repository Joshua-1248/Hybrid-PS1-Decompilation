#include "runtime.h"
#include "pc_options.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
uint32_t ecd_radial_draft(H*,uint32_t,uint32_t);
static uint32_t seed=0x952bfc0;static uint32_t rng(void){seed=1664525u*seed+1013904223u;return seed;}
int main(int argc,char**argv){assert(argc==2);H*base=calloc(1,sizeof*base),*a=malloc(sizeof*a),*b=malloc(sizeof*b);assert(base&&a&&b&&load_exe(base,argv[1]));unsigned full=0,emitted=0,rejected=0;
 for(unsigned k=0;k<1024;k++){
  memcpy(a,base,sizeof*a);pc_options=(k&1?PC_GEOMETRY_CRACK_FIX:0)|(k&2?PC_NO_WARP:0)|(k&4?PC_NO_AFFINE:0);
  uint32_t sp=0x801ff000,p=0x80160020,ot=0x80161000,e=0x80162000,d=0x80163000;
  for(int i=0;i<64;i++)writemem(a,sp-256+4*i,rng(),4);
  for(int i=0;i<64;i++)writemem(a,p+4*i,rng(),4);
  writemem(a,0x8009e888,p,4);writemem(a,0x8009e860,k%32==0?p:p+512,4);writemem(a,0x8009e78c,ot,4);writemem(a,ot+128,rng(),4);
  int16_t ox=rng(),oy=rng(),oz=rng();writemem(a,0x8009e8c4,ox,2);writemem(a,0x8009e8c6,oy,2);writemem(a,0x8009e8ca,oz,2);
  int z=(int[]){-512,-1,0,32,128,512,1024,8192}[(k>>3)&7];
  writemem(a,e+0x14,ox+(int)(rng()%161)-80,2);writemem(a,e+0x16,oz+z,2);writemem(a,e+0x18,oy+(int)(rng()%81)-40,2);writemem(a,e+0x1e,(int[]){0,64,512,1024,2048,3072,4095,-1024}[(k>>6)&7],2);
  writemem(a,e+8,(uint32_t[]){16384,32768,65536,98304,131072,196608,262144,524288}[(k>>7)&7],4);
  uint32_t idx=(k>>5)%16,texture=0x80101d90+20*idx,mode=((rng()>>24)&3)*0x800|((rng()>>24)&3)*0x100;
  writemem(a,d,mode,2);writemem(a,d+2,idx,2);writemem(a,d+4,64+(k%64),2);writemem(a,d+6,128+(k%128),2);writemem(a,d+8,(k&32)?-32:64,2);for(unsigned i=0;i<5;i++)writemem(a,texture+4*i,rng(),4);
  writemem(a,texture,1,4);writemem(a,texture+14,(k&0x100)?128:32,2);writemem(a,texture+16,(k&0x200)?64:48,2);
  writemem(a,0x80101005,rng(),1);writemem(a,0x8009e748,(int[]){-1,0,112,113,127,255,32767,-32768}[(k>>6)&7],2);writemem(a,0x8009e84c,rng(),4);
  writemem(a,0x80097e1c,((k>>4)&3)*32,4);writemem(a,0x8009d308,256+(k%64),4);writemem(a,0x800ee2ee,rng(),2);a->r[28]=0x8009d054;writemem(a,a->r[28]+0x1738,ot,4);
  memset(a->gte_ctrl,0,sizeof a->gte_ctrl);for(unsigned i=0;i<32;i++)a->gte_data[i]=rng();
  gte_write(a,0,1,4096);gte_write(a,2,1,4096);gte_write(a,4,1,4096);gte_write(a,24,1,160u<<16);gte_write(a,25,1,120u<<16);gte_write(a,26,1,256);
  for(unsigned i=16;i<=23;i++)a->r[i]=rng();a->r[30]=rng();a->r[4]=e;a->r[5]=d;a->r[29]=sp;a->r[31]=RETURN_PC;a->pc=0x8002bfc0;a->limit=100000;
  memcpy(b,a,sizeof*b);execute(a,0);uint32_t ret=ecd_radial_draft(b,e,d);
  if(a->stopped||b->stopped||a->pc!=RETURN_PC||a->r[29]!=b->r[29]||a->r[2]!=ret){fprintf(stderr,"case %u ret original=%x draft=%x reason=%s/%s pc=%x/%x\n",k,a->r[2],ret,a->reason,b->reason,a->pc,b->pc);abort();}
  if(memcmp(a->ram,b->ram,sizeof a->ram)){for(unsigned i=0;i<RAM_SIZE;i++)if(a->ram[i]!=b->ram[i]){fprintf(stderr,"case %u RAM %x original=%02x draft=%02x\n",k,i,a->ram[i],b->ram[i]);break;}abort();}
  assert(!memcmp(a->gte_data,b->gte_data,sizeof a->gte_data)&&!memcmp(a->gte_ctrl,b->gte_ctrl,sizeof a->gte_ctrl)&&a->gte_cmds==b->gte_cmds);
  /* Struct padding is unspecified by C; compare every meaningful field. */
  for(unsigned i=0;i<3;i++){const PCVertex*x=&a->pc_sxy[i],*y=&b->pc_sxy[i];assert(x->word==y->word&&x->x==y->x&&x->y==y->y&&x->invz==y->invz);}
  for(unsigned i=0;i<PC_VERTEX_TAGS;i++){const PCVertexTag*x=&a->pc_vertex_tags[i],*y=&b->pc_vertex_tags[i];assert(x->addr==y->addr&&x->frame==y->frame&&x->v.word==y->v.word&&x->v.x==y->v.x&&x->v.y==y->v.y&&x->v.invz==y->v.invz);}
  assert(a->hi==b->hi&&a->lo==b->lo);
  if(k%32==0){assert(readmem(a,0x8009e888,4)==p);full++;}else if(readmem(a,0x8009e888,4)==p+156){emitted++;}else {assert(readmem(a,0x8009e888,4)==p+12);rejected++;}
 }
 assert(full&&emitted&&rejected);printf("1024 ECD radial effect comparisons PASS: %u emitted, %u rejected, %u full buffer\n",emitted,rejected,full);free(base);free(a);free(b);return 0;
}

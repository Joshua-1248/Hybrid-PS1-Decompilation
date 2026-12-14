#include "runtime.h"
#include "pc_options.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "retained_oracle.h"
uint32_t ecd_render_model_draft(H*,uint32_t,uint32_t,uint32_t);
uint32_t model_render_setup_draft(H*,uint32_t,uint32_t,uint32_t,uint32_t);
extern uint32_t seam[2][16],seam_count[2];
static uint32_t seed=0x972e0ac;static uint32_t rng(void){seed=1664525u*seed+1013904223u;return seed;}
static void w(H*h,uint32_t a,uint32_t v,unsigned n){writemem(h,a,v,n);}
int main(int argc,char**argv){assert(argc==3);int setup=!strcmp(argv[2],"setup");oracle_open(argv[1]);H*base=calloc(1,sizeof*base),*a=malloc(sizeof*a),*b=malloc(sizeof*b);assert(base&&a&&b);
 for(unsigned i=0;i<4096;i++)w(base,0x8008f91c+i*4,(uint32_t)(int32_t)lround(65536*sin(i*6.283185307179586/4096)),4);
 /* Synthetic Q12 sin/cos pairs for original Psy-Q matrix routines. */
 for(unsigned i=0;i<4096;i++){double a=i*6.283185307179586/4096;uint32_t pair=(uint16_t)(int16_t)lround(4096*sin(a))|((uint32_t)(uint16_t)(int16_t)lround(4096*cos(a))<<16);writemem(base,0x80098120+4*i,pair,4);}
 unsigned full=0,reject=0,submitted=0;
 for(unsigned k=0;k<512;k++){
 memcpy(a,base,sizeof*a);pc_options=(k&1?PC_GEOMETRY_CRACK_FIX:0)|(k&2?PC_NO_WARP:0)|(k&4?PC_NO_AFFINE:0);
 uint32_t sp=0x801ff000,p=0x80160020,ot=0x80165000,e=0x80166000,d=0x80167000,gp=0x8009d054;
 for(unsigned i=0;i<256;i++)w(a,sp-1024+4*i,rng(),4);
 for(unsigned i=0;i<64;i++)w(a,0x800a0490+4*i,rng(),4);
 w(a,0x8009e888,p,4);w(a,0x8009e860,k%32==0?p:p+4096,4);w(a,0x8009e78c,ot,4);
 int16_t ox=rng(),oy=rng(),oz=rng();w(a,0x8009e8c4,ox,2);w(a,0x8009e8c6,oy,2);w(a,0x8009e8ca,oz,2);
 int z=(int[]){-128,0,80,81,128,512,1024,8192}[(k>>3)&7];w(a,e+0x14,ox+(int)(rng()%161)-80,2);w(a,e+0x16,oz+z,2);w(a,e+0x18,oy+(int)(rng()%81)-40,2);w(a,e+0x1e,rng()&4095,2);
 w(a,e+4,(k&16)?0x1000000:0,4);w(a,e+8,(k&32)?65536:32768,4);w(a,d,((k>>6)&7)*256,2);w(a,d+2,k&127,2);w(a,d+4,k%4,2);
 w(a,0x8009e748,(int[]){-1,0,112,113,127,255,32767,-32768}[(k>>6)&7],2);w(a,0x8009e74a,k&64,2);w(a,0x8009e84c,rng(),4);w(a,0x80101005,rng(),1);
 memset(a->gte_ctrl,0,sizeof a->gte_ctrl);for(unsigned i=0;i<32;i++)a->gte_data[i]=rng();gte_write(a,0,1,4096);gte_write(a,2,1,4096);gte_write(a,4,1,4096);gte_write(a,24,1,160u<<16);gte_write(a,25,1,120u<<16);gte_write(a,26,1,256);
 for(unsigned i=16;i<=23;i++)a->r[i]=rng();a->r[30]=rng();a->r[4]=e;a->r[5]=d;a->r[6]=k%8;a->r[28]=gp;a->r[29]=sp;a->r[31]=RETURN_PC;a->pc=0x8002e0ac;a->limit=1000000;
 if(setup){
  a->pc=0x8002dc44;a->r[4]=k&127;a->r[5]=(int16_t)(k*3-768);a->r[6]=(int32_t)(k%161)-80;a->r[7]=(int32_t)(k%81)-40;
  for(unsigned i=0;i<15;i++)w(a,sp+16+4*i,rng(),4);
  w(a,sp+16,z,2);w(a,sp+20,(int16_t)(k*137-32768),2);w(a,sp+60,(k&32)?65536:32768,4);w(a,sp+64,k%256,4);
  w(a,0x8009d308,256+(k%64),4);w(a,ot+0x98,320,4);w(a,ot+0x9c,120,4);
 }
 memcpy(b,a,sizeof*b);memset(seam,0,sizeof seam);memset(seam_count,0,sizeof seam_count);
 for(unsigned i=0;i<100000&&a->pc!=RETURN_PC&&!a->stopped;i++)assert(aot_dispatch(a));
 uint32_t expected[2][16],counts[2];memcpy(expected,seam,sizeof seam);memcpy(counts,seam_count,sizeof counts);memset(seam,0,sizeof seam);memset(seam_count,0,sizeof seam_count);
 uint32_t ret=setup?model_render_setup_draft(b,b->r[4],b->r[5],b->r[6],b->r[7]):ecd_render_model_draft(b,e,d,k%8);
 if(a->stopped||b->stopped||a->pc!=RETURN_PC||a->r[29]!=b->r[29]||a->r[2]!=ret){fprintf(stderr,"case %u ret original=%x draft=%x reason=%s/%s pc=%x/%x\n",k,a->r[2],ret,a->reason,b->reason,a->pc,b->pc);abort();}
 if(memcmp(a->ram,b->ram,sizeof a->ram)){for(unsigned i=0;i<RAM_SIZE;i++)if(a->ram[i]!=b->ram[i]){fprintf(stderr,"case %u RAM %x original=%02x draft=%02x\n",k,i,a->ram[i],b->ram[i]);break;}abort();}
 if(memcmp(expected,seam,sizeof seam)||memcmp(counts,seam_count,sizeof counts)){for(unsigned j=0;j<2;j++)for(unsigned i=0;i<8;i++)if(expected[j][i]!=seam[j][i])fprintf(stderr,"case %u seam %u arg %u %x/%x\n",k,j,i,expected[j][i],seam[j][i]);abort();}
 assert(!memcmp(a->gte_data,b->gte_data,sizeof a->gte_data)&&!memcmp(a->gte_ctrl,b->gte_ctrl,sizeof a->gte_ctrl)&&a->gte_cmds==b->gte_cmds);assert(!memcmp(a->scratchpad,b->scratchpad,sizeof a->scratchpad));
 for(unsigned i=0;i<3;i++){const PCVertex*x=&a->pc_sxy[i],*y=&b->pc_sxy[i];assert(x->word==y->word&&x->x==y->x&&x->y==y->y&&x->invz==y->invz);}
 for(unsigned i=0;i<PC_VERTEX_TAGS;i++){const PCVertexTag*x=&a->pc_vertex_tags[i],*y=&b->pc_vertex_tags[i];assert(x->addr==y->addr&&x->frame==y->frame&&x->v.word==y->v.word&&x->v.x==y->v.x&&x->v.y==y->v.y&&x->v.invz==y->v.invz);}
 assert(a->hi==b->hi&&a->lo==b->lo);for(unsigned i=16;i<=23;i++)assert(a->r[i]==b->r[i]);assert(a->r[30]==b->r[30]&&a->r[31]==b->r[31]);
 if(!setup&&k%32==0){assert(!counts[0]);full++;}else if(counts[0])submitted++;else reject++;
 }
 if(setup){assert(submitted==512);printf("512 model setup comparisons PASS: %u submitted to shared renderer seam\n",submitted);}else{assert(full&&reject&&submitted);printf("512 ECD model wrapper comparisons PASS: %u submitted to shared renderer seam, %u depth rejected, %u full\n",submitted,reject,full);}free(base);free(a);free(b);return 0;
}

#include "runtime.h"
#include "pc_options.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include "retained_oracle.h"
uint32_t room_flat_subdivision_draft(H*,uint32_t,int32_t);
uint32_t room_textured_subdivision_draft(H*,uint32_t,int32_t,uint32_t);
uint32_t model_file_load_draft(H*,uint32_t);
extern uint32_t seam_trace[40],seam_count;
static uint32_t seed=0x1003213c;static uint32_t rng(void){seed=1664525u*seed+1013904223u;return seed;}
static void w(H*h,uint32_t a,uint32_t v,unsigned n){writemem(h,a,v,n);}
static void run(H*h){for(unsigned i=0;i<100000&&h->pc!=RETURN_PC&&!h->stopped;i++)assert(aot_dispatch(h));assert(h->pc==RETURN_PC&&!h->stopped);}
static void compare(H*a,H*b,uint32_t ret,unsigned k){
 if(a->r[2]!=ret||b->stopped||a->r[29]!=b->r[29]){fprintf(stderr,"case %u ret %08x/%08x reason=%s\n",k,a->r[2],ret,b->reason);abort();}
 if(memcmp(a->ram,b->ram,RAM_SIZE)){for(unsigned i=0;i<RAM_SIZE;i++)if(a->ram[i]!=b->ram[i]){fprintf(stderr,"case %u RAM %08x %02x/%02x\n",k,i,a->ram[i],b->ram[i]);break;}for(unsigned j=0;j<32;j++)if(a->gte_data[j]!=b->gte_data[j])fprintf(stderr,"D%u %x/%x\n",j,a->gte_data[j],b->gte_data[j]);for(unsigned j=0;j<24;j+=4)fprintf(stderr,"P%u %x/%x\n",j,readmem(a,0x80160000+j,4),readmem(b,0x80160000+j,4));fprintf(stderr,"gte cmds %llu/%llu\n",(unsigned long long)a->gte_cmds,(unsigned long long)b->gte_cmds);abort();}
 assert(!memcmp(a->gte_data,b->gte_data,sizeof a->gte_data)&&!memcmp(a->gte_ctrl,b->gte_ctrl,sizeof a->gte_ctrl)&&a->gte_cmds==b->gte_cmds);
 assert(!memcmp(a->scratchpad,b->scratchpad,sizeof a->scratchpad));
 assert(a->hi==b->hi&&a->lo==b->lo);
 for(unsigned i=16;i<=23;i++)assert(a->r[i]==b->r[i]);assert(a->r[30]==b->r[30]&&a->r[31]==b->r[31]);
 for(unsigned i=0;i<3;i++){PCVertex*x=&a->pc_sxy[i],*y=&b->pc_sxy[i];assert(x->word==y->word&&x->x==y->x&&x->y==y->y&&x->invz==y->invz);}
 for(unsigned i=0;i<PC_VERTEX_TAGS;i++){PCVertexTag*x=&a->pc_vertex_tags[i],*y=&b->pc_vertex_tags[i];assert(x->addr==y->addr&&x->frame==y->frame&&x->v.word==y->v.word&&x->v.x==y->v.x&&x->v.y==y->v.y&&x->v.invz==y->v.invz);}
}
int main(int argc,char**argv){assert(argc==2);oracle_open(argv[1]);H*a=calloc(1,sizeof*a),*b=malloc(sizeof*b);assert(a&&b);
 for(unsigned mode=0;mode<2;mode++){
  unsigned empty=0,emitted=0,multiple=0,flat=0,textured=0;
  for(unsigned k=0;k<1024;k++){
   memset(a,0,sizeof*a);pc_options=(k&1?PC_NO_WARP:0)|(k&2?PC_NO_AFFINE:0); /* retail clipping, not optional PC near fix */
   uint32_t sp=0x801ff000,p=0x80160000,ot=0x80165000,v=0x80166000,uv=0x80166100,gp=0x8009d054;
   for(unsigned i=0;i<256;i++)w(a,sp-1024+4*i,rng(),4);
   for(unsigned i=0;i<512;i++)w(a,p+4*i,rng(),4);
   w(a,0x8009e888,p,4);w(a,0x8009e78c,ot,4);w(a,ot+128,rng(),4);w(a,0x8009e84c,rng(),4);w(a,0x8009e972,rng(),2);w(a,gp+0x191c,rng(),2);
   int z=(int[]){-256,-1,0,40,159,160,200,767,768,1000,2000,2001,3000,8192,32767,-32768}[(k>>3)&15];
   int dz=(int[]){0,16,100,400}[(k>>7)&3];int x=(int)(rng()%1024)-512,y=(int)(rng()%1024)-512;
   for(unsigned i=0;i<4;i++){w(a,v+8*i,x+(i&1?128:0),2);w(a,v+8*i+2,y+(i&2?128:0),2);w(a,v+8*i+4,z+(i&1?dz:0)+(i&2?-dz:0),2);w(a,v+8*i+6,rng(),2);}
   w(a,uv,rng(),4);gte_write(a,0,1,4096);gte_write(a,2,1,4096);gte_write(a,4,1,4096);gte_write(a,24,1,160u<<16);gte_write(a,25,1,120u<<16);gte_write(a,26,1,256);gte_write(a,27,1,256);gte_write(a,28,1,0x400000);
   for(unsigned i=16;i<=23;i++)a->r[i]=rng();a->r[28]=gp;a->r[29]=sp;a->r[31]=RETURN_PC;a->r[4]=v;a->r[5]=(k>>1)%3;a->r[6]=uv;a->pc=mode?0x80032610:0x8003213c;a->limit=1000000;
   memcpy(b,a,sizeof*b);run(a);uint32_t ret=mode?room_textured_subdivision_draft(b,v,b->r[5],uv):room_flat_subdivision_draft(b,v,b->r[5]);compare(a,b,ret,k);
   uint32_t end=readmem(a,0x8009e888,4);unsigned n=0;for(uint32_t q=p;q<end;){uint32_t size=readmem(a,q+3,1);assert(size==5||size==12);flat+=size==5;textured+=size==12;q+=4*(size+1);n++;}empty+=!n;emitted+=!!n;multiple+=n>1;
  }
  assert(empty&&emitted&&multiple&&flat);if(mode)assert(textured);printf("%s 1024 comparisons PASS: %u empty, %u emitted (%u multiple), %u F4 and %u GT4 packets\n",mode?"textured":"flat",empty,emitted,multiple,flat,textured);
 }
 for(unsigned k=0;k<512;k++){
  memset(a,0,sizeof*a);pc_options=0;uint32_t sp=0x801ff000,gp=0x8009d054,start=0x80160000,count=k%9;
  for(unsigned i=0;i<64;i++)w(a,sp-256+4*i,rng(),4);
  w(a,gp+0x1890,start,4);w(a,gp+0x1900,0x10000+k,4);w(a,gp+0x176a,k%2?65534:k,2);w(a,start-4,4+count*8+count*64+k%4,4);w(a,start,count,4);
  for(unsigned i=0;i<count;i++){w(a,start+4+4*i,64,4);w(a,start+4+4*count+4*i,(k+i*3)%32,4);}
  for(unsigned i=16;i<=23;i++)a->r[i]=rng();a->r[4]=0x80167000;a->r[28]=gp;a->r[29]=sp;a->r[31]=RETURN_PC;a->pc=0x8002a0fc;a->limit=1000000;
  memcpy(b,a,sizeof*b);seam_count=0;run(a);uint32_t trace[40],n=seam_count;memcpy(trace,seam_trace,n*4);seam_count=0;uint32_t ret=model_file_load_draft(b,b->r[4]);compare(a,b,ret,k);assert(n==seam_count&&!memcmp(trace,seam_trace,n*4));
 }
 printf("model-file loader 512 comparisons PASS (CD load and relocation seams)\n");free(a);free(b);return 0;
}

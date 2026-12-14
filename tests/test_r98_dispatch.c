#include "runtime.h"
#include "pc_options.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include "retained_oracle.h"
void ecd_dispatch_draft(H*,uint32_t);
extern uint32_t dispatch_trace[16][10],dispatch_count,dispatch_angle;
static uint32_t seed=0x982ef20;static uint32_t rng(void){seed=1664525u*seed+1013904223u;return seed;}
static void w(H*h,uint32_t a,uint32_t v,unsigned n){writemem(h,a,v,n);}
int main(int argc,char**argv){assert(argc==2||argc==3);oracle_open(argv[1]);H*a=calloc(1,sizeof*a),*b=malloc(sizeof*b);assert(a&&b);
 uint32_t targets[]={0x8002f044,0x8002f094,0x8002f0ac,0x8002f0c8,0x8002f198,0x8002f254,0x8002f2cc,0x8002f3a4,0x8002f4ac,0x8002f548,0x8002f5e8,0x8002f5fc,0x8002f614,0x8002f6bc};unsigned total=0,converted=0,bytype[16]={0};
 if(argc==3){FILE*f=fopen(argv[2],"rb");assert(f);assert(!fseek(f,2048+0x1d20,SEEK_SET));for(unsigned i=0;i<14;i++){unsigned char b[4];assert(fread(b,1,4,f)==4);targets[i]=(uint32_t)b[0]|(uint32_t)b[1]<<8|(uint32_t)b[2]<<16|(uint32_t)b[3]<<24;}assert(!fclose(f));}
 for(unsigned k=0;k<1024;k++){
  memset(a,0,sizeof*a);uint32_t sp=0x801ff000,e=0x80166000,d=0x80167000,gp=0x8009d054,index=k%64,kind=k%16,src=0x80168000;pc_options=0;
  /* Synthetic coverage table by default; optional authenticated JP retail table. */
  for(unsigned i=0;i<14;i++)w(a,0x80011d20+4*i,targets[i],4);
  for(unsigned i=0;i<64;i++)w(a,sp-256+4*i,rng(),4);for(unsigned i=0;i<64;i++)w(a,e+2*i,rng(),2);for(unsigned i=0;i<64;i++)w(a,0x800a0540+2*i,rng(),2);for(unsigned i=0;i<32;i++)w(a,d+2*i,rng(),2);
  w(a,e+4,((k&16)?0:0x80000000u)|((k&32)?64:0),4);w(a,e+8,65536+(rng()&65535),4);w(a,e+0xc,src,4);w(a,src,index,2);w(a,e+0x4c,index,2);w(a,e+0x1e,(k*137)&4095,2);w(a,e+0x6a,(k>>6)%8,2);w(a,0x8008e55c+4*index,d,4);
  w(a,d,kind|((k&64)?0x4000:0)|((k&128)?0x8000:0)|((k&256)?0x80:0),2);w(a,d+2,(k&512)?0:1,2);w(a,0x80156da0,k&64,4);w(a,0x8009e97c,(k>>7)%6,4);w(a,0x8009e7f4,k%512,2);
  for(unsigned i=16;i<=23;i++)a->r[i]=rng();a->r[30]=rng();a->r[4]=e;a->r[28]=gp;a->r[29]=sp;a->r[31]=RETURN_PC;a->pc=0x8002ef20;a->limit=1000000;
  memcpy(b,a,sizeof*b);dispatch_angle=(k*71)&4095;dispatch_count=0;memset(dispatch_trace,0,sizeof dispatch_trace);
  for(unsigned i=0;i<100000&&a->pc!=RETURN_PC&&!a->stopped;i++)assert(aot_dispatch(a));uint32_t expected[16][10],n=dispatch_count;memcpy(expected,dispatch_trace,sizeof expected);dispatch_count=0;memset(dispatch_trace,0,sizeof dispatch_trace);ecd_dispatch_draft(b,e);
  if(a->stopped||b->stopped||a->pc!=RETURN_PC||a->r[29]!=b->r[29]){fprintf(stderr,"case %u reason=%s/%s pc=%x/%x sp=%x/%x\n",k,a->reason,b->reason,a->pc,b->pc,a->r[29],b->r[29]);abort();}
  if(memcmp(a->ram,b->ram,sizeof a->ram)){for(unsigned i=0;i<RAM_SIZE;i++)if(a->ram[i]!=b->ram[i]){fprintf(stderr,"case %u RAM %x original=%02x draft=%02x\n",k,i,a->ram[i],b->ram[i]);break;}abort();}
  if(n!=dispatch_count||memcmp(expected,dispatch_trace,sizeof expected)){fprintf(stderr,"case %u count %u/%u\n",k,n,dispatch_count);for(unsigned i=0;i<16;i++)for(unsigned j=0;j<10;j++)if(expected[i][j]!=dispatch_trace[i][j])fprintf(stderr,"trace %u field %u: %x/%x\n",i,j,expected[i][j],dispatch_trace[i][j]);abort();}
  assert(!memcmp(a->scratchpad,b->scratchpad,sizeof a->scratchpad));assert(!memcmp(a->gte_data,b->gte_data,sizeof a->gte_data)&&!memcmp(a->gte_ctrl,b->gte_ctrl,sizeof a->gte_ctrl));assert(a->hi==b->hi&&a->lo==b->lo);for(unsigned i=16;i<=23;i++)assert(a->r[i]==b->r[i]);assert(a->r[30]==b->r[30]&&a->r[31]==b->r[31]);
  total+=n;converted+=(k&16)!=0;bytype[kind]++;
 }
 for(unsigned i=0;i<16;i++)assert(bytype[i]==64);printf("1024 ECD dispatch comparisons PASS: all 16 %s selector values, %u observed call boundaries, %u temporary entity conversions\n",argc==3?"JP retail":"synthetic",total,converted);free(a);free(b);return 0;}

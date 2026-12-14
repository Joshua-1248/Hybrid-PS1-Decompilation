#include "runtime.h"
#include <stdlib.h>
#include <string.h>
#include "retained_oracle.h"
#include "retail_table.h"
uint32_t model_renderer_draft(H*);uint32_t model_renderer_entry_draft(H*);uint32_t room_renderer_entry_draft(H*);
static uint32_t seed=0x101a304;static uint32_t rng(void){seed=1664525u*seed+1013904223u;return seed;}
static void w(H*h,uint32_t a,uint32_t v,unsigned n){writemem(h,a,v,n);}
static void mat(H*h,uint32_t p,int z){for(unsigned i=0;i<8;i++)w(h,p+i*4,0,4);w(h,p,4096,4);w(h,p+8,4096,4);w(h,p+16,4096,4);w(h,p+24,z,4);}
static void cmp(H*a,H*b,unsigned k,unsigned full){
 if(a->stopped||b->stopped||a->pc!=b->pc){fprintf(stderr,"case %u PC %x %x stop %d %d reasons %s %s\n",k,a->pc,b->pc,a->stopped,b->stopped,a->reason,b->reason);abort();}if(memcmp(a->ram,b->ram,RAM_SIZE)){for(unsigned i=0;i<RAM_SIZE;i++)if(a->ram[i]!=b->ram[i]){fprintf(stderr,"case %u RAM %x %x %x\n",k,i,a->ram[i],b->ram[i]);break;}abort();}
 assert(!memcmp(a->scratchpad,b->scratchpad,sizeof a->scratchpad));assert(!memcmp(a->gte_data,b->gte_data,sizeof a->gte_data));assert(!memcmp(a->gte_ctrl,b->gte_ctrl,sizeof a->gte_ctrl));assert(a->gte_cmds==b->gte_cmds&&a->hi==b->hi&&a->lo==b->lo);assert(!memcmp(a->pc_sxy,b->pc_sxy,sizeof a->pc_sxy));assert(!memcmp(a->pc_vertex_tags,b->pc_vertex_tags,sizeof a->pc_vertex_tags));
 for(unsigned i=1;i<32;i++){if(full&&i!=2&&!(i>=16&&i<=23)&&i<28)continue;if(a->r[i]!=b->r[i]){fprintf(stderr,"case %u pc %x reg %u %x %x\n",k,a->pc,i,a->r[i],b->r[i]);abort();}}
}
int main(int argc,char**argv){assert(argc==2);oracle_open(argv[1]);H*a=calloc(1,sizeof*a),*b=malloc(sizeof*b);assert(a&&b);
 for(unsigned mode=0;mode<3;mode++){
 unsigned ends[4]={0},packets[8]={0},empty=0,multi=0,cap=0;
 for(unsigned k=0;k<512;k++){
 memset(a,0,sizeof*a);pc_options=0;for(unsigned i=1;i<32;i++)a->r[i]=rng();a->r[29]=0x801ff000;a->r[28]=0x8009d054;a->r[31]=RETURN_PC;a->limit=1000000;
 mat(a,0x801014c8,500);gte_write(a,24,1,160u<<16);gte_write(a,25,1,120u<<16);gte_write(a,26,1,256);
 if(mode!=1){uint32_t model=0x80160000,m=0x80161000,vec=0x80162000,table=0x80163000,v=0x80164000;unsigned n=(k>>3)%64;
 a->r[4]=(k&127)|((k&1)?128:0);a->r[5]=0;a->r[6]=k%4;a->r[7]=(uint16_t)((int)(k%16)*512-512);if(mode==2)a->r[7]=(k%7==0?8192:0);
 w(a,a->r[29]+16,0x10000+(k%13)*4096,4);w(a,a->r[29]+20,vec,4);w(a,a->r[29]+24,m,4);
 for(unsigned i=0;i<3;i++)w(a,vec+4*i,rng(),4);mat(a,m,(k&2)?1000:-1000);
 w(a,0x801018d8+(k&127)*4,k%8?model:0,4);w(a,model+1,n,1);w(a,model+4,k,2);w(a,model+6,k*2,2);w(a,model+8,k*9,4);w(a,model+12,table,4);w(a,table,v,4);
 uint32_t primtab=0x80165000,prims=0x80166000,lists=0x80168000,list=0x80169000;w(a,model+16,primtab,4);w(a,model+20,lists,4);w(a,primtab,prims,4);
 for(unsigned j=0;j<8;j++)w(a,lists+4*j,list,4);w(a,list,k%11?0:255,1);w(a,list+1,255,1);w(a,primtab+255*4,prims,4);w(a,prims+23,(k%5)*50,1);w(a,prims+27,k&4?255:0,1);w(a,prims+19,k%8,1);
 for(unsigned j=0;j<4;j++)w(a,prims+j,n?j%n:0,1);
 if(mode==2){for(unsigned j=0;j<8;j++){uint32_t q=prims+28*j;w(a,primtab+4*j,q,4);for(unsigned t=0;t<7;t++)w(a,q+4*t,rng(),4);for(unsigned t=0;t<4;t++)w(a,q+t,n?t%n:0,1);w(a,q+19,j,1);w(a,q+23,k%5?255:0,1);w(a,q+27,k&4?255:0,1);w(a,list+j,j,1);}w(a,list+8,255,1);if(k%11==0)w(a,list,255,1);}
 w(a,0x8009e78c,0x80172000,4);w(a,0x80172080,0x12ffffff,4);
 w(a,0x8009e888,0x80170000,4);w(a,0x8009e860,k%7?0x80171000:0x80170000,4);
 for(unsigned j=0;j<8;j++)w(a,0x80011ca0+4*j,model_table[j],4);
 for(unsigned i=0;i<n;i++){w(a,v+12*i,rng(),4);w(a,v+12*i+4,rng(),4);w(a,v+12*i+8,rng(),4);}
 a->pc=0x8002a304;
 }else{w(a,0x80156d9c,k&1,4);w(a,0x80156da4,k%2?481:480,4);w(a,0x8009e980,k&16,4);unsigned idx=k%64;w(a,0x801010c8,k%8?idx:0xffff,2);w(a,0x8009e888,0x80160000,4);w(a,0x8009e860,k%7?0x80170000:0x80160000,4);uint32_t room=0x801575a0+104*idx;w(a,room+70,k&2?0x1000|(k%7):0,2);w(a,room+56,k%256,1);uint32_t saved_seed=seed;w(a,0x80151348,k%5==0,1);unsigned count=k%19;if(k%31==0)count=130;w(a,room+100,count?0x80180000:0,4);w(a,0x8009e8c4,k*17,2);w(a,0x8009e8ca,k*29,2);for(unsigned j=0;j<count;j++){uint32_t e=0x80180000+j*32;w(a,e,j+1<count?e+32:0,4);w(a,e+20,rng(),2);w(a,e+22,rng(),2);}seed=saved_seed;w(a,room+46,(k*3)%256,1);w(a,room+47,k%5?((k%3)+1):0,1);for(unsigned j=0;j<3;j++){w(a,room+60+j,rng()%256,1);w(a,0x8009d0dc+j,rng()%256,1);}for(unsigned j=0;j<7;j++)w(a,0x80101000+j,128+j,1);a->pc=0x80030224;}
 memcpy(b,a,sizeof*b);if(mode==1)room_renderer_entry_draft(b);else if(mode==2)model_renderer_draft(b);else model_renderer_entry_draft(b);for(unsigned j=0;j<100000&&a->pc!=b->pc;j++)assert(aot_dispatch(a));cmp(a,b,k,mode==2);if(mode==1&&a->pc==0x8002f748&&a->r[5]==128)cap++;if(mode==2){uint32_t end=readmem(a,0x8009e888,4);unsigned count=0;for(uint32_t p=0x80170000;p<end;){unsigned cmd=readmem(a,p+7,1),len=readmem(a,p+3,1);static const unsigned cmds[8]={0x20,0x28,0x30,0x38,0x24,0x2c,0x36,0x3e};unsigned i=0;while(i<8&&cmds[i]!=cmd)i++;assert(i<8);packets[i]++;count++;p+=4*(len+1);}empty+=!count;multi+=count>1;}
 ends[a->pc==0x8002b2fc?0:a->pc==0x8002b2e8?1:a->pc==0x80032018?0:a->pc==0x8002f748?2:3]++;
 }
 printf("%s entry: 512 boundary comparisons passed; exits %u/%u/%u/%u\n",mode==1?"room":mode==2?"full model":"model",ends[0],ends[1],ends[2],ends[3]);
 if(mode==1){printf("room entity enumeration capped fixtures: %u\n",cap);assert(cap);}
 if(mode==2){printf("full model packets by retail selector:");for(unsigned i=0;i<8;i++){printf(" %u",packets[i]);assert(packets[i]);}printf("; empty=%u multi=%u\n",empty,multi);assert(empty&&multi);}
 }free(a);free(b);return 0;}

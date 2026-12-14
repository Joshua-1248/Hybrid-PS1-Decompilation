#include "r178_entity.h"
#include "pc_options.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define SP 0x801ff000u
#define GP 0x80100000u
#define LIST 0x801d0000u
#define E 0x801e0000u
#define TARGET 0x801e0100u
static uint32_t random_state=0x178cafe;
static uint32_t rng(void){random_state^=random_state<<13;random_state^=random_state>>17;random_state^=random_state<<5;return random_state;}
static void fail(const char*s,unsigned f,unsigned n){fprintf(stderr,"%s fn=%u case=%u\n",s,f,n);exit(1);}
typedef struct{uint32_t pc,a,b; uint8_t state[124];} Call;
typedef struct{Call log[1024];unsigned len;uint32_t seed;unsigned seen[9];} Trace;
static unsigned nargs(uint32_t pc){return pc==0x80064090u||pc==0x800445e8u||pc==0x800350a8u||pc==0x800330c4u||pc==0x800331e4u?2:1;}
static uint32_t stub(H*h,void*ctx,uint32_t pc,uint32_t a,uint32_t b){
 Trace*t=ctx;if(t->len>=1024)abort();if(nargs(pc)==1)b=0;Call *entry=&t->log[t->len++];memset(entry,0,sizeof *entry);entry->pc=pc;entry->a=a;entry->b=b;
 unsigned bytes=pc==0x800211ccu||pc==0x8002104cu||pc==0x800330c4u?124:pc==0x800350a8u?104:pc==0x800331e4u?36:0;
 for(unsigned i=0;i<bytes;i++)entry->state[i]=R8(a+i);
 switch(pc){
 case 0x80064090u:t->seen[0]++;return ((a^b^t->seed)&7u)==0?0xffffffffu:((a^b^t->seed)&1023u);
 case 0x8002104cu:t->seen[1]++;W32(a+8,R32(a+8)^0x9e3779b9u);return 0;
 case 0x80033b90u:t->seen[2]++;return 0; /* no real free in boundary test */
 case 0x8006595cu:t->seen[3]++;return LIST;
 case 0x800350a8u:t->seen[4]++;W32(a+64,R32(a+64)|0x400000u);return 0;
 case 0x800445e8u:t->seen[5]++;return (a*a+b*b)&0x7ffu;
 case 0x800211ccu:t->seen[6]++; /* imitate side effects specifically to test restoration */
  W16(a+18,777);W16(a+88,1234);W16(a+90,4321);W16(a+86,R16(a+86)+3);W32(a+64,R32(a+64)+0x10000u);
  W32(a+56,R32(a+56)+0x12345u);W32(a+60,R32(a+60)-0x9abcdu);return t->seed;
 case 0x800330c4u:t->seen[7]++;return (R16(b)+1u)&31u;
 case 0x800331e4u:t->seen[8]++;return R16(b);
 default:abort();}
}
static int is_stub(uint32_t pc){return pc==0x80064090u||pc==0x8002104cu||pc==0x80033b90u||pc==0x8006595cu||pc==0x800350a8u||pc==0x800445e8u||pc==0x800211ccu||pc==0x800330c4u||pc==0x800331e4u;}
static void fixture(H*h,unsigned f,unsigned n){
 if(f==0){
  for(unsigned i=0;i<ECD_COUNT;i++){uint32_t e=ecd(i);for(unsigned j=0;j<ECD_STRIDE;j+=4)W32(e+j,rng());W32(e+4,(rng()%5)?0:rng()|1);W16(e+26,(i%7==0)?255:rng()&63u);}
  W32(ECD_BASE+4,1);W16(ECD_BASE+20,n&1);W16(ECD_BASE+22,0);
  for(unsigned i=0;i<ROOM_COUNT;i++){W32(room(i)+96,rng());W32(room(i)+100,rng());}
  W32(GP+0x1574,rng());
 }else if(f==1){
  W32(0x8009e980u,n%2?0:17);
  for(unsigned i=0;i<ECD_COUNT;i++){uint32_t e=ecd(i);W32(e+4,rng());W16(e+26,i%7);W32(e+32,0);}
  W16(ECD_BASE+18,rng()&1023u);
  for(unsigned i=0;i<ROOM_COUNT;i++){uint32_t r=room(i);W32(r+64,(rng()&~0x400000u)|((i<16&&i%2==0)?0x400000u:0));W16(r+78,0xffffu);W32(r+96,0);}
  for(unsigned i=0;i<16;i++){
   uint32_t r=room(i),e=ecd(i*3+1);W32(r+96,e);W32(e+32,e+ECD_STRIDE);W32(e+ECD_STRIDE+32,e+2*ECD_STRIDE);
   W16(r+78,(i%4==0)?0xffffu:i*2);
   uint32_t rec=0x800a0b94u+24*i;writemem(h,rec,(i%3==0)?R16(e+ECD_STRIDE+26):127,1);W16(rec+8,(i%3==0)?0x200:0x600);W16(rec+10,i*2+1);
   writemem(h,rec+12,R16(e+26),1);W16(rec+20,0x200);W16(rec+22,0xffffu);
   W16(LIST+i*2,i);writemem(h,0x80151348u+i,(i%3==0)?1:0,1);
  }
  W16(LIST+32,0xffffu);if(n%8==0)W16(LIST,0xffffu);
 }else if(f==2){
  for(unsigned j=0;j<124;j+=4)W32(E+j,rng());
  W16(E+82,rng()&4095u);W32(E+100,TARGET);W32(TARGET+52,rng());W16(TARGET+20,rng());W16(TARGET+22,rng());
  W32(0x8008fc3cu,rng());W16(E+86,rng());W16(E+88,rng());W16(E+90,rng());
  h->r[4]=E;h->r[5]=n%3;
 }else{
  W16(GP+0x1768,rng()&1023u);W32(0x8009e774u,n&1);
  for(unsigned i=0;i<ECD_COUNT;i++){uint32_t e=ecd(i);W32(e,rng());W32(e+4,rng());W32(e+32,0);W16(e+18,i/3);}
  for(unsigned i=0;i<32;i++){uint32_t r=room(i);W32(r+96,0);W32(r+100,0);W16(r+68,0);}
  unsigned nr=n%8==0?0:24;
  for(unsigned i=0;i<nr;i++){uint32_t e=ecd(i*3),r=room(i);W32(r+96,e);W32(e+32,e+124);W32(e+124+32,e+248);W16(LIST+2*i,i);}
  W16(LIST+2*nr,65535u);
  for(unsigned i=0;i<140;i++){uint32_t e=0x800ebd20u+36*i;W32(e,rng());writemem(h,e+4,rng()%2,1);W16(e+6,rng()%2);W16(e+18,rng()%24);}
  h->r[4]=LIST;
 }
}
static void normalize_spills(H*a,H*b,unsigned f,unsigned n){
 unsigned start=f==0?16:f==1?32:f==2?24:48,count=f==0?2:f==2?8:6,frame=f==0?32:f==3?80:64;
 for(unsigned i=0;i<count;i++){
  uint32_t addr=SP-frame+start+4*i;
  if(readmem(a,addr,4)!=b->r[16+i])fail("stack spill",f,n);
  writemem(b,addr,b->r[16+i],4);
 }
 uint32_t addr=SP-frame+(f==0?24:f==3?72:56);
 if(readmem(a,addr,4)!=RETURN_PC)fail("ra spill",f,n);writemem(b,addr,RETURN_PC,4);
}
int main(int argc,char**argv){
 if(argc!=2)return 2;H*base=calloc(1,sizeof*base),*a=malloc(sizeof*a),*b=malloc(sizeof*b);
 if(!base||!a||!b||!load_exe(base,argv[1]))return 2;pc_options=0;
 for(unsigned f=0;f<4;f++){
  unsigned totals[9]={0},yes=0,no=0,negative_first=0,full_cap=0,empty_list=0;
  for(unsigned n=0;n<512;n++){
   memcpy(a,base,sizeof*a);a->r[28]=GP;a->r[29]=SP;a->r[31]=RETURN_PC;a->limit=150000;
   for(unsigned j=16;j<=23;j++)a->r[j]=rng();fixture(a,f,n);a->pc=f==0?0x80033dd0u:f==1?0x800354c0u:f==2?0x80023818u:0x8003372cu;
   memcpy(b,a,sizeof*b);uint32_t seed=f==2?(n%4==0?0:n%4==1?0x10000u:rng()|1):rng();Trace ta={.seed=seed},tb={.seed=seed};
   for(unsigned k=0;k<25000&&a->pc!=RETURN_PC&&!a->stopped;k++){
    if(is_stub(a->pc)){if(a->ldreg)fail("pending load at call",f,n);a->r[2]=stub(a,&ta,a->pc,a->r[4],a->r[5]);a->pc=a->r[31];}
    else if(!aot_dispatch(a))fail("missing AOT",f,n);
   }
   if(a->stopped||a->pc!=RETURN_PC||a->r[29]!=SP||a->r[28]!=GP||a->ldreg){fprintf(stderr,"pc=%08x steps=%llu stopped=%d reason=%s\n",a->pc,(unsigned long long)a->steps,a->stopped,a->reason);fail("retail return",f,n);}
   for(unsigned j=16;j<=23;j++)if(a->r[j]!=b->r[j])fail("callee-saved",f,n);
   uint32_t ret=0;if(f==0)r178_rebuild_rooms(b,GP,stub,&tb);else if(f==1)r178_update_room_flags(b,stub,&tb);else if(f==2)ret=r178_test_movement(b,E,n%3,stub,&tb);else r178_build_draw_chains(b,LIST,GP,stub,&tb);
   if(f==2){if(a->r[2]!=ret)fail("return value",f,n);if(ret)yes++;else no++;}
   if(ta.len!=tb.len||memcmp(ta.log,tb.log,ta.len*sizeof(Call))){for(unsigned j=0;j<ta.len&&j<tb.len;j++)if(memcmp(&ta.log[j],&tb.log[j],sizeof(Call))){fprintf(stderr,"call %u retail %x %x %x C %x %x %x\n",j,ta.log[j].pc,ta.log[j].a,ta.log[j].b,tb.log[j].pc,tb.log[j].a,tb.log[j].b);break;}fail("call trace",f,n);}
   if(f==0&&readmem(a,ECD_BASE+18,2)==65535u)negative_first++;
   if(f==3){
    if(n%8==0)empty_list++;
    if((n&1)&&n%8){unsigned marked=0;for(unsigned i=0;i<ECD_COUNT;i++)if(readmem(a,ecd(i)+4,4)&0x1000u)marked++;if(marked!=40)fail("40 entity flag cap",f,n);full_cap++;}
   }
   normalize_spills(a,b,f,n);
   if(memcmp(a->ram,b->ram,sizeof a->ram)){for(unsigned j=0;j<RAM_SIZE;j++)if(a->ram[j]!=b->ram[j]){fprintf(stderr,"RAM %08x original %02x draft %02x\n",j+0x80000000u,a->ram[j],b->ram[j]);break;}fail("RAM",f,n);}
   if(memcmp(a->gte_data,b->gte_data,sizeof a->gte_data)||memcmp(a->gte_ctrl,b->gte_ctrl,sizeof a->gte_ctrl)||memcmp(a->vram,b->vram,sizeof a->vram))fail("GTE/VRAM",f,n);
   for(unsigned j=0;j<9;j++)totals[j]+=ta.seen[j];
  }
  printf("function %u: 512 differential boundary cases PASS; calls",f);for(unsigned j=0;j<9;j++)printf(" %u",totals[j]);printf(" result true=%u false=%u negative_first=%u cap40=%u empty_list=%u\n",yes,no,negative_first,full_cap,empty_list);
  if(f==0&&!negative_first)fail("no negative first room coverage",f,512);
  if(f==3&&(!full_cap||!empty_list))fail("no draw cap/empty coverage",f,512);
 }
 free(a);free(b);free(base);return 0;
}

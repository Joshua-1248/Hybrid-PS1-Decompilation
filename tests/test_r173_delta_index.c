#define _POSIX_C_SOURCE 200809L
#define RG_UNIFORM_TEST 1
#include <assert.h>
#include <inttypes.h>
#include "../new/gl_primitives.c"
static unsigned calls;
static int fake(unsigned p,const char*n){int first;assert(sscanf(n,"p[%d]",&first)==1);calls++;return first%11==0?-1:(int)(p*4096+first*3);}
static struct {unsigned p;int base,first,loc;} oracle[64];
static unsigned count,next,expected_calls;
static int expected(unsigned p,int base,int first){
 if(!first)return base;
 for(unsigned i=0;i<count;i++)if(oracle[i].p==p&&oracle[i].base==base&&oracle[i].first==first)return oracle[i].loc;
 int loc=first%11==0?-1:(int)(p*4096+first*3);expected_calls++;oracle[next].p=p;oracle[next].base=base;oracle[next].first=first;oracle[next].loc=loc;next=(next+1)&63;if(count<64)count++;return loc;
}
static void check(unsigned p,int b,int f){assert(rg_delta_location(p,"p[0]",b,f)==expected(p,b,f));assert(calls==expected_calls);assert(rg_delta_count==count&&rg_delta_next==next);}
static void reset(int linear){glr_discard();glGetUniformLocation=fake;rg_delta_linear=linear;count=next=calls=expected_calls=0;rg_delta_probes=0;}
int main(void){uint64_t baseline=0;unsigned miss=0;
 for(int linear=1;linear>=0;linear--){reset(linear);for(unsigned i=0;i<64;i++)check(1+i/16,9,i%16+1);
 rg_delta_probes=0;for(unsigned r=0;r<64;r++)for(unsigned j=0;j<64;j++){unsigned i=(j*29+r)&63;check(1+i/16,9,i%16+1);}assert(calls==64);
 printf("linear=%d warm=4096 probes=%"PRIu64" driver_calls=%u\n",linear,rg_delta_probes,calls);if(linear)baseline=rg_delta_probes;else assert(rg_delta_probes<baseline/4);
 /* Random churn and deliberate collisions, including wraparound probe chains. */
 uint32_t x=137;for(unsigned i=0;i<30000;i++){x=x*1664525u+1013904223u;check(1+(x>>24)%5,(x>>16)%3,(x>>8)%97);}
 for(unsigned f=1,n=0;n<400;f++)if(rg_delta_hash(7,13,f)==127){check(7,13,f);n++;if(n%3==0)check(7,13,f);}
 if(linear)miss=calls;else assert(calls==miss);printf("linear=%d FIFO churn driver_calls=%u PASS\n",linear,calls);
 }
 reset(0);for(unsigned i=0;i<128;i++)assert(!rg_delta_index[i]);check(2,7,11);check(2,7,11);assert(calls==1);check(2,7,0);assert(calls==1);puts("R173 FIFO, collisions, missing locations, base bypass and reset PASS");}

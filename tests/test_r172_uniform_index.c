#define _POSIX_C_SOURCE 200809L
/* R172: exercise actual production lookup at capacity and after reset. */
#define RG_UNIFORM_TEST 1
#include <assert.h>
#include <inttypes.h>
#include "../new/gl_primitives.c"
static unsigned driver_calls;
static int fake_location(unsigned p,const char *n){
 driver_calls++;for(int k=0;k<RGU_COUNT;k++)if(!strcmp(n,rg_uniform_names[k]))return k==RGU_TILE_ROWS?-1:(int)(p*32u+k);assert(0);return -1;
}
int main(void){
 glGetUniformLocation=fake_location;
 for(unsigned i=0;i<256;i++){unsigned p=1+i/RGU_COUNT;RGUniformKey k=i%RGU_COUNT;int loc;assert(rg_uniform_lookup(p,k,&loc)==i);assert(loc==(k==RGU_TILE_ROWS?-1:(int)(p*32u+k)));rg_uniforms[i].count=1;rg_uniforms[i].data[0]=i+17;}
 assert(driver_calls==256&&rg_uniform_count==256);uint64_t baseline=0;
 for(int linear=1;linear>=0;linear--){rg_uniform_linear=linear;rg_uniform_probes=0;
  for(unsigned r=0;r<16;r++)for(unsigned j=0;j<256;j++){unsigned i=(j*73u+r)&255u;unsigned p=1+i/RGU_COUNT;RGUniformKey k=i%RGU_COUNT;int loc;assert(rg_uniform_lookup(p,k,&loc)==i);assert(loc==(k==RGU_TILE_ROWS?-1:(int)(p*32u+k)));assert(rg_uniforms[i].count==1&&rg_uniforms[i].data[0]==(int)i+17);}
  assert(driver_calls==256);if(linear)baseline=rg_uniform_probes;else assert(rg_uniform_probes<baseline/8);
  printf("linear=%d lookups=4096 probes=%"PRIu64" driver_calls=%u\n",linear,rg_uniform_probes,driver_calls);
 }
 int loc;for(int i=0;i<2;i++){assert(rg_uniform_lookup(100,RGU_P,&loc)==256&&loc==3210);}assert(driver_calls==258);assert(rg_uniform_count==256);
 glr_discard();assert(!rg_uniform_count);for(unsigned i=0;i<512;i++)assert(!rg_uniform_index[i]);assert(rg_uniform_lookup(1,RGU_P,&loc)==0&&loc==42&&rg_uniforms[0].count==0&&driver_calls==259);
 puts("R172 uniform key separation, missing locations, full capacity fallback, cached values and lifecycle reset PASS");return 0;
}

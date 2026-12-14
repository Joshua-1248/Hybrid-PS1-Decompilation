#define _POSIX_C_SOURCE 200809L
#include <assert.h>
#include <stdio.h>
#include "gl_high_policy.h"
int main(void){
 const char *env[]={"HYBRID_GL_HIGH_QUAD","HYBRID_GL_HIGH_SCHEDULE","HYBRID_GL_HIGH_DMA_PAIR","HYBRID_GL_HIGH_WARP","HYBRID_GL_HIGH_REPLAY"};
 const char *values[]={NULL,"0","1","","invalid"};
 unsigned count=0;
 for(unsigned k=0;k<3125;k++){
  unsigned j=k,expected=0;
  for(unsigned i=0;i<5;i++){
   unsigned v=j%5;j/=5;
   if(values[v])assert(!setenv(env[i],values[v],1));else assert(!unsetenv(env[i]));
   if(v==2||(v!=1&&i!=4))expected|=1u<<i;
  }
  assert(glh_policy_load()==expected);count++;
 }
 for(unsigned i=0;i<5;i++)assert(!unsetenv(env[i]));
 assert(glh_policy_load()==GLH_POLICY_DEFAULT);
 printf("%u policy combinations, all defaults and overrides PASS\n",count);
}

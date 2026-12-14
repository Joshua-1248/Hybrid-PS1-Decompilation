/* Exact prefix-shadow semantics across shorter and longer array writes. */
#include "gl_uniform_delta.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
static uint32_t rng=157;static unsigned rnd(unsigned n){rng=rng*1664525u+1013904223u;return (rng>>8)%n;}
int main(void){int cache[768]={0},gpu[768]={0},ref[768]={0},want[768]={0},valid=0;uint64_t whole=0,delta=0;
 for(int i=0;i<200000;i++){
  if(i%1999==0){valid=0;memset(gpu,0,sizeof gpu);memset(ref,0,sizeof ref);}
  int n=1+rnd(768);for(int j=0;j<n;j++)want[j]=ref[j];int first=rnd(n),width=1+rnd(n-first);if(i%4==0)width=1;
  for(int j=first;j<first+width;j++)want[j]=(int)rnd(100000);
  GLUniformDelta d=gl_uniform_delta(cache,valid,want,n);assert(d.first>=0&&d.count>=0&&d.first+d.count<=n);
  memcpy(gpu+d.first,want+d.first,d.count*sizeof(int));memcpy(ref,want,n*sizeof(int));memcpy(cache,want,n*sizeof(int));if(n>valid)valid=n;
  assert(!memcmp(gpu,ref,sizeof gpu));whole+=n;delta+=d.count;
 }
 printf("PASS 200000 uniform shadow transitions: whole=%llu delta=%llu words\n",(unsigned long long)whole,(unsigned long long)delta);return 0;}

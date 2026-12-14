#include "gl_high_upload.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
static uint32_t rnd=0x12345678;
static uint32_t next(void){rnd^=rnd<<13;rnd^=rnd>>17;rnd^=rnd<<5;return rnd;}
int main(void){
 unsigned char old[8192]={0},now[8192]={0},gpu[8192]={0};size_t valid=0;unsigned hits=0,partial=0;
 for(unsigned t=0;t<20000;t++){
  size_t n=next()%sizeof now+1;memcpy(now,old,sizeof now);
  if(t%7==0)valid=0;
  unsigned changes=t%4==0?0:next()%10;
  for(unsigned i=0;i<changes;i++)now[next()%n]^=(unsigned char)(next()|1u);
  GLHUploadRange r=glh_upload_range(old,now,valid,n);
  assert(r.first<=n&&r.count<=n-r.first);
  if(!r.count)hits++;else if(r.count<n)partial++;
  memcpy(gpu+r.first,now+r.first,r.count);memcpy(old+r.first,now+r.first,r.count);
  if(n>valid)valid=n;
  assert(!memcmp(gpu,now,n));assert(!memcmp(old,gpu,valid));
 }
 assert(hits&&partial);printf("20000 exact upload planner sequences PASS (hits=%u partial=%u)\n",hits,partial);
}

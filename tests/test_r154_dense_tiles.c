/* R154: verify dense GPU row decoding against the prior sparse coverage list. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "gl_tile_plan.h"
static uint32_t rng=0x154998u;
static unsigned rnd(unsigned n){rng=rng*1664525u+1013904223u;return (rng>>8)%n;}
static uint64_t checks;
static void decode(const int32_t *table,int first,int count,unsigned k,int *x,int *y){
 int lo=first,hi=first+count;while(lo<hi){int m=(lo+hi)/2;if(k>=((uint32_t)table[m]&GL_TILE_ENDPOINT_MASK))lo=m+1;else hi=m;}
 assert(lo<first+count);unsigned prev=lo==first?0:(uint32_t)table[lo-1]&GL_TILE_ENDPOINT_MASK;
 *x=(int)(k-prev+((uint32_t)table[lo]>>20));*y=lo-first;
}
static int check(const int32_t *s,int n,int32_t *d,int first){
 int count=gl_tile_dense_pack(s,n,d+first);unsigned prev=0;
 for(int i=0;i<n;i++){
  unsigned end=s[3*i];assert(end>prev);
  unsigned sample[]={prev,end-1,prev+(end-prev)/2};
  for(int j=0;j<3;j++){int x,y;decode(d,first,count,sample[j],&x,&y);assert(x==s[3*i+1]+(int)(sample[j]-prev)&&y==s[3*i+2]);checks++;}
  prev=end;
 }
 return count;
}
int main(void){int32_t s[GL_TILE_SURFACE_ROWS*3],d[GL_TILE_DENSE_ROWS],p[50]={0};unsigned groups;uint64_t old_words=0,new_words=0;
 for(int i=0;i<100000;i++){
  int64_t bias[3];memset(p,0,sizeof p);p[0]=rnd(200);p[1]=rnd(100);p[2]=1+rnd(8192);p[3]=1+rnd(4096);p[49]=(int[]){0,2,4,16,64,256}[rnd(6)];int g=p[49]?p[49]:1;
  for(int j=0;j<3;j++){p[4+j*2]=(p[0]+(int)rnd(p[2]+200)-100)*g;p[5+j*2]=(p[1]+(int)rnd(p[3]+200)-100)*g;bias[j]=((int)rnd(21)-10)*(int64_t)g*g;}
  int n=gl_tile_plan(p,bias,i&1,(i>>1)&1,s,GL_TILE_SURFACE_ROWS,&groups);if(n<0){i--;continue;}int z=check(s,n,d,64);assert(z<=512);old_words+=2*n;new_words+=z;
 }
 /* Maximum rectangle encoding, and leading/internal empty rows with paired offsets. */
 for(int y=0;y<512;y++){s[y*3]=(y+1)*1024;s[y*3+1]=0;s[y*3+2]=y;}
 assert(check(s,512,d,64)==512);assert(((uint32_t)d[575]&GL_TILE_ENDPOINT_MASK)==524288);
 int32_t gaps[]={1,1023,4,5,7,20,8,99,511};assert(check(gaps,3,d,64)==512);assert(check(gaps,0,d,0)==0);
 memset(p,0,sizeof p);p[2]=960;p[3]=3200;p[6]=960;p[9]=3200;assert(gl_tile_plan(p,0,0,0,s,384,&groups)<0);
 int n=gl_tile_plan(p,0,0,0,s,512,&groups);assert(n==400);assert(check(s,n,d,50)==400);
 printf("PASS 100000 plans; %llu decoded group samples; %llu sparse words vs %llu dense words; max endpoint and empty rows PASS; 400-row geometry accepted\n",(unsigned long long)checks,(unsigned long long)old_words,(unsigned long long)new_words);return 0;}

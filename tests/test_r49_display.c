#define _POSIX_C_SOURCE 200809L
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <time.h>
#include <string.h>
#include "visual_display.h"
#include "gl_high_color_pairs.h"
static uint32_t rng=0x1b0f1d;static uint32_t rnd(void){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng;}
static uint32_t ref(uint16_t p){unsigned r=p&31,g=(p>>5)&31,b=(p>>10)&31;return ((r*8+r/4)<<16)|((g*8+g/4)<<8)|(b*8+b/4);}
static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec*1e-9;}
static void old_commit(uint16_t*p,uint32_t*c,const uint32_t*o,size_t n){for(size_t x=0;x<n;x+=2,o+=3){if(!(o[1]&0x80000000u)){p[x]=(uint16_t)o[0];c[x]=o[1];}if(x+1<n&&!(o[2]&0x80000000u)){p[x+1]=(uint16_t)(o[0]>>16);c[x+1]=o[2];}}}
static void old_pack(uint32_t*o,const uint16_t*p,const uint32_t*c,size_t n){for(size_t x=0;x<n;x+=2,o+=3){uint32_t a=p[x],b=x+1<n?p[x+1]:0;o[0]=a|(b<<16);o[1]=c[x];o[2]=x+1<n?c[x+1]:0;}}
int main(int argc,char **argv){
 (void)argv;
 uint16_t *p=malloc(65536*2);uint32_t *o=malloc(65536*4);assert(p&&o);for(unsigned i=0;i<65536;i++)p[i]=i;visual_convert15(o,p,65536);for(unsigned i=0;i<65536;i++)assert(o[i]==ref(i));free(p);free(o);
 uint16_t src[1030],a[1030],b[1030];uint32_t rgb[1030],c[1030],d[1030],u[1550],v[1550];
 for(int t=0;t<20000;t++){
  size_t n=rnd()%1025,off=rnd()%4,start=rnd()%1024;
  for(size_t i=0;i<1030;i++){src[i]=rnd();rgb[i]=rnd()&0xffffffu;a[i]=b[i]=rnd();c[i]=d[i]=rnd();}
  visual_display_row(c+off,src,rgb,start,n,1024);for(size_t i=0;i<n;i++)d[off+i]=rgb[(start+i)%1024];assert(!memcmp(c,d,sizeof c));
  visual_display_row(c+off,src,NULL,start,n,1024);for(size_t i=0;i<n;i++)d[off+i]=ref(src[(start+i)%1024]);assert(!memcmp(c,d,sizeof c));
  memset(u,0x6d,sizeof u);memcpy(v,u,sizeof u);glh_pack_color(u+off,src+off,rgb+off,n);old_pack(v+off,src+off,rgb+off,n);assert(!memcmp(u,v,sizeof u));
  for(size_t i=0;i<(n+1)/2;i++){if(rnd()&1)u[off+i*3+1]|=0x80000000u;if(rnd()&1)u[off+i*3+2]|=0x80000000u;}
  glh_commit_color(a+off,c+off,u+off,n);old_commit(b+off,d+off,u+off,n);assert(!memcmp(a,b,sizeof a));assert(!memcmp(c,d,sizeof c));
 }
 puts("65536 RGB15 values + 20000 randomized wrapped display, packed color, sentinel, odd tail and guard comparisons PASS");
 if(argc>1)return 0;
 size_t n=1920u*1440;uint16_t *s=malloc(n*2);uint32_t *r=malloc(n*4),*out=malloc(n*4),*packed=malloc(n*6);assert(s&&r&&out&&packed);for(size_t i=0;i<n;i++){s[i]=rnd();r[i]=rnd()&0xffffffu;}
 volatile uint32_t sink=0;for(int rep=0;rep<5;rep++){
 double t=now();for(int i=0;i<30;i++){for(size_t k=0;k<n;k++)out[k]=ref(s[k]);sink^=out[i];}double a0=(now()-t)/30;
 t=now();for(int i=0;i<30;i++){visual_convert15(out,s,n);sink^=out[i];}double a1=(now()-t)/30;
 printf("display rep=%d old_ms=%.6f new_ms=%.6f\n",rep,a0*1000,a1*1000);
 t=now();for(int i=0;i<20;i++){old_pack(packed,s,r,n);sink^=packed[i];}double p0=(now()-t)/20;
 t=now();for(int i=0;i<20;i++){glh_pack_color(packed,s,r,n);sink^=packed[i];}double p1=(now()-t)/20;
 t=now();for(int i=0;i<20;i++){old_commit(s,out,packed,n);sink^=out[i];}double c0=(now()-t)/20;
 t=now();for(int i=0;i<20;i++){glh_commit_color(s,out,packed,n);sink^=out[i];}double c1=(now()-t)/20;
 printf("color rep=%d pack_old_ms=%.6f pack_new_ms=%.6f commit_old_ms=%.6f commit_new_ms=%.6f\n",rep,p0*1000,p1*1000,c0*1000,c1*1000);
 }printf("checksum=%u\n",sink);free(s);free(r);free(out);free(packed);return 0;
}

/* Isolated comparison with unchanged R44 scanline planner. Same source provenance. */
#define _POSIX_C_SOURCE 200809L
#include <assert.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <inttypes.h>
#include "gl_high_spans.h"
/* Baseline copied verbatim from R44 new/gl_high_spans.h, symbol renamed. */
static size_t r44_plan_spans(const int32_t *p,int group,int words,int32_t *rows,int *maxgroups){
 size_t total=0;*maxgroups=0;
 for(int y=0;y<p[3];y++){
  int64_t qx=2*(int64_t)p[0]+1,qy=2*((int64_t)p[1]+y)+1;
  int64_t lo=0,hi=p[2]-1;
  for(int k=0;k<3;k++){
   int j=(k+1)%3;
   int64_t ax=2*(int64_t)p[4+2*k],ay=2*(int64_t)p[5+2*k];
   int64_t dx=2*(int64_t)p[4+2*j]-ax,dy=2*(int64_t)p[5+2*j]-ay;
   int64_t e=dx*(qy-ay)-dy*(qx-ax)+(dy<0||(dy==0&&dx>0)?0:-1),step=-2*dy;
   if(step>0&&e<0){int64_t bound=(-e+step-1)/step;if(bound>lo)lo=bound;}
   else if(step<0){if(e<0){hi=-1;break;}int64_t bound=e/(-step);if(bound<hi)hi=bound;}
   else if(!step&&e<0){hi=-1;break;}
   if(lo>hi)break;
  }
  int count=lo<=hi?(int)(hi-lo+1):0;
  int groups=(count+group-1)/group;
  rows[3*y]=count?(int32_t)lo:0;rows[3*y+1]=count;rows[3*y+2]=(int32_t)total;
  total+=(size_t)groups*words;if(groups>*maxgroups)*maxgroups=groups;
 }
 return total;
}

static double now(void){struct timespec t;assert(!clock_gettime(CLOCK_MONOTONIC,&t));return t.tv_sec+t.tv_nsec*1e-9;}
static volatile uint64_t sink;
static int32_t inputs[256][10],rows[3*720],reference[3*720];
static void make_cases(void){for(int i=0;i<256;i++){
 int32_t*p=inputs[i];p[0]=5+i%9;p[1]=7+i%13;p[2]=500+i%200;p[3]=480+i%180;
 p[4]=-20+i%90;p[5]=-30+i%130;p[6]=600+i%120;p[7]=60+i%70;p[8]=110+i%220;p[9]=660-i%90;
 int a,b;size_t x=r44_plan_spans(p,2,3,reference,&a),y=glh_plan_spans(p,2,3,rows,&b);assert(x==y&&a==b&&!memcmp(rows,reference,(size_t)p[3]*3*sizeof(int32_t)));
 }}
static __attribute__((noinline)) double run(int newer){double start=now();uint64_t checksum=0;
 for(int n=0;n<50;n++)for(int i=0;i<256;i++){int max;int32_t*p=inputs[i];size_t q=newer?glh_plan_spans(p,2,3,rows,&max):r44_plan_spans(p,2,3,rows,&max);checksum+=q+(unsigned)max+(uint32_t)rows[(i%(unsigned)p[3])*3+1];}
 sink=checksum;return now()-start;
}
int main(void){make_cases();double t[2][5];uint64_t ref=0;for(int i=0;i<5;i++)for(int n=0;n<2;n++){int k=n^(i&1);t[k][i]=run(k);if(!i&&!n)ref=sink;else assert(sink==ref);}
 for(int k=0;k<2;k++)for(int i=0;i<5;i++)for(int j=i+1;j<5;j++)if(t[k][i]>t[k][j]){double q=t[k][i];t[k][i]=t[k][j];t[k][j]=q;}
 printf("R44 %.6f s R45 %.6f s, 12800 plans per run, median of five, checksum=%"PRIu64", speed ratio %.3f\n",t[0][2],t[1][2],ref,t[0][2]/t[1][2]);return 0;}

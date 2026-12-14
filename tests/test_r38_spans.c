#include <assert.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include "gl_high_spans.h"
static uint32_t state=0xb7e41c98;
static int rnd(int n){state=1664525u*state+1013904223u;return (int)((state>>8)%(unsigned)n);}
static int covered(const int32_t*p,int x,int y){
 for(int k=0;k<3;k++){
  int j=(k+1)%3;int64_t ax=2*(int64_t)p[4+2*k],ay=2*(int64_t)p[5+2*k],bx=2*(int64_t)p[4+2*j],by=2*(int64_t)p[5+2*j];
  int64_t dx=bx-ax,dy=by-ay,qx=2*((int64_t)p[0]+x)+1,qy=2*((int64_t)p[1]+y)+1;
  if(dx*(qy-ay)-dy*(qx-ax)+(dy<0||(dy==0&&dx>0)?0:-1)<0)return 0;
 }return 1;
}
int main(void){
 int32_t p[39]={0},rows[3*4096];unsigned tested=0;uint64_t pixels=0;
 for(int i=0;i<10000;i++){
  p[0]=rnd(100);p[1]=rnd(100);p[2]=1+rnd(96);p[3]=1+rnd(96);
  for(int j=4;j<10;j++)p[j]=rnd(320)-80;
  if(i%5==0){p[5]=p[7];}if(i%7==0){p[4]=p[6];}
  int64_t area=(int64_t)(p[6]-p[4])*(p[9]-p[5])-(int64_t)(p[7]-p[5])*(p[8]-p[4]);if(!area)continue;
  if(area<0){int t=p[6];p[6]=p[8];p[8]=t;t=p[7];p[7]=p[9];p[9]=t;}
  for(int color=0;color<2;color++){
   int group=color?2:3,words=color?3:2,max=0,expected_max=0;size_t actual=glh_plan_spans(p,group,words,rows,&max),offset=0;
   for(int y=0;y<p[3];y++){
    int count=rows[3*y+1],first=rows[3*y],g=(count+group-1)/group;assert(first>=0&&count>=0&&first+count<=p[2]);assert((size_t)rows[3*y+2]==offset);
    for(int x=0;x<p[2];x++){assert(covered(p,x,y)==(x>=first&&x<first+count));pixels++;}
    offset+=(size_t)g*words;if(g>expected_max)expected_max=g;
   }assert(actual==offset&&max==expected_max);tested++;
  }
 }
 printf("R38 compact span planner: %u layouts, %llu exact pixel coverage checks PASS\n",tested,(unsigned long long)pixels);
 return 0;
}

/* Independent exhaustive pixel scan: every covered sample must belong to
 * exactly one emitted workgroup, including repair margins and native grid. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "gl_tile_plan.h"
static uint32_t rng=0x15289bf1;
static unsigned rnd(unsigned n){rng=rng*1664525u+1013904223u;return (rng>>8)%n;}
static int covered(const int32_t*p,int x,int y,int native,int seam,const int64_t*b){
 int64_t scale=p[49]?p[49]:2,vs=p[49]?1:2,half=native?0:scale/2;
 int64_t qx=scale*(p[0]+x)+half,qy=scale*(p[1]+y)+half;
 for(int i=0;i<3;i++){int j=(i+1)%3;int64_t ax=vs*p[4+2*i],ay=vs*p[5+2*i],dx=vs*p[4+2*j]-ax,dy=vs*p[5+2*j]-ay;
 int64_t bias=seam?b[(i+2)%3]:(dy<0||(dy==0&&dx>0)?0:-1);if(dx*(qy-ay)-dy*(qx-ax)+bias<0)return 0;}
 return 1;
}
int main(void){uint64_t pixels=0,hits=0,old=0,now=0;unsigned cases=0;
 for(unsigned c=0;c<24000;c++){
 int native=c&1,seam=(c>>1)&1;int32_t p[50]={0},plan[GL_TILE_WORDS];unsigned groups;
 p[0]=rnd(31);p[1]=rnd(31);p[2]=1+rnd(65);p[3]=1+rnd(65);p[49]=native?256:(int[]){0,2,4,16,64,256}[rnd(6)];
 int grid=p[49]?p[49]:1;
 for(int i=0;i<3;i++){p[4+2*i]=(p[0]+(int)rnd(p[2]+64)-32)*grid+(int)rnd(grid);p[5+2*i]=(p[1]+(int)rnd(p[3]+64)-32)*grid+(int)rnd(grid);}
 int64_t area=(int64_t)(p[6]-p[4])*(p[9]-p[5])-(int64_t)(p[7]-p[5])*(p[8]-p[4]);if(area<0){int32_t t=p[6];p[6]=p[8];p[8]=t;t=p[7];p[7]=p[9];p[9]=t;}
 int64_t b[3];for(int i=0;i<3;i++)b[i]=((int)rnd(9)-4)*(int64_t)grid*grid;
 int n=gl_tile_plan(p,b,seam,native,plan,GL_TILE_ROWS,&groups);assert(n>=0);unsigned nx=(p[2]+7)/8,ny=(p[3]+7)/8,prev=0;unsigned char map[9][9]={{0}};
 for(int i=0;i<n;i++){unsigned end=plan[i*3],x=plan[i*3+1],y=plan[i*3+2];assert(end>prev&&end<=nx*ny&&y<ny&&x+end-prev<=nx);for(unsigned k=prev;k<end;k++)assert(!map[y][x+k-prev]++);prev=end;}assert(prev==groups);
 for(int y=0;y<p[3];y++)for(int x=0;x<p[2];x++){pixels++;if(covered(p,x,y,native,seam,b)){hits++;assert(map[y/8][x/8]==1);}}
 old+=nx*ny;now+=groups;cases++;
 }
 int32_t p[50]={0},plan[GL_TILE_WORDS];unsigned g;p[2]=8192;p[3]=4096;p[49]=256;assert(gl_tile_plan(p,0,0,0,plan,GL_TILE_ROWS,&g)==-1);
 printf("PASS %u tile plans; %llu samples, %llu covered; bounding groups %llu, compact %llu; capacity fallback PASS\n",cases,(unsigned long long)pixels,(unsigned long long)hits,(unsigned long long)old,(unsigned long long)now);return 0;
}

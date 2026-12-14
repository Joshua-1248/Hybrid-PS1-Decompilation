/* Exact R152 plan parity, packed encoding and increased paired capacity. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "gl_tile_plan.h"
#undef HYBRID_GL_TILE_PLAN_H
#undef GL_TILE_ROWS
#undef GL_TILE_WORDS
#define gl_tile_plan old_plan
#define gl_tile_floor old_floor
#define gl_tile_rect_groups old_rect_groups
#include "reference/gl_tile_plan_r152.h"
#undef GL_TILE_ROWS
#undef GL_TILE_WORDS
#undef gl_tile_plan
#undef gl_tile_floor
#undef gl_tile_rect_groups
#define GL_TILE_ROWS 384
#define GL_TILE_WORDS (GL_TILE_ROWS*3)
static uint32_t seed=0x153987;
static unsigned rnd(unsigned n){seed=seed*1664525u+1013904223u;return (seed>>8)%n;}
static void check(const int32_t *p,const int64_t*b,int seam,int native){
 int32_t a[GL_TILE_WORDS],z[GL_TILE_WORDS],packed[GL_TILE_PACK_WORDS];unsigned ga,gz;
 int na=gl_tile_plan(p,b,seam,native,a,GL_TILE_ROWS,&ga),nz=old_plan(p,b,seam,native,z,GL_TILE_ROWS,&gz);
 assert(na==nz&&ga==gz);if(na<0)return;
 assert(!memcmp(a,z,na*3*sizeof(int32_t)));gl_tile_pack(a,na,packed);
 for(int i=0;i<na;i++){assert(packed[i*2]==a[i*3]);assert((packed[i*2+1]&1023)==a[i*3+1]);assert((packed[i*2+1]>>10)==a[i*3+2]);}
}
int main(void){
 for(int t=0;t<100000;t++){
 int32_t p[50]={0};int64_t b[3];p[0]=rnd(200);p[1]=rnd(200);p[2]=1+rnd(3000);p[3]=1+rnd(3072);p[49]=(int[]){0,2,4,16,64,256}[rnd(6)];int g=p[49]?p[49]:1;
 for(int i=0;i<3;i++){p[4+i*2]=(p[0]+(int)rnd(p[2]+200)-100)*g;p[5+i*2]=(p[1]+(int)rnd(p[3]+200)-100)*g;b[i]=((int)rnd(21)-10)*(int64_t)g*g;}
 check(p,b,t&1,(t>>1)&1);
 }
 int32_t p[50]={0},n[50]={0},rows[GL_TILE_WORDS],pack[GL_TILE_PACK_WORDS];unsigned ng,eg;
 n[2]=320;n[3]=240;n[6]=320;n[9]=240;p[2]=960;p[3]=2160;p[6]=960;p[9]=2160;
 int a=gl_tile_plan(n,0,0,1,rows,GL_TILE_ROWS,&ng);assert(a==30);assert(old_plan(p,0,0,0,rows+a*3,256-a,&eg)<0);
 int b=gl_tile_plan(p,0,0,0,rows+a*3,GL_TILE_ROWS-a,&eg);assert(b>256-a&&a+b<=GL_TILE_ROWS);
 gl_tile_pack(rows,a+b,pack);for(int i=0;i<a+b;i++){assert(pack[i*2]==rows[i*3]);assert((pack[i*2+1]&1023)==rows[i*3+1]&&pack[i*2+1]>>10==rows[i*3+2]);}
 printf("PASS 100000 exact R152 plan comparisons; paired capacity: %d+%d rows, %u -> %u groups, %d -> %d uniform words for same plan\n",a,b,gl_tile_rect_groups(n)+gl_tile_rect_groups(p),ng+eg,(a+b)*3,(a+b)*2);
 return 0;
}

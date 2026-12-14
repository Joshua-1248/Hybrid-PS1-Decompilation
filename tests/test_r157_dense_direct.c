/* Compare R157 direct dense coverage vs R156 sparse plus pack. */
#define _POSIX_C_SOURCE 200809L
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "gl_tile_plan.h"
#undef HYBRID_GL_TILE_PLAN_H
#define gl_tile_plan r156_plan
#define gl_tile_floor r156_floor
#define gl_tile_pack r156_pack
#define gl_tile_dense_pack r156_dense_pack
#define gl_tile_rect_groups r156_rect_groups
#include "reference/gl_tile_plan_r156.h"
#undef gl_tile_plan
#undef gl_tile_floor
#undef gl_tile_pack
#undef gl_tile_dense_pack
#undef gl_tile_rect_groups
static uint32_t state=0x157341;
static unsigned rnd(unsigned n){state=state*1664525u+1013904223u;return (state>>8)%n;}
typedef struct {int32_t p[50];int64_t b[3];int seam,native,cap;} Case;
static uint64_t ns(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return (uint64_t)t.tv_sec*1000000000+t.tv_nsec;}
static uint64_t run(Case *a,int n,int old,uint64_t *sum){int32_t rows[1536];unsigned g;uint64_t start=ns(),s=0;for(int i=0;i<n;i++){Case *c=&a[i];int32_t dense[512];int r=old?r156_plan(c->p,c->b,c->seam,c->native,rows,c->cap,&g):gl_tile_plan_dense(c->p,c->b,c->seam,c->native,dense,c->cap,&g);if(old&&r>=0)r=r156_dense_pack(rows,r,dense);s+=g+(unsigned)(r+1);if(r>0)s+=(unsigned)dense[r-1];}*sum=s;return ns()-start;}
static uint64_t med(uint64_t *a){for(int i=0;i<5;i++)for(int j=i+1;j<5;j++)if(a[i]>a[j]){uint64_t t=a[i];a[i]=a[j];a[j]=t;}return a[2];}
int main(void){const int n=100000;Case *a=calloc(n,sizeof *a);assert(a);uint64_t rows=0,groups=0,accepted=0;for(int i=0;i<n;i++){Case *c=&a[i];int32_t *p=c->p;p[0]=rnd(8193);p[1]=rnd(4097);p[2]=1+rnd(8192);p[3]=1+rnd(4096);p[49]=(int[]){0,2,4,16,64,256}[rnd(6)];int scale=p[49]?p[49]:1;c->native=(i>>1)&1;c->seam=i&1;c->cap=(i%17)?512:384;
 for(int j=0;j<3;j++){p[4+2*j]=(p[0]+(int)rnd(p[2]+200)-100)*scale;p[5+2*j]=(p[1]+(int)rnd(p[3]+200)-100)*scale;c->b[j]=((int)rnd(21)-10)*(int64_t)scale*scale;if(i%13==0){p[4+2*j]=(int)rnd(4194305)-2097152;p[5+2*j]=(int)rnd(4194305)-2097152;c->b[j]=(j&1?1:-1)*((INT64_C(1)<<45)-rnd(1000));}}
 if(i%11==0){p[0]=p[1]=0;p[4]=p[5]=p[7]=p[8]=0;p[6]=p[2]*scale;p[9]=p[3]*scale;c->seam=0;}
 int32_t x[1536],y[1536];unsigned gx,gy;int nx=r156_plan(p,c->b,c->seam,c->native,x,c->cap,&gx),ny=gl_tile_plan_dense(p,c->b,c->seam,c->native,y,c->cap,&gy);int32_t dense[512];if(nx>=0)nx=r156_dense_pack(x,nx,dense);assert(nx==ny&&gx==gy);if(nx>=0){assert(!memcmp(dense,y,nx*sizeof(int32_t)));rows+=nx;groups+=gx;accepted++;}}
 printf("PASS %d exact R156 tile plans; %llu accepted; %llu rows; %llu workgroups\n",n,(unsigned long long)accepted,(unsigned long long)rows,(unsigned long long)groups);uint64_t old[5],new[5],s,t;for(int k=0;k<5;k++){if(k&1){new[k]=run(a,n,0,&s);old[k]=run(a,n,1,&t);}else{old[k]=run(a,n,1,&t);new[k]=run(a,n,0,&s);}assert(s==t);}printf("median 100000 plans R156 %.3f ms R157 %.3f ms\n",med(old)/1e6,med(new)/1e6);free(a);return 0;}

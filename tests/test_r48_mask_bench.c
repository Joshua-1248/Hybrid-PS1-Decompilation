#define _POSIX_C_SOURCE 200809L
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <time.h>
#include "gl_high_mask_pack.h"
static double seconds(void){struct timespec t;assert(!clock_gettime(CLOCK_MONOTONIC,&t));return t.tv_sec+t.tv_nsec*1e-9;}
static void old_pack(uint32_t*d,size_t bit,const uint16_t*s,size_t n){for(size_t i=0;i<n;i++,bit++)if(s[i]&0x8000)d[bit>>5]|=UINT32_C(1)<<(bit&31);}
static uint32_t src_rng=21443;
static uint32_t rnd(void){src_rng=src_rng*1664525u+1013904223u;return src_rng;}
static volatile uint32_t sink;
int main(void){enum{W=1920,H=256,N=W*H,WORDS=(N+31)/32+H*2};uint16_t*s=malloc(N*2);uint32_t*a=calloc(WORDS,4),*b=calloc(WORDS,4);assert(s&&a&&b);for(size_t i=0;i<N;i++)s[i]=(uint16_t)(rnd()>>16);
 for(int y=0;y<H;y++){size_t bit=(size_t)y*(W+3)+y%3;old_pack(a,bit,s+y*W,W-y%113);glh_pack_mask(b,bit,s+y*W,W-y%113);}assert(!memcmp(a,b,WORDS*4));
 for(int mode=0;mode<2;mode++){double t[5];for(int rep=0;rep<5;rep++){double begin=seconds();for(int k=0;k<150;k++){memset(a,0,WORDS*4);for(int y=0;y<H;y++){size_t bit=(size_t)y*(W+3)+y%3;if(mode)glh_pack_mask(a,bit,s+y*W,W-y%113);else old_pack(a,bit,s+y*W,W-y%113);}sink^=a[k];}t[rep]=seconds()-begin;}for(int i=0;i<5;i++)for(int j=i+1;j<5;j++)if(t[i]>t[j]){double z=t[i];t[i]=t[j];t[j]=z;}printf("mask pack %s: %.3f ms for 150 plans; %.3f M input lanes/s (nominal)\n",mode?"R48":"R47",t[2]*1000,150.0*N/t[2]/1e6);}
 free(s);free(a);free(b);return 0;}

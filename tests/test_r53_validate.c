#define _POSIX_C_SOURCE 200809L
#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <time.h>
#include "gl_high_validate.h"
static uint32_t state=0x73421;
static uint32_t rnd(void){state^=state<<13;state^=state>>17;state^=state<<5;return state;}
static unsigned old(const uint32_t*o,size_t n,int rgb){if(n%(rgb?3:2))return 2;int a=0,b=0;if(rgb){uint32_t f=0;for(size_t i=0;i<n;i+=3)f|=o[i+1]|o[i+2];a=!!(f&0x40000000u);b=!!(f&0x3f000000u);}else for(size_t i=0;i<n;i+=2){uint32_t x=o[i]&131071u,y=(o[i]>>17)|((o[i+1]&3u)<<15),z=o[i+1]>>2;a|=x==65537||y==65537||z==65537;b|=x>65537||y>65537||z>65537;}return a|(b<<1);}
static void pack(uint32_t*p,uint32_t x,uint32_t y,uint32_t z){p[0]=x|(y<<17);p[1]=(y>>15)|(z<<2);}
static void valid(uint32_t*p,size_t n,int rgb){for(size_t i=0;i<n;i+=rgb?3:2)if(rgb){p[i]=rnd();p[i+1]=rnd()&0x80ffffffu;p[i+2]=rnd()&0x80ffffffu;}else pack(p+i,rnd()%65537,rnd()%65537,rnd()%65537);}
static double sec(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec*1e-9;}
static volatile unsigned sink;
static unsigned (*volatile oldfn)(const uint32_t*,size_t,int)=old;
static unsigned (*volatile newfn)(const uint32_t*,size_t,int)=glh_validate_words;
int main(void){uint32_t p[260];for(int rgb=0;rgb<2;rgb++){int g=rgb?3:2;for(int i=0;i<40000;i++){size_t n=(rnd()%80)*g;unsigned shift=rnd()%4;uint32_t*q=p+shift;valid(q,n,rgb);assert(!glh_validate_words(q,n,rgb));if(n){size_t k=rnd()%(n/g)*g;if(i%4==0){for(size_t j=0;j<n;j++)q[j]=rnd();}else if(rgb){q[k+1+rnd()%2]|=i%3==0?0x40000000u:0x20000000u;}else{uint32_t v[3]={0,0,0};v[rnd()%3]=i%3==0?65537u:65538u+(rnd()%65534);pack(q+k,v[0],v[1],v[2]);}assert(glh_validate_words(q,n,rgb)==old(q,n,rgb));}assert(glh_validate_words(q,n+1,rgb)==2);}
 size_t n=(size_t)1382400*g;uint32_t*q=malloc(n*4);assert(q);valid(q,n,rgb);double t[2][5];for(int r=0;r<5;r++)for(int k=0;k<2;k++){int method=(k+r)%2;double a=sec();for(int i=0;i<32;i++)sink|=(method?newfn:oldfn)(q,n,rgb);t[method][r]=(sec()-a)*1000/32;}for(int k=0;k<2;k++)for(int i=0;i<5;i++)for(int j=i+1;j<5;j++)if(t[k][j]<t[k][i]){double d=t[k][i];t[k][i]=t[k][j];t[k][j]=d;}printf("color=%d 40000 randomized cases PASS, %zu words: scalar %.4f ms new %.4f ms\n",rgb,n,t[0][2],t[1][2]);free(q);}assert(!sink);return 0;}

/* Verify the exact integer row solver independently of any GPU. */
#include <stdint.h>
#include <stdio.h>
#include <assert.h>
#include "raster_span.h"
static uint32_t state=0x74349231;
static uint32_t rnd(void){state^=state<<13;state^=state>>17;state^=state<<5;return state;}
int main(void){unsigned nonempty=0,empty=0;for(unsigned k=0;k<200000;k++){
 int n=1+rnd()%1024;int64_t e[3],b[3],s[3];for(int i=0;i<3;i++){e[i]=(int64_t)(int32_t)rnd()*256;b[i]=(int32_t)(rnd()%10000)-5000;s[i]=(int64_t)(int32_t)rnd()*16;if(k%17==0)s[i]=0;}
 int first=-1,last=-1,a=-1,z=-1;for(int j=0;j<n;j++){int ok=1;for(int i=0;i<3;i++)if(e[i]+b[i]+s[i]*j<0)ok=0;if(ok){if(a<0)a=j;z=j;}}
 int ok=raster_span(e,b,s,n,&first,&last);assert(ok==(a>=0));if(ok){assert(first==a&&last==z);nonempty++;}else empty++;
 }printf("PASS 200000 exact row comparisons; nonempty=%u empty=%u\n",nonempty,empty);return 0;}

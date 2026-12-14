/* Compare R47 foreground/composition against the preserved two independent
 * CPU shade equations over all draw flags, masks, blend modes, and colors. */
#include "../src/gpu.c"
#include <assert.h>
#include <stdio.h>
static uint32_t rng=0x47f0da11u;
static unsigned randword(void){rng=rng*1664525u+1013904223u;return rng>>8;}
int main(void){
 H*h=calloc(1,sizeof *h);assert(h);unsigned count=0;
 for(int f=0;f<16;f++)for(int mode=0;mode<4;mode++)for(int mask=0;mask<4;mask++)for(int k=0;k<4096;k++){
  Mode m={.textured=!!(f&1),.raw=!!(f&2),.semi=!!(f&4),.dither=!!(f&8),.smode=mode};h->gpu_env[5]=mask;
  int x=randword()%1024,y=randword()%512,r=randword()%256,g=randword()%256,b=randword()%256;uint16_t t=k%17?(uint16_t)randword():0,d=(uint16_t)randword(),d0=d;uint32_t rgb=randword()&0xffffffu,c=rgb;
  uint16_t exp=shade_value_tex(h,&m,x,y,r,g,b,t,d);uint32_t expc=shade_full_tex(h,&m,r,g,b,t,d,rgb);
  if(!m.textured||t){VisualForeground fg=visual_foreground(&m,x,y,r,g,b,t,mask);visual_store(fg,mode,mask,&d,&c);visual_store(fg,mode,mask,&d0,NULL);}
  assert(d==exp&&d0==exp&&c==expc);count++;
 }
 printf("R47 shared shade: %u native/full/dual blend and mask comparisons PASS\n",count);free(h);return 0;
}

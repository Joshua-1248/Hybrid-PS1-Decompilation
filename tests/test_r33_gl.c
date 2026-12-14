/* Real desktop SDL GL driver + production GP0 bridge. The test alone may use
 * llvmpipe; the game's production hardware detector still refuses it. */
#define main old_renderer_test_main
#include "test_renderer_sdl.c"
#undef main
#include "runtime.h"
#include "pc_options.h"
#include "gpu_window.h"
#include "gl_primitives.h"
#include <inttypes.h>
static H *h;
static void g0(uint32_t v){writemem(h,0x1f801810u,v,4);assert(!h->stopped);}
static uint32_t xy(int x,int y){return ((uint32_t)(y&2047)<<16)|(uint32_t)(x&2047);}
static uint64_t hash(const void *data,size_t n){const unsigned char*p=data;uint64_t r=1469598103934665603ull;while(n--)r=(r^*p++)*1099511628211ull;return r;}
static void prep(unsigned seed){
 pc_options=0;gpu_reset(h);
 uint32_t rng=seed+1;for(size_t i=0;i<1024u*512u;i++){rng=rng*1664525u+1013904223u;h->vram[i]=(uint16_t)(rng>>16);}
 /* Explicit transparent palette entries and direct texture data. */
 for(int i=0;i<256;i+=11)h->vram[480*1024+128+i]=0;
 for(int y=256;y<512;y+=3)for(int x=640;x<896;x+=5)h->vram[y*1024+x]=0;
 g0(0xe3000000u);g0(0xe407ffffu);
}
static void polygon(int mode,int raw,int semi,int gouraud,int dither,int mask,int variant,int overlap){
 int tex=mode>=0;unsigned tp=(unsigned)(10|(1<<4)|((semi<0?0:semi)<<5)|((tex?mode:0)<<7));
 if(overlap)tp=0x0; /* texture and drawing destination overlap */
 g0(0xe1000000u|tp|(dither?0x200:0));g0(0xe6000000u|(unsigned)mask);
 g0(0xe2000000u|(variant?0x00068c63u:0));
 /* Negative/offset and clipped coords, opposite winding, varying vertex
  * colours, UVs, and packed CLUT index. A second draw changes geometry. */
 int x[3]={variant?-17:5,variant?109:132,variant?13:40};int y[3]={variant?13:3,variant?124:18,variant?117:145};
 if(variant){int t=x[1];x[1]=x[2];x[2]=t;t=y[1];y[1]=y[2];y[2]=t;}
 unsigned cmd=0x20u|(tex?4u:0u)|(raw?1u:0u)|(semi>=0?2u:0u)|(gouraud?16u:0u);
 uint32_t colors[]={0x6387cd,0xf02913,0x19ff90};unsigned uv[]={0x0203,0xee19,0x31ec};
 g0((cmd<<24)|colors[variant?1:0]);
 for(int i=0;i<3;i++){if(i&&gouraud)g0(colors[i]);g0(xy(x[i],y[i]));if(tex)g0(uv[i]|(i==0?((480u<<6)|8u)<<16:i==1?tp<<16:0));}
}
#define CASES 140
static uint64_t expected[CASES];
static void suite(int gpu){
 int n=0;
 for(int mode=-1;mode<3;mode++)for(int semi=-1;semi<4;semi++)for(int raw=0;raw<=(mode>=0);raw++)for(int shade=0;shade<2;shade++){
  for(int mask=0;mask<2;mask++){
   prep((unsigned)n);int maskbits=mask?3:0;
   polygon(mode,raw,semi,shade,1,maskbits,0,0);
   polygon(mode,raw,semi,shade,1,maskbits,1,0);
   uint64_t value=hash(h->vram,sizeof h->vram);
   assert(n<CASES);if(gpu){if(value!=expected[n])fprintf(stderr,"case %d mode %d semi %d raw %d shade %d mask %d mismatch\n",n,mode,semi,raw,shade,mask);assert(value==expected[n]);}else expected[n]=value;
   n++;
  }
 }
 printf("%s sequence cases %d\n",gpu?"GL":"CPU",n);
}
/* R34 cache regression: actual GP0 commands, direct VRAM writes, texture
 * upload, palette mutation, destination changes and reset/repopulation. */
static uint64_t cache_expected[10];
static void cache_sequence(int gpu){
 const uint64_t band=1024u*16u*4u;
 prep(12345);
 uint64_t bytes=0,calls=0,readback=0,hits=0;
 if(gpu)glp_transfer_stats(&bytes,&calls,&readback,&hits);
 for(int i=0;i<10;i++){
  if(i==3)h->vram[200*1024+17]^=0x5555; /* outside needed bands */
  if(i==4){ /* genuine guest CPU->VRAM write into a sampled texture band */
   g0(0xa0000000);g0(xy(640,258));g0(xy(2,1));g0(0x12345678);
  }
  if(i==5)for(int x=128;x<144;x++)h->vram[480*1024+x]=0x7c00;
  if(i==6)h->vram[10*1024+10]^=0x7fff;
  if(i==7)prep(12346); /* reset + entirely new VRAM contents */
  if(i==8){ /* intervening CPU-only fill of destination band */
   g0(0x0200ff00);g0(xy(0,0));g0(xy(32,16));
  }
  polygon(0,1,-1,0,0,0,0,0);
  uint64_t value=hash(h->vram,sizeof h->vram);
  if(!gpu)cache_expected[i]=value;
  else{
   assert(value==cache_expected[i]);
   uint64_t b,c,r,hit;glp_transfer_stats(&b,&c,&r,&hit);
   printf("R34 cache step %d upload=%"PRIu64" calls=%"PRIu64" readback=%"PRIu64" unchanged bands=%"PRIu64"\n",i,b-bytes,c-calls,r-readback,hit-hits);
   assert(r>readback);
   if(i==0)assert(b-bytes==26*band&&c-calls==2);
   if(i==1||i==2||i==3||i==9)assert(b==bytes&&c==calls);
   if(i==4||i==5||i==6||i==8){
    const char*opt=getenv("HYBRID_GL_VRAM_PARTIAL");
    if(opt&&!strcmp(opt,"0"))assert(b-bytes==band&&c-calls==1);
    else {assert(b>bytes&&b-bytes<band&&c-calls==1);if(i==4)assert(b-bytes==8);if(i==5)assert(b-bytes==64);if(i==6)assert(b-bytes==4);}
   }
   if(i==7)assert(b-bytes==26*band);
   bytes=b;calls=c;readback=r;hits=hit;
  }
 }
}
#ifdef R35_TEST_EMBEDDED
int prior_gl_test_main(void){
#else
int main(void){
#endif
 h=calloc(1,sizeof *h);assert(h);suite(0);cache_sequence(0);
 void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);
 assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R33 GL GP0",0,0,64,48,SDL_WINDOW_RESIZABLE);assert(w);
 SDL_Renderer*r=NULL;for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}
 assert(r);pixels(r);assert(glp_start(p_SDL_GL_GetProcAddress,current));suite(1);
 uint64_t gpu,checks,fail;glp_stats(&gpu,&checks,&fail);printf("compute committed=%"PRIu64" first-use checks=%"PRIu64" failures=%"PRIu64"\n",gpu,checks,fail);assert(gpu>=100&&checks>=40&&fail==0);
 /* Texture feedback and optional enhancements must not enter compute. */
 prep(999);polygon(0,0,-1,0,0,0,0,1);uint64_t g2,c2,f2;glp_stats(&g2,&c2,&f2);assert(gpu==g2&&checks==c2&&fail==f2);
 prep(998);pc_options=PC_TRUE_COLOR;gpu_color_prepare(h);polygon(-1,0,-1,0,0,0,0,0);glp_stats(&g2,&c2,&f2);assert(gpu==g2&&checks==c2&&fail==f2);gpu_color_release(h);
 prep(997);pc_options=PC_WINDOW_3D;gpu_window_prepare(h,640,480);polygon(-1,0,-1,0,0,0,0,0);glp_stats(&g2,&c2,&f2);assert(gpu==g2&&checks==c2&&fail==f2);gpu_window_release(h);
 uint64_t uploaded,transfers,readback,hits;glp_transfer_stats(&uploaded,&transfers,&readback,&hits);
 printf("R34 suite uploaded=%"PRIu64" transfers=%"PRIu64" readback=%"PRIu64" hits=%"PRIu64" R33 baseline=%"PRIu64"\n",uploaded,transfers,readback,hits,(gpu+checks)*UINT64_C(2097152));
 assert(uploaded<(gpu+checks)*UINT64_C(2097152)&&hits>0);
 pixels(r);glp_stop();assert(glp_start(p_SDL_GL_GetProcAddress,current));cache_sequence(1);glp_stop();
 /* Negative control: a deliberately wrong CPU oracle must disable the
  * backend and not commit the unverified output. */
 assert(glp_start(p_SDL_GL_GetProcAddress,current));prep(1000);
 GLPrimitive job={{0,0,81,81,0,0,80,0,0,80,0,0,0,0,0,0,0,0,0,255,0,0,0,0}};
 assert(glp_eligible(&job));uint64_t before=hash(h->vram,sizeof h->vram);
 assert(glp_try(h->vram,&job)==2);assert(hash(h->vram,sizeof h->vram)==before);
 h->vram[0]=0x1234;glp_verify(h->vram,&job);glp_stats(&g2,&c2,&f2);assert(g2==0&&c2==1&&f2==1&&!glp_available());
 before=hash(h->vram,sizeof h->vram);assert(glp_try(h->vram,&job)==0);assert(hash(h->vram,sizeof h->vram)==before);
 job.p[10]=GLP_TEXTURED;job.p[11]=960;job.p[13]=2;assert(!glp_eligible(&job)); /* wrapped page */
 job.p[10]=0;job.p[2]=2;assert(!glp_eligible(&job)); /* small region */
 pixels(r);glp_stop();assert(!glp_available());p_SDL_DestroyRenderer(r);
 int active,fall;r=renderer_create(w,RENDERER_SOFTWARE,&active,&fall);assert(r&&active==0);pixels(r);p_SDL_DestroyRenderer(r);
 p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);free(h);puts("R34 native triangle parity, persistent cache, fallback, same-context SDL presentation PASS");return 0;
}

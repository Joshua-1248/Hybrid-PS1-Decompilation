/* Real OpenGL enhanced transfer test, no retail data needed. */
#define _POSIX_C_SOURCE 200809L
#include <assert.h>
#include <inttypes.h>
#include "../new/gl_primitives.c"
#define main renderer_fixture_main
#include "test_renderer_sdl.c"
#undef main
static void check(GLPContext current,int legacy,int scale,int color){
 if(legacy)setenv("HYBRID_GL_COALESCE_DOWNLOAD","0",1);else unsetenv("HYBRID_GL_COALESCE_DOWNLOAD");
 assert(glp_start(p_SDL_GL_GetProcAddress,current));glr_enable(1);
 size_t n=1024u*512u*scale*scale,band=n/32;
 uint16_t *v=malloc(n*2),*expected=malloc(n*2);uint32_t *rgb=color?malloc(n*4):NULL,*ce=color?malloc(n*4):NULL;assert(v&&expected&&(!color||(rgb&&ce)));
 for(size_t i=0;i<n;i++){v[i]=expected[i]=(uint16_t)(i^(i>>16));if(color)rgb[i]=ce[i]=(uint32_t)((i*17)&0xffffff);}
 assert(glr_begin(v,rgb,scale,scale));glp_timing_enable(1);
 uint32_t dirty=0;int ys[]={32,240,496},hs[]={160,16,32};
 for(int k=0;k<3;k++){
  uint16_t p=(uint16_t)(0x8123+k);uint32_t c=0x123456u+k;
  assert(glr_fill(13,ys[k],71,hs[k],p,c));
  for(int y=0;y<hs[k];y++){int row=(ys[k]+y)&511;dirty|=UINT32_C(1)<<(row/16);for(int dy=0;dy<scale;dy++)for(int x=13*scale;x<84*scale;x++){size_t i=((size_t)row*scale+dy)*1024*scale+x;expected[i]=p;if(color)ce[i]=c;}}
 }
 assert(rg.gpu_dirty==dirty);
 uint64_t calls0,calls1;glp_readback_timing(&calls0,NULL);uint64_t bytes0=rg.download_bytes;
 glr_cpu_write(32*scale,32*scale);uint32_t partial=(UINT32_C(1)<<2)|(UINT32_C(1)<<3);assert(rg.gpu_dirty==(dirty&~partial));
 glp_readback_timing(&calls1,NULL);assert(calls1-calls0==(unsigned)(legacy?2:1)*(1+color));assert(!memcmp(v+2*band,expected+2*band,2*band*2));if(color)assert(!memcmp(rgb+2*band,ce+2*band,2*band*4));
 glr_cpu_write(16*scale,16*scale);size_t i=band+7;v[i]=expected[i]=0xfedc;if(color)rgb[i]=ce[i]=0xabcdef;
 assert(glr_sync_cpu());assert(!rg.gpu_dirty&&!rg.cpu_dirty);assert(!memcmp(v,expected,n*2));if(color)assert(!memcmp(rgb,ce,n*4));
 glp_readback_timing(&calls1,NULL);unsigned want=(legacy?13u:5u)*(1+color);assert(calls1-calls0==want);assert(rg.download_bytes-bytes0==13*band*4*(1+color));
 printf("scale=%d RGB=%d legacy=%d bands=13 reads=%"PRIu64" bytes=%"PRIu64" scratch_bands=%u PASS\n",scale,color,legacy,calls1-calls0,rg.download_bytes-bytes0,rg.scratch_bands);
 glp_stop();free(v);free(expected);free(rgb);free(ce);
}
int main(void){void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
#define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
#undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R163 readback",0,0,64,48,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 for(int scale=1;scale<=2;scale++)for(int color=0;color<2;color++)for(int legacy=1;legacy>=0;legacy--)check(current,legacy,scale,color);
 p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);puts("R163 full-surface exact parity and readback counters PASS");return 0;}

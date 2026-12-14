/* Runtime SDL integration. Run under Xvfb with LIBGL_ALWAYS_SOFTWARE=1 to
 * test real OpenGL rendering and production refusal of software GL devices. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <dlfcn.h>
#include "sdl2_abi.h"
#define FUNCS(X) \
 X(int,SDL_Init,(Uint32)) \
 X(void,SDL_Quit,(void)) \
 X(SDL_Window*,SDL_CreateWindow,(const char*,int,int,int,int,Uint32)) \
 X(void,SDL_DestroyWindow,(SDL_Window*)) \
 X(int,SDL_GetNumRenderDrivers,(void)) \
 X(int,SDL_GetRenderDriverInfo,(int,SDL_RendererInfo*)) \
 X(int,SDL_GetRendererInfo,(SDL_Renderer*,SDL_RendererInfo*)) \
 X(SDL_Renderer*,SDL_CreateRenderer,(SDL_Window*,int,Uint32)) \
 X(void,SDL_DestroyRenderer,(SDL_Renderer*)) \
 X(void*,SDL_GL_GetProcAddress,(const char*)) \
 X(int,SDL_RenderClear,(SDL_Renderer*)) \
 X(SDL_Texture*,SDL_CreateTexture,(SDL_Renderer*,Uint32,int,int,int)) \
 X(void,SDL_DestroyTexture,(SDL_Texture*)) \
 X(int,SDL_UpdateTexture,(SDL_Texture*,const SDL_Rect*,const void*,int)) \
 X(int,SDL_RenderCopy,(SDL_Renderer*,SDL_Texture*,const SDL_Rect*,const SDL_Rect*)) \
 X(void,SDL_RenderPresent,(SDL_Renderer*)) \
 X(int,SDL_RenderReadPixels,(SDL_Renderer*,const SDL_Rect*,Uint32,void*,int))
#define DECL(r,n,a) static r(*p_##n)a;
FUNCS(DECL)
#include "renderer_sdl.h"
static void pixels(SDL_Renderer*r){
 uint32_t in[64*48],out[64*48];for(int y=0;y<48;y++)for(int x=0;x<64;x++)in[y*64+x]=((unsigned)x*4<<16)|((unsigned)y*5<<8)|(unsigned)(x^y);
 SDL_Texture*t=p_SDL_CreateTexture(r,SDL_PIXELFORMAT_XRGB8888,SDL_TEXTUREACCESS_STREAMING,64,48);assert(t);
 assert(!p_SDL_UpdateTexture(t,NULL,in,64*4));assert(!p_SDL_RenderClear(r));assert(!p_SDL_RenderCopy(r,t,NULL,NULL));
 assert(!p_SDL_RenderReadPixels(r,NULL,SDL_PIXELFORMAT_XRGB8888,out,64*4));for(int i=0;i<64*48;i++)assert((out[i]&0xffffff)==in[i]);
 p_SDL_RenderPresent(r);p_SDL_DestroyTexture(t);
}
int main(void){void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
#define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("renderer test",0,0,64,48,SDL_WINDOW_RESIZABLE);assert(w);
 int active=-1,fall=-1;SDL_Renderer*r=renderer_create(w,RENDERER_SOFTWARE,&active,&fall);assert(r&&active==0&&!fall);pixels(r);p_SDL_DestroyRenderer(r);
 /* Exercise real OpenGL independently even when production must reject the
  * software GL driver. Never expose this bypass in the game. */
 int gl_checked=0;for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(p_SDL_GetRenderDriverInfo(i,&info)||!renderer_gl_candidate(info.name))continue;
 r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);if(!r)continue;pixels(r);p_SDL_DestroyRenderer(r);gl_checked++;}
 assert(gl_checked>0);
 r=renderer_create(w,RENDERER_HARDWARE,&active,&fall);assert(r);if(getenv("LIBGL_ALWAYS_SOFTWARE"))assert(active==0&&fall==1);pixels(r);p_SDL_DestroyRenderer(r);
 r=renderer_create(w,RENDERER_SOFTWARE,&active,&fall);assert(r&&active==0&&!fall);pixels(r);p_SDL_DestroyRenderer(r);
 p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);printf("Same-window software/GL texture readback, %d actual GL drivers, fallback and recreation PASS\n",gl_checked);return 0;}

/* R132: default paired dispatch and explicit opt-out, using existing fixture. */
#define R106_TEST_EMBEDDED
#include "test_r106_corrected_batch.c"
#undef R106_TEST_EMBEDDED
#include "gl_surface.h"
int main(void){
 h=calloc(1,sizeof*h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R132 paired defaults",0,0,960,720,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 unsetenv("HYBRID_GL_NATIVE_RUN");unsetenv("HYBRID_GL_NATIVE_PAIR");unsetenv("HYBRID_GL_TILE_BATCH");unsetenv("HYBRID_GL_RECT_BATCH");
 unsigned opts=options(2,1);setup(opts,960,720);tagged_run(12,2,2,0);snapshot(expected_frame,960,720);memcpy(expected_vram,h->vram,sizeof expected_vram);
 for(int disable=0;disable<2;disable++){
  if(disable)setenv("HYBRID_GL_NATIVE_PAIR","0",1);
  assert(glp_start(count_resolve,current));glr_enable(1);setup(opts,960,720);tagged_run(12,2,2,0);assert(gpu_window_present(h,960,720));uint64_t pairs=glr_native_paired();assert(disable?!pairs:pairs>0);gpu_native_sync(h);snapshot(actual_frame,960,720);assert(!memcmp(expected_frame,actual_frame,sizeof expected_frame)&&!memcmp(expected_vram,h->vram,sizeof expected_vram));printf("pair opt-out=%d dispatches=%"PRIu64" exact=1\n",disable,pairs);glp_stop();
 }
 gpu_window_release(h);gpu_color_release(h);free(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);return 0;
}

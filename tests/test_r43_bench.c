#define R40_TEST_EMBEDDED 1
#include "test_r37_high.c"
#undef R40_TEST_EMBEDDED
int main(void){
 h=calloc(1,sizeof *h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R43 benchmark",0,0,64,48,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 uint64_t ref[2];for(int color=0;color<2;color++){bench(0,color);ref[color]=hash(actual_frame,sizeof actual_frame);}
 for(int replay=0;replay<2;replay++){
  assert(!setenv("HYBRID_GL_HIGH_REPLAY",replay?"1":"0",1));assert(glp_start(resolve,current));printf("replay=%d\n",replay);
  for(int color=0;color<2;color++){bench(1,color);assert(hash(actual_frame,sizeof actual_frame)==ref[color]);}
  uint64_t d,c,f,b,hits,saved,stores,misses;glh_stats(&d,&c,&f,&b);glh_replay_stats(&hits,&saved,&stores,&misses);
  printf("replay=%d commits=%"PRIu64" checks=%"PRIu64" failures=%"PRIu64" readback_bytes=%"PRIu64" hits=%"PRIu64" saved=%"PRIu64" stores=%"PRIu64" misses=%"PRIu64"\n",replay,d,c,f,b,hits,saved,stores,misses);assert(!f&&d>0&&(!replay||hits>0));glp_stop();
 }
 gpu_window_release(h);gpu_color_release(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);free(h);return 0;
}

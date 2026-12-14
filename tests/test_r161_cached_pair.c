/* Actual GP0 ordered pair batches, compare cached destination and R160-style
 * uncached destination at all blend modes, mask bits and mixed texels. */
#define R159_TEST_EMBEDDED
#include "test_r159_pair_batch.c"
#undef R159_TEST_EMBEDDED
int main(void){
 h=calloc(1,sizeof*h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,nm,a) *(void**)(&p_##nm)=dlsym(lib,#nm);assert(p_##nm);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R161 cached pair",0,0,960,720,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 unsigned cases=0;uint64_t cached_total=0;
 for(int blend=0;blend<4;blend++)for(int color=0;color<2;color++){
  /* Native pair path requires full color; native-only modes remain reference
   * regression fixtures, not assertions of cached pair eligibility. */
  int mask=(blend+color)&3;int layers=24;
  for(int on=0;on<2;on++){
   glp_stop();if(on)unsetenv("HYBRID_GL_PAIR_CACHE");else setenv("HYBRID_GL_PAIR_CACHE","0",1);
   assert(glp_start(batch_resolve,current));glr_enable(1);glr_pair_batch_enable(1);rapid_setup(1,color,mask);
   uint64_t b0,t0;glr_pair_batch_stats(&b0,&t0);uint64_t c0=glr_pair_cached_batches();
   launches=groups=0;double start=sec();rapid(blend,mask,layers);gpu_native_sync(h);snapshot(actual_frame,960,720);double ms=(sec()-start)*1000;
   uint64_t b,t;glr_pair_batch_stats(&b,&t);uint64_t c=glr_pair_cached_batches()-c0;
   assert(b>b0&&t>t0);assert(on?c==b-b0:c==0);
   printf("blend=%d white=%d mask=%d cache=%d batches=%"PRIu64" cached=%"PRIu64" groups=%"PRIu64" ms=%.3f\n",blend,color,mask,on,b-b0,c,groups,ms);fflush(stdout);
   if(!on){memcpy(ref_frame,actual_frame,sizeof actual_frame);memcpy(ref_vram,h->vram,sizeof ref_vram);}
   else{assert(!memcmp(ref_frame,actual_frame,sizeof actual_frame)&&!memcmp(ref_vram,h->vram,sizeof ref_vram));cached_total+=c;}
  }cases++;
 }
 printf("R161 %u full frame/native comparisons cached batches=%"PRIu64" PASS\n",cases,cached_total);
 glp_stop();gpu_window_release(h);gpu_color_release(h);free(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);return 0;
}

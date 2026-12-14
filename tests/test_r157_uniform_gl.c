/* Compare actual resident GL uniform traffic with partial arrays disabled
 * and with ordinary default settings, preserving all four blend modes. */
#define R149_TEST_EMBEDDED
/* R158-Claude-GL01: this test characterises the per-triangle paired route
 * (tile-plan cache, uniform reuse/deltas). It pins that route explicitly;
 * the default ordered paired batch is covered by test_r159_pair_batch. */
#include "test_r149_rapid_effects.c"
#undef R149_TEST_EMBEDDED
static uint64_t words,calls,queries;
static void(*real_uniform)(int,int,const int*);
static void(*real_uniform4)(int,int,const int*);
static void count_uniform4(int loc,int n,const int*v){words+=n*4;calls++;real_uniform4(loc,n,v);}
static int(*real_location)(unsigned,const char*);
static void count_uniform(int loc,int n,const int*v){words+=n;calls++;real_uniform(loc,n,v);}
static int count_location(unsigned p,const char*n){queries++;return real_location(p,n);}
static void*resolve157(const char*n){void*p=effect_resolve(n);if(!strcmp(n,"glUniform1iv")){memcpy(&real_uniform,&p,sizeof p);__typeof__(&count_uniform) f=&count_uniform;memcpy(&p,&f,sizeof p);}if(!strcmp(n,"glGetUniformLocation")){memcpy(&real_location,&p,sizeof p);__typeof__(&count_location) f=&count_location;memcpy(&p,&f,sizeof p);}if(!strcmp(n,"glUniform4iv")){memcpy(&real_uniform4,&p,sizeof p);__typeof__(&count_uniform4) f=&count_uniform4;memcpy(&p,&f,sizeof p);}return p;}
int main(void){h=calloc(1,sizeof*h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R157 uniform delta",0,0,960,720,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 uint64_t before=0,after=0;
 for(int blend=0;blend<4;blend++){
  glp_stop();rapid_setup(1,blend&1,blend);rapid(blend,blend,8);gpu_native_sync(h);snapshot(expected_frame,960,720);memcpy(expected_vram,h->vram,sizeof expected_vram);
  for(int pass=0;pass<2;pass++){
   glp_stop();if(pass)unsetenv("HYBRID_GL_PARTIAL_UNIFORMS");else setenv("HYBRID_GL_PARTIAL_UNIFORMS","0",1);
   assert(glp_start(resolve157,current));glr_enable(1);glr_pair_batch_enable(0);rapid_setup(1,blend&1,blend);assert(glr_active());rapid(blend,blend,8);gpu_native_sync(h);rapid_setup(1,blend&1,blend);
   words=calls=queries=0;rapid(blend,blend,8);uint64_t wc=words,cc=calls,qc=queries;gpu_native_sync(h);snapshot(actual_frame,960,720);assert(!memcmp(expected_frame,actual_frame,sizeof actual_frame)&&!memcmp(expected_vram,h->vram,sizeof expected_vram));
   printf("blend=%d partial=%d words=%"PRIu64" calls=%"PRIu64" queries=%"PRIu64" frame=%016"PRIx64" vram=%016"PRIx64"\n",blend,pass,wc,cc,qc,hash(actual_frame,sizeof actual_frame),hash(h->vram,sizeof h->vram));fflush(stdout);if(pass)after+=wc;else before+=wc;
  }
 }
 printf("PASS 8 full-frame and native VRAM comparisons; uniform words %"PRIu64" -> %"PRIu64"\n",before,after);assert(after<before);glp_stop();gpu_window_release(h);gpu_color_release(h);free(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);return 0;
}

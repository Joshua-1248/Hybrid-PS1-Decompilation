/* R150: exercise compact workgroup mapping and count actual GL dispatches
 * during sustained overlapping textured effects. The same test can link
 * against R149's unmodified OpenGL object for A/B comparison. */
#define R149_TEST_EMBEDDED
#include "test_r149_rapid_effects.c"
#undef R149_TEST_EMBEDDED
#include "gl_dispatch_grid.h"
static uint64_t launches,groups;
static void (*real_dispatch)(unsigned,unsigned,unsigned);
static void dispatch_count(unsigned x,unsigned y,unsigned z){launches++;groups+=(uint64_t)x*y*z;real_dispatch(x,y,z);}
static void *dispatch_resolve(const char*n){void*p=effect_resolve(n);if(!strcmp(n,"glDispatchCompute")){memcpy(&real_dispatch,&p,sizeof p);__typeof__(&dispatch_count) f=&dispatch_count;memcpy(&p,&f,sizeof p);}return p;}
static void planner(void){
 for(unsigned limit=256;limit<=1024;limit*=4){
  for(unsigned n=1;n<=1024u*512u+8192u;n++){
   unsigned x,y;gl_dispatch_grid(n,limit,&x,&y);uint64_t total=(uint64_t)x*y;
   assert(x&&x<=limit&&y&&y<=65535&&total>=n&&total-n<y);
   unsigned oldx=n<limit?n:limit;uint64_t old=(uint64_t)oldx*((n+oldx-1)/oldx);assert(total<=old);
   assert((uint64_t)(y-1)*x<n); /* last row is not entirely padding */
  }
 }
 unsigned x,y;gl_dispatch_grid(1025,1024,&x,&y);assert(x==513&&y==2);
 printf("PASS 1,064,960 launch plans; 1025 logical groups -> %u launched (old 2048)\n",x*y);
}
int main(void){
 planner();
 h=calloc(1,sizeof*h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R150 launch grid",0,0,960,720,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 for(int blend=0;blend<4;blend++)for(int white=0;white<2;white++){
  int mask=(blend+white)&3;
  glp_stop();rapid_setup(1,white,mask);rapid(blend,mask,24);gpu_native_sync(h);snapshot(expected_frame,960,720);memcpy(expected_vram,h->vram,sizeof expected_vram);
  assert(glp_start(dispatch_resolve,current));glr_enable(1);rapid_setup(1,white,mask);assert(glr_active());
  /* Warm the actual native/enhanced paired programs before counting. */
  rapid(blend,mask,24);gpu_native_sync(h);rapid_setup(1,white,mask);
  uint64_t paired_before=glr_native_paired();launches=groups=0;rapid(blend,mask,24);uint64_t draw_launches=launches,draw_groups=groups,paired=glr_native_paired()-paired_before;
  gpu_native_sync(h);snapshot(actual_frame,960,720);
  assert(paired>0);assert(!memcmp(expected_frame,actual_frame,sizeof actual_frame)&&!memcmp(expected_vram,h->vram,sizeof expected_vram));
  printf("blend=%d white=%d mask=%d paired=%"PRIu64" launches=%"PRIu64" groups=%"PRIu64" frame=%016"PRIx64" vram=%016"PRIx64"\n",blend,white,mask,paired,draw_launches,draw_groups,hash(actual_frame,sizeof actual_frame),hash(h->vram,sizeof h->vram));fflush(stdout);
 }
 puts("PASS 8 sustained 24-quad paired-dispatch full-frame/native VRAM comparisons");
 glp_stop();gpu_window_release(h);gpu_color_release(h);free(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);return 0;
}

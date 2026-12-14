/* Independently authored regression: verify scoped state reuse and exact output. */
#define R106_TEST_EMBEDDED
#include "test_r106_corrected_batch.c"
#undef R106_TEST_EMBEDDED
#include "gl_surface.h"
static uint64_t use_calls,bind_calls,queries;
static void (*real_use)(unsigned);
static void (*real_bind)(unsigned,unsigned,unsigned);
static void (*real_get)(unsigned,int*);
static void counted_use(unsigned p){use_calls++;real_use(p);}
static void counted_bind(unsigned t,unsigned i,unsigned b){bind_calls++;real_bind(t,i,b);}
static void counted_get(unsigned p,int*v){if(p==0x8b8d)queries++;real_get(p,v);}
static void*scope_resolve(const char*n){void*p=count_resolve(n);if(!strcmp(n,"glUseProgram")){memcpy(&real_use,&p,sizeof p);void(*f)(unsigned)=counted_use;memcpy(&p,&f,sizeof p);}else if(!strcmp(n,"glBindBufferBase")){memcpy(&real_bind,&p,sizeof p);void(*f)(unsigned,unsigned,unsigned)=counted_bind;memcpy(&p,&f,sizeof p);}else if(!strcmp(n,"glGetIntegerv")){memcpy(&real_get,&p,sizeof p);void(*f)(unsigned,int*)=counted_get;memcpy(&p,&f,sizeof p);}return p;}
static void scope_scene(int style){
 tagged_run(16,style,2,0);
 /* Cross explicit state boundaries between runs; mix textured draws with fill,
  * copy, mask and CPU upload. */
 g0(0x02003060);g0(xy(0,0));g0(xy(16,8));
 g0(0xa0000000);g0(xy(20,8));g0(xy(2,2));g0(0x7fff3abc);g0(0x80011234);
 g0(0x80000000);g0(xy(20,8));g0(xy(30,8));g0(xy(2,2));
 tagged_run(8,style,1,0);
}
int main(void){
 h=calloc(1,sizeof*h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R110 DMA scope",0,0,960,720,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 setenv("HYBRID_GL_TILE_BATCH","0",1);
 for(int color=0;color<2;color++)for(int style=0;style<4;style++){
  glp_stop();setup(options(style,color),960,720);scope_scene(style);snapshot(expected_frame,960,720);memcpy(expected_vram,h->vram,sizeof expected_vram);
  uint64_t old_use=0,old_bind=0,old_queries=0;
  for(int scoped=0;scoped<2;scoped++){
   setenv("HYBRID_GL_DMA_SCOPE",scoped?"1":"0",1);assert(glp_start(scope_resolve,current));glr_enable(1);setup(options(style,color),960,720);assert(glr_active());
   int before=-1,after=-2;real_get(0x8b8d,&before);uint64_t rd=reads;use_calls=bind_calls=queries=0;scope_scene(style);real_get(0x8b8d,&after);assert(before==after);assert(reads==rd);
   uint64_t u=use_calls,b=bind_calls,q=queries,draws,runs,switches;glr_scope_stats(&draws,&runs,&switches);
   assert(gpu_window_present(h,960,720));assert(reads==rd);snapshot(actual_frame,960,720);assert(!memcmp(expected_frame,actual_frame,sizeof actual_frame));assert(!memcmp(expected_vram,h->vram,sizeof expected_vram));
   if(!scoped){old_use=u;old_bind=b;old_queries=q;assert(!draws&&!runs);}else{assert(draws>0&&runs<=draws&&switches<=draws);assert(u<=old_use&&b<=old_bind&&q<=old_queries);if(style!=3){assert(runs<draws&&u<old_use&&b<old_bind&&q<old_queries);}}
   printf("color=%d style=%d scoped=%d use=%"PRIu64" binds=%"PRIu64" queries=%"PRIu64" draws=%"PRIu64" runs=%"PRIu64" switches=%"PRIu64" exact=1\n",color,style,scoped,u,b,q,draws,runs,switches);fflush(stdout);glp_stop();
  }
 }
 puts("PASS 16 scoped/unscoped comparisons; exact VRAM and display, zero routine readbacks, original program restored");gpu_window_release(h);gpu_color_release(h);free(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);return 0;
}

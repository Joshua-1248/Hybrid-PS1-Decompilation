/* Large paired draws via the original DMA path. Test compact dispatch and uniform reuse. */
#define R149_TEST_EMBEDDED
/* R158-Claude-GL01: this test characterises the per-triangle paired route
 * (tile-plan cache, uniform reuse/deltas). It pins that route explicitly;
 * the default ordered paired batch is covered by test_r159_pair_batch. */
#include "test_r149_rapid_effects.c"
#undef R149_TEST_EMBEDDED
#ifdef R154_REFERENCE
static const int reference=1;
static void baseline_stats(uint64_t*h,uint64_t*m){*h=*m=0;}
#define glr_tile_plan_stats baseline_stats
#else
static const int reference=0;
#endif
static uint64_t groups,dispatches,large_uploads,large_words;
static void(*real_dispatch)(unsigned,unsigned,unsigned);
static void(*real_uniform)(int,int,const int*);
static void(*real_uniform4)(int,int,const int*);
static void wrap_uniform4(int loc,int count,const int*v){large_uploads++;large_words+=count*4;real_uniform4(loc,count,v);}
static void wrap_dispatch(unsigned x,unsigned y,unsigned z){dispatches++;groups+=(uint64_t)x*y*z;real_dispatch(x,y,z);}
static void wrap_uniform(int loc,int count,const int*v){if(count>49){large_uploads++;large_words+=count;}real_uniform(loc,count,v);}
static void *resolve153(const char*n){void*p=effect_resolve(n);
 if(!strcmp(n,"glDispatchCompute")){memcpy(&real_dispatch,&p,sizeof p);__typeof__(&wrap_dispatch) f=&wrap_dispatch;memcpy(&p,&f,sizeof p);}
 if(!strcmp(n,"glUniform1iv")){memcpy(&real_uniform,&p,sizeof p);__typeof__(&wrap_uniform) f=&wrap_uniform;memcpy(&p,&f,sizeof p);}
 if(!strcmp(n,"glUniform4iv")){memcpy(&real_uniform4,&p,sizeof p);__typeof__(&wrap_uniform4) f=&wrap_uniform4;memcpy(&p,&f,sizeof p);}return p;}
static void draw(int x,int y,int w,int hgt){unsigned tp=26u|(2u<<7)|(1u<<5);n=0;word(0xe1000200|tp);word(0xe2000000);word(0xe6000000);
 word(0x2680a0c0);word(xy(x,y));word(0);word(xy(x+w,y));word(127|(tp<<16));word(xy(x,y+hgt));word(127<<8);send(1,0);}
int main(void){
 h=calloc(1,sizeof*h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R154 dense tiles",0,0,960,720,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 uint64_t refg=0;const int ww=960,hh=1920;size_t bytes=(size_t)ww*hh*4;uint32_t *ref=malloc(bytes),*out=malloc(bytes);assert(ref&&out);
 for(int pass=0;pass<3;pass++){
  glp_stop();if(pass)unsetenv("HYBRID_GL_COMPACT_TILES");else setenv("HYBRID_GL_COMPACT_TILES","0",1);if(pass==2)setenv("HYBRID_GL_UNIFORM_CACHE","0",1);else unsetenv("HYBRID_GL_UNIFORM_CACHE");
  assert(glp_start(resolve153,current));glr_enable(1);glr_pair_batch_enable(0);effect_setup(1,0);gpu_window_prepare(h,ww,hh);assert(glr_active());g0(0xe3000000);g0(0xe407ffff);
  draw(0,0,320,400);gpu_native_sync(h);g0(0x02000000);g0(xy(0,0));g0(xy(320,240));
  groups=dispatches=large_uploads=large_words=0;uint64_t hits0,miss0,hits1,miss1;glr_tile_plan_stats(&hits0,&miss0);uint64_t p=glr_native_paired();draw(0,0,320,400);draw(0,0,320,400);draw(0,0,320,400);uint64_t g=groups,d=dispatches,u=large_uploads,words=large_words,pairs=glr_native_paired()-p;
  glr_tile_plan_stats(&hits1,&miss1);gpu_native_sync(h);snapshot(out,ww,hh);assert(pairs==3);
  if(!pass){refg=g;memcpy(ref,out,bytes);memcpy(expected_vram,h->vram,sizeof expected_vram);}else{assert(!memcmp(ref,out,bytes)&&!memcmp(expected_vram,h->vram,sizeof expected_vram));if(!reference)assert(g<refg);}
  printf("pass=%d pairs=%"PRIu64" dispatches=%"PRIu64" groups=%"PRIu64" large_uploads=%"PRIu64" words=%"PRIu64" frame=%016"PRIx64" vram=%016"PRIx64"\n",pass,pairs,d,g,u,words,hash(out,bytes),hash(h->vram,sizeof h->vram));fflush(stdout);
  if(pass&&!reference){assert(hits1-hits0==6&&miss1==miss0);printf("plan_cache_hits=%"PRIu64" plan_cache_misses=%"PRIu64"\n",hits1-hits0,miss1-miss0);}if(!reference){if(pass==1)assert(u==0);if(pass==2)assert(u==(getenv("HYBRID_GL_TILE_STORAGE")&&strcmp(getenv("HYBRID_GL_TILE_STORAGE"),"0")?0:3));}
 }
 puts(reference?"R153 baseline exact large paired output":"PASS large paired draw exact output and tile uniform reuse");
 /* Compare the optional singleton queue routes against the compact-disabled
  * direct path. Large then small then large catches stale tile_meta. */
 for(int pass=0;pass<3;pass++){
  glp_stop();unsetenv("HYBRID_GL_UNIFORM_CACHE");unsetenv("HYBRID_GL_TILE_BATCH");unsetenv("HYBRID_GL_RECT_BATCH");
  if(!pass)setenv("HYBRID_GL_COMPACT_TILES","0",1);else{unsetenv("HYBRID_GL_COMPACT_TILES");setenv(pass==1?"HYBRID_GL_TILE_BATCH":"HYBRID_GL_RECT_BATCH","1",1);}
  assert(glp_start(resolve153,current));glr_enable(1);glr_pair_batch_enable(0);effect_setup(1,0);gpu_window_prepare(h,ww,hh);assert(glr_active());g0(0xe3000000);g0(0xe407ffff);
  draw(0,0,320,400);gpu_native_sync(h);g0(0x02000000);g0(xy(0,0));g0(xy(320,240));
  groups=dispatches=large_uploads=large_words=0;draw(0,0,320,400);gpu_native_sync(h);draw(5,6,12,9);gpu_native_sync(h);draw(0,0,320,400);gpu_native_sync(h);snapshot(out,ww,hh);
  if(!pass){memcpy(ref,out,bytes);memcpy(expected_vram,h->vram,sizeof expected_vram);}else{assert(!memcmp(ref,out,bytes)&&!memcmp(expected_vram,h->vram,sizeof expected_vram));}
  printf("singleton mode=%d groups=%"PRIu64" uploads=%"PRIu64" frame=%016"PRIx64" vram=%016"PRIx64"\n",pass,groups,large_uploads,hash(out,bytes),hash(h->vram,sizeof h->vram));fflush(stdout);
 }
 puts("PASS alternating large/small singleton queue parity");glp_stop();gpu_window_release(h);gpu_color_release(h);free(h);free(ref);free(out);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);return 0;
}

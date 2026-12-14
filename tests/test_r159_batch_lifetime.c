/* R159: same-context surface recreation and deferred paired dispatch failure. */
#define R159_TEST_EMBEDDED
#include "test_r159_pair_batch.c"
#undef R159_TEST_EMBEDDED
static unsigned (*real_error)(void);
static int (*real_location)(unsigned,const char*);
static void (*real_compute)(unsigned,unsigned,unsigned);
static int arm, injected, pending_error;
static unsigned error_hook(void){if(pending_error){pending_error=0;return 0x0502;}return real_error();}
static void compute_hook(unsigned x,unsigned y,unsigned z){
 int prog=0;real_get(0x8b8d,&prog);
 if(arm&&real_location((unsigned)prog,"pb_count")>=0){arm=0;injected++;pending_error=1;return;}
 real_compute(x,y,z);
}
static void *fault_resolve(const char*nm){void*p=effect_resolve(nm);
 if(!strcmp(nm,"glGetError")){memcpy(&real_error,&p,sizeof p);__typeof__(&error_hook) f=&error_hook;memcpy(&p,&f,sizeof p);}
 else if(!strcmp(nm,"glGetUniformLocation")){memcpy(&real_location,&p,sizeof p);}
 else if(!strcmp(nm,"glDispatchCompute")){memcpy(&real_compute,&p,sizeof p);__typeof__(&compute_hook) f=&compute_hook;memcpy(&p,&f,sizeof p);}return p;
}
int main(void){
 h=calloc(1,sizeof*h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,nm,a) *(void**)(&p_##nm)=dlsym(lib,#nm);assert(p_##nm);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R159 batch lifetime",0,0,960,720,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 const int sizes[][3]={{320,240,1},{960,720,1},{640,480,1},{960,720,0},{960,720,1},{320,240,1}};
 uint64_t expected[6],vram[6];
 for(unsigned i=0;i<6;i++){int sw=sizes[i][0],sh=sizes[i][1];rapid_setup(sizes[i][2],0,0);gpu_window_prepare(h,sw,sh);pb_scene(0,1,0,3);gpu_native_sync(h);expected[i]=snapshot(ref_frame,sw,sh);vram[i]=hash(h->vram,sizeof h->vram);}
 assert(glp_start(fault_resolve,current));glr_enable(1);
 for(unsigned i=0;i<6;i++){int sw=sizes[i][0],sh=sizes[i][1];rapid_setup(sizes[i][2],0,0);gpu_window_prepare(h,sw,sh);assert(glr_active());uint64_t b,t;glr_pair_batch_stats(&b,&t);pb_scene(0,1,0,3);gpu_native_sync(h);assert(snapshot(actual_frame,sw,sh)==expected[i]);assert(hash(h->vram,sizeof h->vram)==vram[i]);uint64_t bb,tt;glr_pair_batch_stats(&bb,&tt);if(sizes[i][2])assert(bb>b&&tt>t);printf("PASS resize %dx%d color=%d batches=%"PRIu64"\n",sw,sh,sizes[i][2],bb-b);fflush(stdout);}
 glp_stop();rapid_setup(1,0,0);pb_scene(0,1,0,3);gpu_native_sync(h);memcpy(ref_vram,h->vram,sizeof ref_vram);
 assert(glp_start(fault_resolve,current));glr_enable(1);rapid_setup(1,0,0);arm=1;pb_scene(0,1,0,3);assert(injected==1&&!arm);assert(glr_pair_faulted());gpu_native_sync(h);assert(!memcmp(ref_vram,h->vram,sizeof ref_vram));assert(!glr_sync_cpu());uint64_t replay;glr_native_run_stats(NULL,NULL,NULL,&replay);assert(replay);assert(!gpu_window_present(h,960,720));gpu_window_prepare(h,960,720);assert(!glr_pair_faulted());puts("PASS failed deferred batch: exact native replay, rejected enhanced output and surface recreation");
 glp_stop();gpu_window_release(h);gpu_color_release(h);free(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);return 0;
}

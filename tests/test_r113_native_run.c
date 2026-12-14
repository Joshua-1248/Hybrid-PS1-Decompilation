/* Original regression fixtures; no third-party material. */
#define R106_TEST_EMBEDDED
#include "test_r106_corrected_batch.c"
#undef R106_TEST_EMBEDDED
#include "gl_surface.h"
#include "gpu_window.h"
static int fault;
static void fault_read(unsigned t,ptrdiff_t o,ptrdiff_t n,void*p){counted_read(t,o,n,p);if(fault){assert(n>=8);((uint32_t*)p)[0]=0x10000;fault=0;}}
static void*resolve_fault(const char*n){void*p=count_resolve(n);if(!strcmp(n,"glGetBufferSubData")){void(*f)(unsigned,ptrdiff_t,ptrdiff_t,void*)=fault_read;memcpy(&p,&f,sizeof p);}return p;}
static uint32_t native_ref[640*480],native_actual[640*480];
static void native_compare(void){int w,ht;gpu_frame(h,native_actual,&w,&ht);assert(!memcmp(native_ref,native_actual,(size_t)w*ht*4));}
static void native_scene(int style,int var){tagged_run(12,style,var,0);tagged_run(5,style,2,0);}
int main(void){
 h=calloc(1,sizeof*h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R113 native runs",0,0,960,720,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 int cases=0;uint64_t total=0;
 for(int style=0;style<4;style++)for(int cracks=0;cracks<2;cracks++)for(int var=0;var<3;var++){
  unsigned opts=options(style,1)|(cracks?PC_GEOMETRY_CRACK_FIX:0);glp_stop();setup(opts,960,720);native_scene(style,var);snapshot(expected_frame,960,720);memcpy(expected_vram,h->vram,sizeof expected_vram);int x,y;gpu_frame(h,native_ref,&x,&y);
  for(int mode=1;mode<=2;mode++){
   setenv("HYBRID_GL_NATIVE_RUN",mode==1?"1":"2",1);assert(glp_start(count_resolve,current));glr_enable(1);setup(opts,960,720);assert(glr_active());uint64_t before=reads;native_scene(style,var);assert(gpu_window_present(h,960,720));
   uint64_t t,runs,b,replays;glr_native_run_stats(&t,&runs,&b,&replays);assert(t==17&&!replays);if(mode==2)assert(reads==before);gpu_native_sync(h);
   glr_native_run_stats(&t,&runs,&b,&replays);assert(runs==(mode==1?2:1));assert(!memcmp(expected_vram,h->vram,sizeof expected_vram));native_compare();snapshot(actual_frame,960,720);assert(!memcmp(expected_frame,actual_frame,sizeof actual_frame));
   printf("style=%d cracks=%d var=%d mode=%d native_tri=%"PRIu64" runs=%"PRIu64" bytes=%"PRIu64" exact=1\n",style,cracks,var,mode,t,runs,b);total+=t;cases++;glp_stop();
  }
 }
 /* Force a malformed native output, before any native bytes can commit. */
 glp_stop();setup(options(2,1),960,720);native_scene(2,2);snapshot(expected_frame,960,720);memcpy(expected_vram,h->vram,sizeof expected_vram);int x,y;gpu_frame(h,native_ref,&x,&y);
 assert(glp_start(resolve_fault,current));glr_enable(1);setup(options(2,1),960,720);native_scene(2,2);fault=1;gpu_native_sync(h);uint64_t t,runs,b,replays;glr_native_run_stats(&t,&runs,&b,&replays);assert(!fault&&replays==1&&!memcmp(expected_vram,h->vram,sizeof expected_vram));native_compare();snapshot(actual_frame,960,720);assert(!memcmp(expected_frame,actual_frame,sizeof actual_frame));puts("malformed native gather: ordered CPU replay PASS");glp_stop();
 /* Saving while native pixels are pending must materialize them BEFORE H
  * is serialized, not merely the enhanced state later in qs_gpu. */
 assert(glp_start(count_resolve,current));glr_enable(1);setup(options(2,1),960,720);native_scene(2,2);char save[256],msg[256];snprintf(save,sizeof save,"/tmp/hybrid-r113-%ld.hqs",(long)getpid());assert(quicksave_write(h,save,msg,sizeof msg));assert(!memcmp(expected_vram,h->vram,sizeof expected_vram));tagged_run(3,0,1,0);assert(quicksave_load(h,save,msg,sizeof msg));gpu_window_prepare(h,960,720);assert(!memcmp(expected_vram,h->vram,sizeof expected_vram));native_compare();snapshot(actual_frame,960,720);assert(!memcmp(expected_frame,actual_frame,sizeof actual_frame));unlink(save);puts("native deferred quicksave/load PASS");
 /* Explicit guest reads and renderer shutdown must see completed writes. */
 setup(options(2,1),960,720);native_scene(2,2);g0(0xc0000000);g0(xy(20,20));g0(xy(1,1));uint32_t word=0;assert(gpu_read_port(h,0x1f801810,&word));assert((word&0xffff)==expected_vram[20*1024+20]);assert(!memcmp(expected_vram,h->vram,sizeof expected_vram));puts("guest native VRAM read PASS");
 gpu_native_sync(h);glp_stop();snapshot(actual_frame,960,720);assert(!memcmp(expected_frame,actual_frame,sizeof actual_frame));puts("native synchronized renderer shutdown PASS");assert(glp_start(count_resolve,current));glr_enable(1);
 /* Clear fully covers the pending draw; should discard without readback. */
 setup(options(2,1),960,720);tagged_run(12,2,2,0);uint64_t before=reads;g0(0x02000000);g0(xy(0,0));g0(xy(320,240));assert(reads==before);gpu_native_sync(h);assert(reads==before);puts("complete native fill supersedes pending triangle writes PASS");
 glp_stop();gpu_window_release(h);gpu_color_release(h);free(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);printf("PASS %d native run comparisons, %"PRIu64" triangles, fault replay and explicit boundaries\n",cases,total);return 0;
}

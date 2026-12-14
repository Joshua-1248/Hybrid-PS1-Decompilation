/* R115: bounded native transaction capacity and contiguous band uploads.
 * Original project fixtures, independently authored. */
#define R106_TEST_EMBEDDED
#include "test_r106_corrected_batch.c"
#undef R106_TEST_EMBEDDED
#include "gl_surface.h"
static void many(unsigned count){
 for(unsigned i=0;i<count;i++){
  word(0x68000000u|((i*0x34567u)&0xffffffu));word(xy(8+i%80,8+(i/80)%60));
  if(n==256||i+1==count)send(1,0);
 }
}
int main(void){
 h=calloc(1,sizeof*h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R115 native capacity",0,0,960,720,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 setenv("HYBRID_GL_NATIVE_RUN","2",1);setenv("HYBRID_GL_NATIVE_2D","1",1);
 for(int k=0;k<3;k++){
  unsigned count=k==2?8200:4352,limit=k==0?4096:8192;
  glp_stop();setup(options(2,1),960,720);many(count);snapshot(expected_frame,960,720);memcpy(expected_vram,h->vram,sizeof expected_vram);
  setenv("HYBRID_GL_NATIVE_SHORT_RUN",k==0?"1":"0",1);assert(glp_start(count_resolve,current));glr_enable(1);setup(options(2,1),960,720);uint64_t before=reads;
  many(count);assert(glr_native_run_blits()==count);assert(reads-before==(count-1)/limit);assert(gpu_window_present(h,960,720));assert(reads-before==(count-1)/limit);
  gpu_native_sync(h);assert(reads-before==(count-1)/limit+1);uint64_t native_reads=reads-before;assert(!memcmp(expected_vram,h->vram,sizeof expected_vram));snapshot(actual_frame,960,720);assert(!memcmp(expected_frame,actual_frame,sizeof actual_frame));
  uint64_t c,b;glr_native_upload_stats(&c,&b);printf("PASS count=%u cap=%u syncs=%"PRIu64" native_upload_calls=%"PRIu64" bytes=%"PRIu64" exact=1\n",count,limit,native_reads,c,b);
 }
 glp_stop();gpu_window_release(h);gpu_color_release(h);free(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);return 0;
}

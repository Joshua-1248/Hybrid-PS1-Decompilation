#define _POSIX_C_SOURCE 200809L
/* R159: repeatedly render authenticated retail model packets at normal and
 * maximized viewport sizes in the same context, including both display pages.
 * Compare compact/ordered rendering against the conservative dispatch route. */
#define R87_CULL_FIXTURE
#include "test_r87_model_near.c"
#include "gl_primitives.h"
#include "gl_surface.h"
#define main r159_sdl_embedded_main
#include "test_renderer_sdl.c"
#undef main
static const int sizes[][2]={{640,480},{1168,876},{1168,876},{1168,876},{960,720},{1168,876},{1168,876},{640,480}};
static uint32_t *frames[8];static uint16_t *natives[8];
static void model(int micro,int page,int x,int z,int kind){
 int xyz[6][3];for(int i=0;i<6;i++){xyz[i][0]=x+(i&1?1:-1)*z/10;xyz[i][1]=(i&2?1:-1)*z/4;xyz[i][2]=z;}
 project_points(micro,xyz);face(micro,kind);draw();
}
int main(void){h=calloc(1,sizeof*h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
#define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
#undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*win=p_SDL_CreateWindow("R159 model resize",0,0,1648,876,SDL_WINDOW_RESIZABLE);assert(win);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(win,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 for(int full=0;full<2;full++)for(int fast=0;fast<2;fast++){
  if(fast)unsetenv("HYBRID_GL_COMPACT_TILES");else setenv("HYBRID_GL_COMPACT_TILES","0",1);
  assert(glp_start(p_SDL_GL_GetProcAddress,current));glr_enable(1);glr_pair_batch_enable(fast);
  uint64_t batch_before,batch_after;glr_pair_batch_stats(&batch_before,NULL);
  pc_true_3d=pc_full_vertical_look=full;setup(PC_WINDOW_3D|PC_TRUE_COLOR|PC_MICRO_OPT,0x03e0);
  for(int i=0;i<8;i++){
   int sw=sizes[i][0],sh=sizes[i][1],page=(i&1)*256;size_t bytes=(size_t)sw*sh*4;uint32_t*f=malloc(bytes);assert(f);
   gpu_window_prepare(h,sw,sh);assert(glr_active());
   h->vblanks=10+i;g1(0x05000000|(page<<10));g0(0xe3000000|(page<<10));g0(0xe4000000|((page+239)<<10)|319);g0(0xe5000000|(page<<11));
   g0(0x02002040);g0(xy(0,page));g0(xy(320,240));
   for(int j=0;j<4;j++)model(1,page,((j*2-3)*36),256,7);
   gpu_native_sync(h);int fw,fh;assert(gpu_window_frame(h,f,&fw,&fh)&&fw==sw&&fh==sh);
   unsigned visible=0;for(int j=0;j<4;j++){int x=160+((j*2-3)*36);uint32_t pixel=f[(size_t)(sh/2)*sw+(size_t)x*sw/320];visible+=((pixel&0xffffffu)!=0x402000u);}
   printf("mode=%d optimized=%d frame=%d page=%d size=%dx%d visible=%u\n",full,fast,i,page,sw,sh,visible);fflush(stdout);assert(visible==4);
   if(!fast){frames[i]=f;natives[i]=malloc(sizeof h->vram);assert(natives[i]);memcpy(natives[i],h->vram,sizeof h->vram);}
   else{assert(!memcmp(frames[i],f,bytes));assert(!memcmp(natives[i],h->vram,sizeof h->vram));free(frames[i]);free(natives[i]);free(f);}
  }
  glr_pair_batch_stats(&batch_after,NULL);printf("mode=%d optimized=%d paired batches=%llu\n",full,fast,(unsigned long long)(batch_after-batch_before));
  if(!full&&fast)assert(batch_after>batch_before);
  gpu_window_release(h);gpu_color_release(h);glp_stop();
 }
 puts("PASS 16 repeated normal/maximized model frame comparisons, both display pages");free(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(win);p_SDL_Quit();dlclose(lib);return 0;
}

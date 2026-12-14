/* Production DMA2 -> GL model path, using the original model face writers.
 * Mesa software GL is permitted in this test only, not the production detector. */
#define R87_CULL_FIXTURE
#include "test_r87_model_near.c"
#define main renderer_fixture_main
#include "test_renderer_sdl.c"
#undef main
#include "gl_primitives.h"
#include <inttypes.h>
static void render(unsigned flags,unsigned j,int micro){
 setup(PC_GEOMETRY_CRACK_FIX|flags|(micro?PC_MICRO_OPT:0),fixture_tex);
 g0(0xe4000000|(239u<<10)|319u);g0(0x60ffffff);g0(0);g0(xy(320,240));
 const int xyz[6][3]={{-240,-180,512},{240,-180,512},{-240,180,512},{240,180,512},{0,0,512},{0,0,512}};
 project_points(micro,xyz);face(micro,j);assert(pc_vertex_read(h,packet,readmem(h,packet,4)).invz==PC_GEOMETRY_MODEL_LINK);draw();
}
int main(void){
 h=calloc(1,sizeof*h);out=malloc(640*480*4);assert(h&&out);
 void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);
 assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*win=p_SDL_CreateWindow("R104 model GL test",0,0,64,48,SDL_WINDOW_RESIZABLE);assert(win);
 SDL_Renderer*renderer=NULL;for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){renderer=p_SDL_CreateRenderer(win,i,SDL_RENDERER_ACCELERATED);break;}}
 assert(renderer);unsigned tests=0;uint64_t commits[3]={0},checks[3]={0};
 for(unsigned mode=0;mode<3;mode++){
  unsigned flags=mode?PC_WINDOW_3D|PC_TRUE_COLOR:0;if(mode==2)flags|=PC_NO_WARP|PC_NO_AFFINE;
  /* Preserve driver context while resetting compute per mode; each draw is
   * repeated after first-use parity checks so actual commits are required. */
  uint16_t*all=malloc(16*sizeof h->vram);uint32_t*frames=mode?malloc(16*640*480*4):NULL;assert(all&&(!mode||frames));
  for(unsigned j=0;j<8;j++)for(int micro=0;micro<2;micro++){
   unsigned k=j*2+micro;render(flags,j,micro);memcpy(all+k*1024*512,h->vram,sizeof h->vram);if(mode){assert(gpu_window_frame(h,frames+k*640*480,&width,&height)&&width==640&&height==480);}
  }
  assert(glp_start(p_SDL_GL_GetProcAddress,current));
  for(unsigned rep=0;rep<3;rep++)for(unsigned j=0;j<8;j++)for(int micro=0;micro<2;micro++){
   unsigned k=j*2+micro;render(flags,j,micro);assert(!memcmp(all+k*1024*512,h->vram,sizeof h->vram));if(mode){assert(gpu_window_frame(h,out,&width,&height));assert(!memcmp(frames+k*640*480,out,640*480*4));}tests++;
  }
  uint64_t fail,bytes;if(mode)glh_stats(&commits[mode],&checks[mode],&fail,&bytes);else glp_stats(&commits[mode],&checks[mode],&fail);
  printf("mode=%u commits=%"PRIu64" checks=%"PRIu64" failures=%"PRIu64"\n",mode,commits[mode],checks[mode],fail);assert(!fail&&commits[mode]>0);glp_stop();free(all);free(frames);
 }
 printf("%u actual model DMA2 software-vs-GL pixel comparisons PASS\n",tests);gpu_window_release(h);gpu_color_release(h);free(out);free(h);p_SDL_DestroyRenderer(renderer);p_SDL_DestroyWindow(win);p_SDL_Quit();dlclose(lib);return 0;
}

/* Compare complete enhanced and native surfaces through the retail ECD
 * writer at the same off-axis, close and pole positions as R143. */
#define R52_QUAD_EMBEDDED 1
#include "test_r52_quad_schedule.c"
#undef R52_QUAD_EMBEDDED
#define R143_TEST_EMBEDDED
#include "test_r143_billboard.c"
#undef R143_TEST_EMBEDDED
#include "gl_surface.h"
int main(int argc,char **argv){assert(argc==2);h=calloc(1,sizeof*h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
#define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
#undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R143 sprites",0,0,640,480,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 const int scene[][5]={{40,60,150,2048,3547},{20,120,24,3547,2048},{-20,-120,24,-3547,2048},{10,0,4,0,4096},{0,120,0,4096,0},{0,-120,0,-4096,0},{0,0,-120,0,4096}};
 enhanced=1;unsigned total=0,drawn=0;
 for(dispatch_entity=0;dispatch_entity<3;dispatch_entity++){
 for(unsigned i=0;i<sizeof scene/sizeof *scene;i++)for(int flip=0;flip<2;flip++){
  const int *a=scene[i];double q[4][3];unsigned cp,gp;
  gpu_window_release(h);gpu_color_release(h);glp_stop();fixture(argv[1],a[0],a[1],a[2],a[3],a[4],flip,1,1,q,&cp);snapshot(expected_frame,640,480);memcpy(expected_vram,h->vram,sizeof expected_vram);
  gpu_window_release(h);gpu_color_release(h);assert(glp_start(count_resolve,current));glr_enable(1);fixture(argv[1],a[0],a[1],a[2],a[3],a[4],flip,1,1,q,&gp);snapshot(actual_frame,640,480);
  unsigned mismatches=0;for(unsigned j=0;j<640*480;j++)mismatches+=expected_frame[j]!=actual_frame[j];
  printf("scene %u mirror=%d native pixels CPU=%u GL=%u enhanced mismatches=%u depth draws=%"PRIu64"\n",i,flip,cp,gp,mismatches,glr_depth_draws());fflush(stdout);
  assert(!memcmp(expected_vram,h->vram,sizeof expected_vram));assert(!mismatches);if(gp){assert(glr_depth_draws());drawn++;}total++;
 }
 }
 printf("R144 %u full surface CPU/OpenGL comparisons (direct and ECD dispatcher) PASS (%u visible)\n",total,drawn);gpu_window_release(h);gpu_color_release(h);glp_stop();free(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);return 0;
}

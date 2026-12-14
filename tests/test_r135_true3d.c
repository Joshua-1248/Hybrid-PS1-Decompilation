/* R135: actual linked GP0 geometry with authenticated source tags, not a
 * mock depth rasterizer. Compare displayed pixels and native VRAM. */
#define R106_TEST_EMBEDDED
#include "test_r106_corrected_batch.c"
#undef R106_TEST_EMBEDDED
#include "gl_surface.h"
#include "geometry_projection.h"
static void flat_node(unsigned a,unsigned next,unsigned color,const double z[3],int tagged,int semi){
 const int x[]={20,200,20},y[]={20,20,200};
 h->at=tagged?0x8002b528u:0;writemem(h,a,0x04000000u|next,4);h->at=0;
 writemem(h,a+4,(semi?0x22000000u:0x20000000u)|color,4);
 for(int i=0;i<3;i++){uint32_t raw=xy(x[i],y[i]);h->gte_data[12+i]=raw;h->pc_sxy[i]=(PCVertex){x[i],y[i],z[i],raw};if(tagged)pc_store_sxy(h,a+8+4*i,12+i);else writemem(h,a+8+4*i,raw,4);}
}
static void run_nodes(unsigned a){writemem(h,0x1f8010f0,0x800,4);g1(0x04000002);writemem(h,0x1f8010a0,a,4);writemem(h,0x1f8010a8,0x01000401,4);assert(!h->stopped);gpu_native_sync(h);}
static unsigned sample(int x,int y){return actual_frame[(3*y+1)*960+3*x+1]&0xffffff;}
static void scene3d(int enabled,int reverse,int split,int partial){
 pc_true_3d=enabled;setup(PC_TRUE_COLOR,960,720);g0(0xe6000000);g0(0x02000000);g0(xy(0,0));g0(xy(320,240));
 const double a[]={.75,.125,.75},b[]={.375,.375,.375};unsigned p=0x160000,q=p+64;
 flat_node(p,split?0xffffff:q,reverse?0xff0000:0x0000ff,reverse?b:a,1,0);
 flat_node(q,0xffffff,reverse?0x0000ff:0xff0000,reverse?a:b,!partial,0);
 run_nodes(p);if(split)run_nodes(q);snapshot(actual_frame,960,720);
}
#ifndef R160_DEPTH_EMBEDDED
int main(void){h=calloc(1,sizeof*h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
#define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
#undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R135 True 3D",0,0,960,720,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 assert(glp_start(count_resolve,current));glr_enable(1);
 for(int reverse=0;reverse<2;reverse++){
  scene3d(0,reverse,0,0);memcpy(expected_vram,h->vram,sizeof expected_vram);assert(sample(40,40)==(reverse?0xff0000:0x0000ff));
  scene3d(1,reverse,0,0);printf("reverse=%d depth=%"PRIu64" left=%06x right=%06x native_exact=%d\n",reverse,glr_depth_draws(),sample(40,40),sample(170,30),!memcmp(expected_vram,h->vram,sizeof expected_vram));fflush(stdout);
  assert(glr_depth_draws()==2&&sample(40,40)==0xff0000&&sample(170,30)==0x0000ff);assert(!memcmp(expected_vram,h->vram,sizeof expected_vram));
 }
 scene3d(1,0,1,0);assert(sample(40,40)==0x0000ff);puts("DMA boundary resets visibility PASS");
 scene3d(1,0,0,1);assert(sample(40,40)==0x0000ff&&glr_depth_draws()==1);puts("untagged overlay retains original ordering PASS");
 pc_true_3d=0;gpu_window_release(h);gpu_color_release(h);glp_stop();free(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);return 0;}
#endif

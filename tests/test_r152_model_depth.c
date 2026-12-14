/* R152: exercise the original model writers, then append a more distant
 * authenticated polygon to the same OT list. Changing which projection
 * route is used must not change opaque texel occlusion. */
#define R87_CULL_FIXTURE
#include "test_r87_model_near.c"
#include "gl_primitives.h"
#include "gl_surface.h"
#define main r152_embedded_sdl_main
#include "test_renderer_sdl.c"
#undef main
static unsigned scene(int depth,int kind,int full,int behind,uint16_t tex,int micro){
 pc_true_3d=full;pc_full_vertical_look=full;fixture_tex=tex;
 prepare(0,micro);int xyz[6][3];
 for(int i=0;i<6;i++){xyz[i][0]=(i&1?1:-1)*depth/8;xyz[i][1]=(i&2?1:-1)*depth/8;xyz[i][2]=depth;}
 project_points(micro,xyz);face(micro,kind);
 unsigned cmd=readmem(h,packet+4,4);assert((cmd>>24)&4);assert((cmd>>24)&2);
 if(behind){
  const uint32_t next=0x80168000;
  uint32_t header=(readmem(h,packet,4)&0xff000000u)|(next&0xffffffu);w(packet,header);pc_model_packet_header(h,packet,header);
  h->at=0x8002b528;w(next,0x04ffffff);h->at=0;w(next+4,0x200000ff);
  int xs[]={100,220,100},ys[]={60,60,180};
  for(int i=0;i<3;i++){uint32_t raw=xy(xs[i],ys[i]);h->gte_data[12+i]=raw;h->pc_sxy[i]=(PCVertex){xs[i],ys[i],1.0/2048,raw};pc_store_sxy(h,next+8+4*i,12+i);}
 }
 uint64_t prior=glr_depth_draws();draw();gpu_native_sync(h);assert(gpu_window_frame(h,out,&width,&height));
 unsigned value=out[220*640+300]&0xffffff;
 printf("depth=%d kind=%d full=%d behind=%d texture=%04x micro=%d draws=%llu color=%06x native=%04x\n",depth,kind,full,behind,tex,micro,(unsigned long long)(glr_depth_draws()-prior),value,h->vram[110*1024+150]);fflush(stdout);
 if(behind)assert(h->vram[110*1024+150]==0x001f);
 return value;
}
int main(void){h=calloc(1,sizeof*h);out=malloc(640*480*4);assert(h&&out);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
#define LOAD152(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD152)
#undef LOAD152
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R152 model depth",0,0,640,480,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);assert(glp_start(p_SDL_GL_GetProcAddress,current));glr_enable(1);
 for(int micro=0;micro<2;micro++)for(int k=6;k<8;k++)for(int d=64;d<=512;d*=2){
  unsigned front=scene(d,k,1,0,0x03e0,micro);assert(front!=0xffffff&&front!=0xff0000);
  unsigned overlap=scene(d,k,1,1,0x03e0,micro);
  assert(overlap==front);
  assert(scene(d,k,1,1,0,micro)==0xff0000);
  assert(scene(d,k,1,1,0x83e0,micro)==0xff0000);
  if(d>=256)assert(scene(d,k,0,1,0x03e0,micro)==0xff0000);
 }
 puts("R152 original GT3/GT4 model depth transition PASS");pc_true_3d=pc_full_vertical_look=0;gpu_window_release(h);gpu_color_release(h);glp_stop();free(out);free(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);return 0;}

/* Independent host-side test, using the project's existing GP0 fixtures. */
#define R106_TEST_EMBEDDED
#include "test_r106_corrected_batch.c"
#undef R106_TEST_EMBEDDED
#include "raster_audit.h"
int main(void){
 h=calloc(1,sizeof*h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R107 native mirror",0,0,64,48,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 uint64_t batchtotal=0,triangle_total=0,loops[2]={0},readtotal[2]={0};double time[2]={0};
 for(int c=0;c<3;c++)for(int kind=0;kind<9;kind++){
  unsigned opts=c==1?PC_TRUE_COLOR:c==2?PC_NO_WARP|PC_NO_AFFINE:0;
  setup(opts,960,720);for(int j=0;j<3;j++)scene(j,0);if(c==2)tagged_run(12,2,0,0);else scene(4,kind);
  snapshot(expected_frame,960,720);memcpy(expected_vram,h->vram,sizeof expected_vram);
  for(int pass=0;pass<2;pass++){
   assert(!setenv("HYBRID_GL_NATIVE_MIRROR",pass?"1":"0",1));assert(glp_start(count_resolve,current));setup(opts,960,720);for(int j=0;j<3;j++)scene(j,0);
   gpu_raster_audit_start(1);uint64_t before=reads;double t=sec();if(c==2)tagged_run(12,2,0,0);else scene(4,kind);double dt=sec()-t;
   RasterAudit a=gpu_raster_audit_get();snapshot(actual_frame,960,720);assert(!memcmp(expected_frame,actual_frame,sizeof expected_frame)&&!memcmp(expected_vram,h->vram,sizeof expected_vram));uint64_t nf,hf;glp_stats(NULL,NULL,&nf);glh_stats(NULL,NULL,&hf,NULL);assert(!nf&&!hf);
   if(c==0){loops[pass]+=a.enhanced_mirror_loops;readtotal[pass]+=reads-before;time[pass]+=dt;if(pass){batchtotal+=a.native_mirror_gpu_batches;triangle_total+=a.native_mirror_gpu_triangles;}}
   if(!pass||c!=0)assert(!a.native_mirror_gpu_batches&&!a.native_mirror_gpu_triangles);
   printf("mode=%d case=%d pass=%d native_mirror_cpu=%"PRIu64" gpu_batches=%"PRIu64" gpu_triangles=%"PRIu64" readbacks=%"PRIu64" draw_ms=%.3f\n",c,kind,pass,a.enhanced_mirror_loops,a.native_mirror_gpu_batches,a.native_mirror_gpu_triangles,reads-before,dt*1000);fflush(stdout);
   glp_stop();
  }
 }
 assert(batchtotal&&triangle_total&&loops[1]<loops[0]);printf("54 full frame and VRAM comparisons PASS; affine native mirror CPU loops=%"PRIu64" -> %"PRIu64", GPU batches=%"PRIu64" triangles=%"PRIu64", reads=%"PRIu64" -> %"PRIu64", draw_ms=%.3f -> %.3f\n",loops[0],loops[1],batchtotal,triangle_total,readtotal[0],readtotal[1],time[0]*1000,time[1]*1000);
 gpu_window_release(h);gpu_color_release(h);free(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);return 0;
}

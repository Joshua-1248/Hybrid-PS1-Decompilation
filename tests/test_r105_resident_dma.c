/* R105: compare real GP0 DMA2 paths against CPU and the old 16-job limit.
 * Reuses the preexisting local R36 test fixture and GL fault injection. */
#define R105_TEST_EMBEDDED
#include "test_r36_dma.c"
#undef R105_TEST_EMBEDDED
#include "gl_resident_plan.h"
#include "raster_audit.h"
static void long_scene_count(int variant,int count){
 nw=0;emit(0xe1000000);emit(0xe6000000);
 for(int j=0;j<count;j++){
  if(variant==1&&j==50)fill(16,16,80,80);
  if(variant==2&&j==50){emit(0xa0000000);emit(xy(640,258));emit(xy(2,1));emit(0x12345678);}
  if(variant==3&&j==50){emit(0xe6000003);flat_tri(32,64,81,83);emit(0xe6000000);}
  if(variant==4&&j==50){flat_tri(640,256,90,90);q(0,0,-1,1,0,20,20,0);}
  if(variant==5&&j==50){emit(0xe1000000);emit(0xe6000000);flat_tri(720,430,81,81);}
  if(variant==6&&j==50){emit(0xe6000000);flat_quad(0,0,900,500);}
  emit(0x20000000u|((j*97311+0x3080)&0xffffff));emit(xy((j*13)%235,(j*7)%140));
  emit(xy((j*13)%235+80+j%2,(j*7)%140));emit(xy((j*13)%235,(j*7)%140+80+j%3));
 }
 if(variant==7){emit(0xc0000000);emit(xy(20,20));emit(xy(2,1));}
}
static void long_scene(int variant){long_scene_count(variant,100);}
static uint16_t resident_expected[9][1024*512];static uint32_t reads[9];
static void prime(void){prep(105);long_scene(0);dma(1,0);long_scene(0);dma(1,0);long_scene(0);dma(1,0);}
static void fixtures(int mode){
 for(int i=0;i<9;i++){
  h->stopped=0;prep(701+i);long_scene(i);dma(i%2||i==8,i==8);uint32_t v=0;
  if(i==7)v=readmem(h,0x1f801810,4);
  if(!mode){memcpy(resident_expected[i],h->vram,sizeof h->vram);reads[i]=v;}
  else {assert(!memcmp(resident_expected[i],h->vram,sizeof h->vram));assert(v==reads[i]);}
 }
 h->stopped=0;
}
static void planner(void){
 uint32_t rng=105;static uint8_t cover[512][1024];
 for(unsigned t=0;t<512;t++){
  GLPrimitive jobs[GLP_DMA_RUN_MAX]={0};GLPReadRect plan[GLP_BATCH_MAX]={{0}};unsigned n=t%GLP_DMA_RUN_MAX+1;size_t words=0;
  memset(cover,0,sizeof cover);
  for(unsigned j=0;j<n;j++){
   int32_t*p=jobs[j].p;rng=rng*1664525u+1013904223u;p[0]=(rng>>16)%1024;rng=rng*1664525u+1013904223u;p[1]=(rng>>16)%512;
   rng=rng*1664525u+1013904223u;p[2]=1+(rng>>16)%(1024-p[0]);rng=rng*1664525u+1013904223u;p[3]=1+(rng>>16)%(512-p[1]);
  }
  unsigned nr=glp_resident_plan(jobs,n,plan,&words);assert(nr&&nr<=16&&words<=1024*512/2+512);size_t off=0;
  for(unsigned j=0;j<nr;j++){
   GLPReadRect r=plan[j];assert(r.offset==(int32_t)off&&r.x>=0&&r.y>=0&&r.x+r.w<=1024&&r.y+r.h<=512);
   if(j)assert(plan[j-1].y+plan[j-1].h<=r.y);
   off+=glp_rect_words(r);
   for(int y=r.y;y<r.y+r.h;y++)memset(cover[y]+r.x,1,r.w);
  }
  assert(off==words);for(unsigned j=0;j<n;j++){int32_t*p=jobs[j].p;for(int y=p[1];y<p[1]+p[3];y++){assert(cover[y][p[0]]);assert(cover[y][p[0]+p[2]-1]);}}
 }
 puts("512 resident stripe plans PASS");
}
int main(void){
 planner();h=calloc(1,sizeof *h);assert(h);gpu_raster_audit_start(1);fixtures(0);
 RasterAudit cpu=gpu_raster_audit_get();assert(cpu.native_loops>=900&&cpu.native_box_pixels>0);gpu_raster_audit_start(0);
 static uint16_t overflow[1024*512];prep(1005);long_scene_count(0,200);dma(1,0);memcpy(overflow,h->vram,sizeof overflow);
 void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));
 SDL_Window*w=p_SDL_CreateWindow("R105 resident DMA",0,0,64,48,SDL_WINDOW_RESIZABLE);assert(w);
 SDL_Renderer*r=NULL;for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 uint64_t baseline_reads=0,baseline_bytes=0;
 for(int mode=1;mode<=2;mode++){
  if(mode==1)setenv("HYBRID_GL_NATIVE_RUN","16",1);else setenv("HYBRID_GL_NATIVE_RUN","0",1);
  assert(glp_start(resolve,current));prime();uint64_t b0,r0,b1,r1,g0,g1,f;glp_batch_stats(NULL,&r0);glp_transfer_stats(NULL,NULL,&b0,NULL);glp_stats(&g0,NULL,NULL);
  double t=sec();for(int i=0;i<8;i++){prep(701);long_scene(0);dma(1,0);assert(!memcmp(resident_expected[0],h->vram,sizeof h->vram));}double elapsed=sec()-t;
  glp_batch_stats(NULL,&r1);glp_transfer_stats(NULL,NULL,&b1,NULL);glp_stats(&g1,NULL,&f);assert(!f&&g1-g0==800);
  uint64_t nr,nt,nb;glp_resident_stats(&nr,&nt,&nb);
  printf("limit=%u 800 triangles reads=%"PRIu64" bytes=%"PRIu64" elapsed_ms=%.3f resident_runs=%"PRIu64" resident_triangles=%"PRIu64"\n",glp_dma_limit(),r1-r0,b1-b0,elapsed*1000,nr,nt);
  if(mode==1){baseline_reads=r1-r0;baseline_bytes=b1-b0;assert(!nr);}else {assert(r1-r0==8&&r1-r0<baseline_reads&&b1-b0<baseline_bytes&&nr>0&&nt>=800);}
  fixtures(mode);glp_stats(NULL,NULL,&f);assert(!f);printf("limit=%u nine DMA boundary fixtures PASS\n",glp_dma_limit());
  prep(1005);long_scene_count(0,200);glp_batch_stats(NULL,&r0);gpu_raster_audit_start(1);dma(1,0);glp_batch_stats(NULL,&r1);
  RasterAudit gpu=gpu_raster_audit_get();gpu_raster_audit_start(0);
  assert(!memcmp(overflow,h->vram,sizeof overflow));assert(!gpu.native_loops);if(mode==2)assert(r1-r0==2);
  printf("limit=%u 200 triangles across queue capacity: reads=%"PRIu64" CPU native loops=%"PRIu64" PASS\n",glp_dma_limit(),r1-r0,gpu.native_loops);
  if(mode==2){prep(701);long_scene(0);inject=1;dma(1,0);assert(!memcmp(resident_expected[0],h->vram,sizeof h->vram));assert(!glp_available());assert(injected_dispatches>=100);printf("injected readback error after %u dispatches: CPU replay exact PASS\n",injected_dispatches);}
  glp_stop();
 }
 /* First extended gather parity must retain the CPU result on corruption. */
 assert(glp_start(resolve,current));prep(701);long_scene(0);corrupt=1;dma(1,0);
 assert(!corrupt&&!glp_available()&&!memcmp(resident_expected[0],h->vram,sizeof h->vram));
 puts("corrupted first resident gather: CPU parity gate and complete replay PASS");glp_stop();
 free(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);return 0;
}

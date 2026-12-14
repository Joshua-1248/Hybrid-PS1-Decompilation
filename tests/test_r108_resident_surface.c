/* Independently authored integration test against the established CPU renderer. */
#define R106_TEST_EMBEDDED
#include "test_r106_corrected_batch.c"
#undef R106_TEST_EMBEDDED
#include "gl_surface.h"
static void test_scene(int kind){
 g0(0xe6000000);g0(0x02003060);g0(xy(0,0));g0(xy(320,240));
 if(kind<6){polygon(kind%4-1,0,kind%3==0?kind%4:-1,kind%2,kind%2,kind%2?3:0,0,0);polygon(kind%4-1,kind%4!=0,-1,0,0,0,1,0);}
 else tagged_run(9,kind%4,kind%2?2:0,0);
 /* CPU upload, sprites, lines, overlapping repeated pixel, mask/blending. */
 g0(0xe6000000);g0(0xa0000000);g0(xy(15,8));g0(xy(2,2));g0(0x7fff3abc);g0(0x80011234);
 g0(0x60002211);g0(xy(7,5));g0(xy(12,9));
 g0(0xe1000000|0x11a);g0(0x64008080);g0(xy(90,20));g0(((480u<<6)|8u)<<16|0x0102);g0(xy(25,18));
 /* Disjoint, overlapping, vertical feedback and wrapped copies. */
 g0(0x80000000);g0(xy(7,5));g0(xy(150,90));g0(xy(12,9));
 g0(0x80000000);g0(xy(150,90));g0(xy(153,90));g0(xy(12,9));
 g0(0x80000000);g0(xy(150,90));g0(xy(150,92));g0(xy(15,12));
 g0(0xe6000001);g0(0x80000000);g0(xy(150,92));g0(xy(1019,509));g0(xy(15,12));
 g0(0xe6000003);g0(0x80000000);g0(xy(1019,509));g0(xy(1021,510));g0(xy(15,12));
 g0(0x80000000);g0(xy(1019,509));g0(xy(180,95));g0(xy(15,12));
 g0(0x4200ff10);g0(xy(12,10));g0(xy(80,60));g0(0x4200ff10);g0(xy(80,60));g0(xy(100,80));g0(0xe6000000);
}
int main(void){
 h=calloc(1,sizeof*h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R108 resident surface",0,0,960,720,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 void (*readpixels)(int,int,int,int,unsigned,unsigned,void*)=NULL;void*addr=p_SDL_GL_GetProcAddress("glReadPixels");memcpy(&readpixels,&addr,sizeof addr);assert(readpixels);
 static uint8_t rgba[960*720*4];uint64_t total_tri=0,total_raster=0,total_blocks=0;int cases=0;
 for(int color=0;color<2;color++)for(int kind=0;kind<14;kind++){
  unsigned opt=(color?PC_TRUE_COLOR:0)|(kind>=6?PC_NO_AFFINE|PC_NO_WARP:0)|(kind>=10?PC_GEOMETRY_CRACK_FIX:0);
  glp_stop();setup(opt,960,720);test_scene(kind);snapshot(expected_frame,960,720);memcpy(expected_vram,h->vram,sizeof expected_vram);
  assert(glp_start(count_resolve,current));glr_enable(1);setup(opt,960,720);assert(glr_active());uint64_t r0=reads;test_scene(kind);
  uint64_t tri,ras,blocks,downloads,bytes,frames;glr_stats(&tri,&ras,&blocks,&downloads,&bytes,&frames);
  CrosshairSettings cross=cross_defaults();CrosshairSprite sprite={.ready=1};cross.enabled=kind%2;cross.value[CROSS_SIZE]=175;cross.value[CROSS_TRANSPARENCY]=37;for(int i=0;i<32*24;i++)sprite.mask[i]=i%32==15||i/32==12;
  glr_crosshair(&cross,&sprite,1);assert(tri>0);assert(gpu_window_present(h,960,720));glr_stats(&tri,&ras,&blocks,&downloads,&bytes,&frames);assert(frames==1&&blocks>0);assert(downloads==0&&reads==r0);total_tri+=tri;total_raster+=ras;total_blocks+=blocks;
  /* Software overlay reference separate from the undecorated enhanced surface. */
  static uint32_t overlay_ref[960*720];memcpy(overlay_ref,expected_frame,sizeof overlay_ref);cross_draw(overlay_ref,960,720,&cross,&sprite);
  readpixels(0,0,960,720,0x1908,0x1401,rgba);unsigned disp_diff=0;for(int y=0;y<720;y++)for(int x=0;x<960;x++){size_t pos=(size_t)(719-y)*960+x;uint8_t*p=rgba+4*pos;uint32_t v=(uint32_t)p[0]<<16|(uint32_t)p[1]<<8|p[2];if(v!=(overlay_ref[(size_t)y*960+x]&0xffffff))disp_diff++;}
  snapshot(actual_frame,960,720);unsigned diff=0;for(size_t i=0;i<960u*720;i++)if(actual_frame[i]!=expected_frame[i])diff++;
  int native=!memcmp(expected_vram,h->vram,sizeof expected_vram);
  printf("color=%d kind=%d triangles=%"PRIu64" raster=%"PRIu64" blocks=%"PRIu64" CPU_pixel_diff=%u display_diff=%u native_exact=%d normal_readbacks=0\n",color,kind,tri,ras,blocks,diff,disp_diff,native);fflush(stdout);
  assert(native);assert(!diff&&!disp_diff);cases++;
 }
 /* Explicit boundary tests: preserve enhanced surface across Hardware ->
  * Software without an earlier CPU snapshot, and across a quicksave. */
 glp_stop();setup(PC_TRUE_COLOR|PC_NO_AFFINE|PC_NO_WARP,960,720);test_scene(8);snapshot(expected_frame,960,720);memcpy(expected_vram,h->vram,sizeof expected_vram);
 assert(glp_start(count_resolve,current));glr_enable(1);setup(PC_TRUE_COLOR|PC_NO_AFFINE|PC_NO_WARP,960,720);test_scene(8);assert(gpu_window_present(h,960,720));glp_stop();snapshot(actual_frame,960,720);assert(!memcmp(expected_frame,actual_frame,sizeof actual_frame)&&!memcmp(expected_vram,h->vram,sizeof expected_vram));puts("Hardware -> Software explicit boundary PASS");
 assert(glp_start(count_resolve,current));glr_enable(1);setup(PC_TRUE_COLOR|PC_NO_AFFINE|PC_NO_WARP,960,720);test_scene(8);assert(gpu_window_present(h,960,720));char save[256],msg[256];snprintf(save,sizeof save,"/tmp/hybrid-r108-%ld.hqs",(long)getpid());assert(quicksave_write(h,save,msg,sizeof msg));test_scene(9);assert(quicksave_load(h,save,msg,sizeof msg));gpu_window_prepare(h,960,720);assert(glr_active());snapshot(actual_frame,960,720);assert(!memcmp(expected_frame,actual_frame,sizeof actual_frame)&&!memcmp(expected_vram,h->vram,sizeof expected_vram));unlink(save);puts("GPU-resident quicksave restoration PASS");
 printf("PASS %d actual GP0 scenes: triangles=%"PRIu64" raster=%"PRIu64" blocks=%"PRIu64"; no routine readbacks before direct display\n",cases,total_tri,total_raster,total_blocks);
 glp_stop();gpu_window_release(h);gpu_color_release(h);free(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);return 0;
}

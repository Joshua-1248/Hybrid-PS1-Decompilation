/* Real DMA depth batches, compared to single-draw path in full frame and VRAM. */
#define R160_DEPTH_EMBEDDED
#include "test_r135_true3d.c"
#undef R160_DEPTH_EMBEDDED
static uint64_t launches,groups;
static void(*actual_dispatch)(unsigned,unsigned,unsigned);
static void launch(unsigned x,unsigned y,unsigned z){launches++;groups+=(uint64_t)x*y*z;actual_dispatch(x,y,z);}
static void*resolve160(const char*n){void*p=count_resolve(n);if(!strcmp(n,"glDispatchCompute")){memcpy(&actual_dispatch,&p,sizeof p);__typeof__(&launch)f=&launch;memcpy(&p,&f,sizeof p);}return p;}
static void many(int count,int mode){
 pc_true_3d=1;setup(PC_TRUE_COLOR,960,720);g0(0xe6000000);g0(0x02000000);g0(xy(0,0));g0(xy(320,240));
 for(int j=0;j<count;j++){
  double z[3]={.125+(j%9)*.0625,.75-(j%7)*.0625,.25+(j%11)*.03125};unsigned a=0x160000+j*64;
  flat_node(a,(j+1==count|| (mode==1&&j%5==4))?0xffffff:a+64,0x010101u*(j*13%256),z,!(mode==2&&j%5==3),mode==3&&j%5==3);
 }
 launches=groups=0;uint64_t b0,t0;glr_depth_batch_stats(&b0,&t0);
 if(mode==1){for(int j=0;j<count;j+=5)run_nodes(0x160000+j*64);}else run_nodes(0x160000);
 uint64_t b,t;glr_depth_batch_stats(&b,&t);printf("count=%d mode=%d depth_batches=%"PRIu64" depth_triangles=%"PRIu64" launches=%"PRIu64" groups=%"PRIu64"\n",count,mode,b-b0,t-t0,launches,groups);fflush(stdout);
 if(!getenv("HYBRID_GL_DEPTH_BATCH")){assert(t>t0&&b>b0&&t-t0>b-b0);uint64_t c,tiles;glr_depth_cache_stats(&c,&tiles);assert(tiles>0);if(!getenv("HYBRID_GL_DEPTH_CACHE"))assert(c==b&&c>0);else assert(c==0);printf("depth cached=%"PRIu64" tiles=%"PRIu64"\n",c,tiles);}else assert(t==t0&&b==b0);
 snapshot(actual_frame,960,720);
}
int main(void){h=calloc(1,sizeof*h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R160 depth batch",0,0,960,720,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 for(int mode=0;mode<4;mode++)for(int count=10;count<=40;count+=30){
  uint64_t before=0;
  for(int on=0;on<2;on++){
   glp_stop();if(on)unsetenv("HYBRID_GL_DEPTH_BATCH");else setenv("HYBRID_GL_DEPTH_BATCH","0",1);
   assert(glp_start(resolve160,current));glr_enable(1);many(count,mode);
   if(!on){before=launches;memcpy(expected_frame,actual_frame,sizeof actual_frame);memcpy(expected_vram,h->vram,sizeof expected_vram);}else{assert(!memcmp(expected_frame,actual_frame,sizeof actual_frame));assert(!memcmp(expected_vram,h->vram,sizeof expected_vram));assert(launches<before);}
  }
 }
 puts("R160 eight ordered depth frame/native comparisons PASS");pc_true_3d=0;gpu_window_release(h);gpu_color_release(h);glp_stop();free(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);return 0;}

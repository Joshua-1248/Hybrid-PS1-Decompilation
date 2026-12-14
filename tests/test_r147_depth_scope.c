/* R135: actual linked GP0 geometry with authenticated source tags, not a
 * mock depth rasterizer. Compare displayed pixels and native VRAM. */
#define R106_TEST_EMBEDDED
#include "test_r106_corrected_batch.c"
#undef R106_TEST_EMBEDDED
#include "gl_surface.h"
#include "geometry_projection.h"
static uint64_t uses,binds,queries,barriers;
static void (*real_use)(unsigned),(*real_bind)(unsigned,unsigned,unsigned),(*real_get)(unsigned,int*),(*real_barrier)(unsigned);
static void use_count(unsigned v){uses++;real_use(v);}
static void bind_count(unsigned t,unsigned i,unsigned b){binds++;real_bind(t,i,b);}
static void get_count(unsigned t,int*p){if(t==0x8b8d)queries++;real_get(t,p);}
static void barrier_count(unsigned b){barriers++;real_barrier(b);}
static void*depth_resolve(const char*n){void*p=count_resolve(n);
#define WRAP(name,fn,real) if(!strcmp(n,name)){memcpy(&real,&p,sizeof p);__typeof__(&fn) f=&fn;memcpy(&p,&f,sizeof p);}
 WRAP("glUseProgram",use_count,real_use) else WRAP("glBindBufferBase",bind_count,real_bind) else WRAP("glGetIntegerv",get_count,real_get) else WRAP("glMemoryBarrier",barrier_count,real_barrier)
#undef WRAP
 return p;
}
static void depth_list(int mode){
 const unsigned base=0x160000;const int count=24;
 for(int i=0;i<count;i++){
  int x=8+(i%6)*48,y=8+(i/6)*48,tag=1,semi=0,size=30;
  if(mode==1){x=8+(i%3)*32;y=8+(i%4)*24;size=64;}
  if(mode==2&&i%5==4){tag=0;semi=i%2;}
  unsigned a=base+64*i,next=(i==count-1||(mode==3&&i==11))?0xffffff:a+64;
  double z=(i%3+1)*.125;int xs[]={x,x+size,x},ys[]={y,y,y+size};
  h->at=tag?0x8002b528u:0;writemem(h,a,0x04000000u|next,4);h->at=0;
  writemem(h,a+4,(semi?0x22000000u:0x20000000u)|(0x243368u+(unsigned)i*0x070605u),4);
  for(int k=0;k<3;k++){uint32_t raw=xy(xs[k],ys[k]);h->gte_data[12+k]=raw;h->pc_sxy[k]=(PCVertex){xs[k],ys[k],z,raw};if(tag)pc_store_sxy(h,a+8+4*k,12+k);else writemem(h,a+8+4*k,raw,4);}
 }
 writemem(h,0x1f8010f0,0x800,4);g1(0x04000002);
 for(int j=0;j<(mode==3?2:1);j++){writemem(h,0x1f8010a0,base+64*12*j,4);writemem(h,0x1f8010a8,0x01000401,4);assert(!h->stopped);}
}
int main(void){h=calloc(1,sizeof*h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
#define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
#undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R135 True 3D",0,0,960,720,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 unsetenv("HYBRID_GL_TILE_BATCH");unsetenv("HYBRID_GL_RECT_BATCH");unsetenv("HYBRID_GL_DEFER_BARRIERS");unsetenv("HYBRID_GL_NATIVE_RUN");unsetenv("HYBRID_GL_NATIVE_PAIR");
 for(int color=0;color<2;color++)for(int mode=0;mode<4;mode++){
  uint64_t old_u=0,old_b=0,old_q=0,old_m=0;
  for(int scope=0;scope<2;scope++){
   gpu_window_release(h);gpu_color_release(h);glp_stop();if(scope)unsetenv("HYBRID_GL_DMA_SCOPE");else setenv("HYBRID_GL_DMA_SCOPE","0",1);
   assert(glp_start(depth_resolve,current));glr_enable(1);pc_true_3d=1;setup(color?PC_TRUE_COLOR:0,960,720);assert(glr_active());g0(0xe6000000);
   depth_list(0);gpu_native_sync(h);g0(0x02000000);g0(xy(0,0));g0(xy(320,240));
   int before,after;real_get(0x8b8d,&before);uint64_t d0=glr_depth_draws();uses=binds=queries=barriers=0;depth_list(mode);real_get(0x8b8d,&after);assert(before==after);
   uint64_t u=uses,b=binds,q=queries,m=barriers,d=glr_depth_draws()-d0;assert(d==(mode==2?20:24));
   gpu_native_sync(h);snapshot(actual_frame,960,720);
   printf("color=%d mode=%d scope=%d depth=%"PRIu64" use=%"PRIu64" binds=%"PRIu64" queries=%"PRIu64" barriers=%"PRIu64" frame=%016"PRIx64" vram=%016"PRIx64"\n",color,mode,scope,d,u,b,q,m,hash(actual_frame,sizeof actual_frame),hash(h->vram,sizeof h->vram));fflush(stdout);
   if(!scope){old_u=u;old_b=b;old_q=q;old_m=m;memcpy(expected_frame,actual_frame,sizeof actual_frame);memcpy(expected_vram,h->vram,sizeof expected_vram);}
   else{assert(!memcmp(expected_frame,actual_frame,sizeof actual_frame));assert(!memcmp(expected_vram,h->vram,sizeof expected_vram));if(!getenv("R147_BASELINE"))assert(u<=old_u&&b<=old_b&&q<=old_q);if(mode==0&&!getenv("R147_BASELINE")){assert(u<old_u&&b<old_b&&q<old_q&&m<old_m);}}
  }
 }
 puts("R147 eight scoped/unscoped comparisons PASS");
 pc_true_3d=0;gpu_window_release(h);gpu_color_release(h);glp_stop();free(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);return 0;}

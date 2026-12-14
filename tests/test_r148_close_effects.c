/* Large blended FT4s and radial Gouraud lines, like retail ECD effect packets. */
#define R106_TEST_EMBEDDED
#include "test_r106_corrected_batch.c"
#undef R106_TEST_EMBEDDED
#include "gl_surface.h"
static uint64_t uses,binds,queries,barriers;
static void (*real_use)(unsigned),(*real_bind)(unsigned,unsigned,unsigned),(*real_get)(unsigned,int*),(*real_barrier)(unsigned);
static void use_count(unsigned v){uses++;real_use(v);}
static void bind_count(unsigned t,unsigned i,unsigned b){binds++;real_bind(t,i,b);}
static void get_count(unsigned t,int*p){if(t==0x8b8d)queries++;real_get(t,p);}
static void barrier_count(unsigned b){barriers++;real_barrier(b);}
static void*effect_resolve(const char*n){void*p=count_resolve(n);
#define WRAP(name,fn,real) if(!strcmp(n,name)){memcpy(&real,&p,sizeof p);__typeof__(&fn) f=&fn;memcpy(&p,&f,sizeof p);}
 WRAP("glUseProgram",use_count,real_use) else WRAP("glBindBufferBase",bind_count,real_bind) else WRAP("glGetIntegerv",get_count,real_get) else WRAP("glMemoryBarrier",barrier_count,real_barrier)
#undef WRAP
 return p;}
static void effects(int size,int blend,int mask){
 unsigned tp=26u|(2u<<7)|(blend<<5);n=0;
 word(0xe1000200|tp);word(0xe2000000);word(0xe6000000|mask);
 for(int j=0;j<3;j++){
  int x=160-size/2+j*13,y=120-size/2+j*9;
  int xx[]={x,x+size,x,x+size},yy[]={y,y,y+size,y+size};
  word(0x2e90b0d0);
  for(int k=0;k<4;k++){word(xy(xx[k],yy[k]));word(((k&1)?127u:0u)|((k&2)?127u<<8:0u)|(k==1?tp<<16:0));}
  for(int k=0;k<4;k++){word(0x52906030);word(xy(160,120));word(0);word(xy(160+(k==0?size/2:k==1?-size/2:0),120+(k==2?size/2:k==3?-size/2:0)));}
 }
 word(0xe6000000);send(1,0);
}
static void effect_setup(int color,int pattern){
 setup(color?PC_TRUE_COLOR:0,960,720);
 g0(0xa0000000);g0(xy(640,256));g0(xy(128,128));
 for(int y=0;y<128;y++)for(int x=0;x<128;x+=2){unsigned a=(x+y+pattern)%5,b=(x+1+y+pattern)%5;uint16_t t[]={0,0x8123,0x023f,0xfab8,0};g0(t[a]|((uint32_t)t[b]<<16));}
 g0(0x02004080);g0(xy(0,0));g0(xy(320,240));
}
#ifndef R148_TEST_EMBEDDED
int main(void){
 h=calloc(1,sizeof*h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R148 close effects",0,0,960,720,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 int cases=0;
 for(int color=0;color<2;color++)for(int blend=0;blend<4;blend++)for(int mask=0;mask<4;mask++)for(int close=0;close<2;close++){
   int size=close?400:88;glp_stop();effect_setup(color,mask);effects(size,blend,mask);gpu_native_sync(h);snapshot(expected_frame,960,720);memcpy(expected_vram,h->vram,sizeof expected_vram);
   assert(glp_start(effect_resolve,current));glr_enable(1);effect_setup(color,mask);assert(glr_active());effects(size,blend,mask);gpu_native_sync(h);snapshot(actual_frame,960,720);
   if(memcmp(expected_frame,actual_frame,sizeof actual_frame)||memcmp(expected_vram,h->vram,sizeof expected_vram)){fprintf(stderr,"mismatch %d %d %d %d\n",color,blend,mask,close);return 1;}
   uint64_t t;glr_stats(&t,NULL,NULL,NULL,NULL,NULL);assert(t>=6);cases++;
   printf("color=%d blend=%d mask=%d close=%d GPU_triangles=%"PRIu64" frame=%016"PRIx64" vram=%016"PRIx64"\n",color,blend,mask,close,t,hash(actual_frame,sizeof actual_frame),hash(h->vram,sizeof h->vram));fflush(stdout);
 }
 printf("PASS %d close-effect and ordinary-size full frame/native VRAM comparisons\n",cases);
 /* Warm shaders then measure the same three large effects and twelve lines.
  * Caller program and all full-frame/native hashes must agree across runs. */
 glp_stop();assert(glp_start(effect_resolve,current));glr_enable(1);effect_setup(1,0);effects(400,1,0);gpu_native_sync(h);snapshot(expected_frame,960,720);
 effect_setup(1,0);int before,after;real_get(0x8b8d,&before);uses=binds=queries=barriers=0;effects(400,1,0);real_get(0x8b8d,&after);assert(before==after);
 uint64_t u=uses,b=binds,q=queries,m=barriers;gpu_native_sync(h);snapshot(actual_frame,960,720);assert(!memcmp(expected_frame,actual_frame,sizeof actual_frame));
 printf("WARM close effects use=%"PRIu64" binds=%"PRIu64" queries=%"PRIu64" barriers=%"PRIu64" frame=%016"PRIx64" vram=%016"PRIx64"\n",u,b,q,m,hash(actual_frame,sizeof actual_frame),hash(h->vram,sizeof h->vram));
 glp_stop();gpu_window_release(h);gpu_color_release(h);free(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);return 0;
}
#endif

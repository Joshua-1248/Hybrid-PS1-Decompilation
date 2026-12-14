/* Exercise the real copy kernel against the independent R165 row oracle. */
/* Real GL native copy cache: independent row oracle, full surfaces, boundary invalidation. */
#define _POSIX_C_SOURCE 200809L
#include <assert.h>
#include <inttypes.h>
#include "../new/gl_primitives.c"
#define main renderer_fixture_main
#include "test_renderer_sdl.c"
#undef main
#define N (1024u*512u)
static void oracle(uint16_t*v,uint32_t*c,int sx,int sy,int dx,int dy,int w,int h,unsigned mask){
 uint16_t a[1024];uint32_t b[1024];for(int y=0;y<h;y++){for(int x=0;x<w;x++){size_t i=((sy+y)&511)*1024+((sx+x)&1023);a[x]=v[i];b[x]=c[i];}for(int x=0;x<w;x++){size_t i=((dy+y)&511)*1024+((dx+x)&1023);if((mask&2)&&(v[i]&0x8000))continue;v[i]=a[x]|((mask&1)?0x8000:0);c[i]=b[x];}}
}
static void copy(uint16_t*v,uint32_t*c,uint16_t*e,uint32_t*f,int sx,int sy,int dx,int dy,int w,int h,unsigned mask){int32_t q[39]={dx,dy,w,h,0,sx,sy};q[10]=GLH_COLOR;q[18]=mask;q[27]=2;assert(glr_native_run_blit(v,c,q));oracle(e,f,sx,sy,dx,dy,w,h,mask);}
static void equal(uint16_t*v,uint32_t*c,uint16_t*e,uint32_t*f){assert(!memcmp(v,e,N*2)&&!memcmp(c,f,N*4));}

static unsigned pop(uint32_t a){unsigned n=0;for(;a;a&=a-1)n++;return n;}
static void run_case(GLPContext current,int legacy,int sx,int sy,int dx,int dy,int w,int ht,unsigned mask){
 if(legacy)setenv("HYBRID_GL_SKIP_COPY_OVERWRITE","0",1);else unsetenv("HYBRID_GL_SKIP_COPY_OVERWRITE");
 assert(glp_start(p_SDL_GL_GetProcAddress,current));glr_enable(1);
 uint16_t*v=malloc(N*2),*e=malloc(N*2),*h=malloc(N*2);uint32_t*c=malloc(N*4),*f=malloc(N*4),*hc=malloc(N*4);assert(v&&e&&h&&c&&f&&hc);
 for(size_t i=0;i<N;i++){v[i]=e[i]=h[i]=(uint16_t)(i*371u+12345u);c[i]=f[i]=hc[i]=(uint32_t)((i*49999u+123u)&0xffffffu);}assert(glr_begin(h,hc,1,1));
 uint32_t src=0,dst=0,full=0;unsigned rows[32]={0};
 for(int y=0;y<ht;y++){src|=1u<<(((sy+y)&511)/16);int d=(dy+y)&511;dst|=1u<<(d/16);rows[d/16]++;}
 if(!legacy&&w==1024&&!(mask&2))for(int b=0;b<32;b++)if(rows[b]==16)full|=1u<<b;
 copy(v,c,e,f,sx,sy,dx,dy,w,ht,mask);
 unsigned expected=pop(src|(dst&~full));assert(ng.upload_bytes==(uint64_t)expected*1024*16*8);
 assert(glr_native_run_finish(v,c));assert(glr_sync_cpu());equal(v,c,e,f);equal(h,hc,e,f);
 printf("legacy=%d src=%d,%d dst=%d,%d size=%dx%d mask=%u bands=%u bytes=%"PRIu64" exact\n",legacy,sx,sy,dx,dy,w,ht,mask,expected,ng.upload_bytes);
 glp_stop();free(v);free(e);free(h);free(c);free(f);free(hc);
}
int main(void){void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
#define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
#undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R166 copy overwrite",0,0,64,48,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 for(int old=1;old>=0;old--){for(unsigned mask=0;mask<4;mask++){run_case(current,old,0,128,0,0,1024,32,mask);run_case(current,old,17,64,31,496,1024,32,mask);run_case(current,old,3,48,9,64,1024,48,mask);}run_case(current,old,0,128,0,3,1024,40,0);run_case(current,old,0,128,0,0,1023,32,0);run_case(current,old,10,13,20,7,1024,512,0);}
 p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);puts("R166 copy overwrite exact full-surface parity PASS");return 0;}

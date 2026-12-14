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
static void run(GLPContext current,int legacy,unsigned mask){
 if(legacy)setenv("HYBRID_GL_CACHE_NATIVE_COPY_SOURCE","0",1);else unsetenv("HYBRID_GL_CACHE_NATIVE_COPY_SOURCE");assert(glp_start(p_SDL_GL_GetProcAddress,current));glr_enable(1);
 uint16_t*v=malloc(N*2),*e=malloc(N*2),*h=malloc(N*2);uint32_t*c=malloc(N*4),*f=malloc(N*4),*hc=malloc(N*4);assert(v&&e&&h&&c&&f&&hc);
 for(size_t i=0;i<N;i++){v[i]=e[i]=h[i]=(uint16_t)(i*371u+12345u);c[i]=f[i]=hc[i]=(uint32_t)((i*49999u+123u)&0xffffffu);}assert(glr_begin(h,hc,1,1));
 copy(v,c,e,f,16,128,32,0,29,7,mask);copy(v,c,e,f,16,128,32,32,29,7,mask);copy(v,c,e,f,16,128,32,64,29,7,mask);
 copy(v,c,e,f,32,0,16,128,29,7,mask);copy(v,c,e,f,16,128,32,96,29,7,mask);
 uint64_t calls=ng.upload_calls,bytes=ng.upload_bytes;assert(calls==(legacy?16:10)&&bytes==(legacy?8u:5u)*1024u*16u*8u);
 assert(glr_native_run_finish(v,c));assert(!ng.source_ready);assert(glr_sync_cpu());equal(v,c,e,f);equal(h,hc,e,f);
 printf("legacy=%d mask=%u five-copy chain calls=%"PRIu64" bytes=%"PRIu64" exact\n",legacy,mask,calls,bytes);
 /* New transaction: change the CPU source and independently update the enhanced mirror. */
 glr_cpu_write(128,1);for(int x=16;x<45;x++){size_t i=128*1024+x;v[i]=e[i]=h[i]=(uint16_t)(0x1234+x);c[i]=f[i]=hc[i]=0x112200u+x;}
 copy(v,c,e,f,16,128,64,160,29,1,mask);assert(ng.upload_bytes-bytes==2u*1024u*16u*8u);assert(glr_native_run_finish(v,c));assert(glr_sync_cpu());equal(v,c,e,f);equal(h,hc,e,f);
 /* Wrapped source across band 31/0; repeated copy into disjoint destinations. */
 bytes=ng.upload_bytes;copy(v,c,e,f,1018,509,100,192,13,7,mask);copy(v,c,e,f,1018,509,100,224,13,7,mask);assert(ng.upload_bytes-bytes==(legacy?6u:4u)*1024u*16u*8u);assert(glr_native_run_finish(v,c));assert(glr_sync_cpu());equal(v,c,e,f);equal(h,hc,e,f);
 /* Explicit invalidation and abandonment must clear source readiness. */
 int32_t q[39]={32,256,4,1,0,16,128};q[10]=GLH_COLOR;q[27]=2;assert(glr_native_run_blit(v,c,q));assert(!!ng.source_ready==!legacy);glr_native_invalidate();assert(!ng.source_ready);assert(glr_native_run_blit(v,c,q));glr_native_run_drop();assert(!ng.source_ready&&!ng.dirty);
 assert(glr_native_run_blit(v,c,q));glr_native_run_cancel();assert(!ng.source_ready&&!ng.dirty&&ng.disabled);
 glp_stop();free(v);free(e);free(h);free(c);free(f);free(hc);
}
int main(void){void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
#define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
#undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R165 copy cache",0,0,64,48,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 for(unsigned mask=0;mask<4;mask++)for(int old=1;old>=0;old--)run(current,old,mask);
 p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);puts("R165 copy source cache full-surface oracle and invalidation PASS");return 0;}

/* Real GL enhanced upload coalescing: count actual API calls, compare surfaces. */
#define _POSIX_C_SOURCE 200809L
#include <assert.h>
#include <inttypes.h>
#include "../new/gl_primitives.c"
#define main renderer_fixture_main
#include "test_renderer_sdl.c"
#undef main
static void (*real_subdata)(unsigned,ptrdiff_t,ptrdiff_t,const void*);
static uint64_t calls,bytes;
static void count_subdata(unsigned target,ptrdiff_t off,ptrdiff_t size,const void*p){
 calls++;bytes+=(uint64_t)size;real_subdata(target,off,size,p);
}
static void check(GLPContext current,int legacy,int sx,int sy,int color){
 if(legacy)setenv("HYBRID_GL_COALESCE_UPLOAD","0",1);else unsetenv("HYBRID_GL_COALESCE_UPLOAD");
 assert(glp_start(p_SDL_GL_GetProcAddress,current));glr_enable(1);
 size_t n=1024u*512u*sx*sy,band=n/32;
 uint16_t*v=malloc(n*2),*e=malloc(n*2);uint32_t*c=color?malloc(n*4):NULL,*f=color?malloc(n*4):NULL;assert(v&&e&&(!color||(c&&f)));
 for(size_t i=0;i<n;i++){v[i]=e[i]=(uint16_t)(i*371u+7);if(color)c[i]=f[i]=(uint32_t)((i*17u+3)&0xffffff);}
 real_subdata=glBufferSubData;glBufferSubData=count_subdata;calls=bytes=0;
 assert(glr_begin(v,c,sx,sy));assert(calls==(uint64_t)(legacy?32:4)*(1+color));assert(bytes==n*4*(1+color));
 uint64_t initial=calls;
 /* A dirty GPU band between two CPU islands must never be uploaded. */
 assert(glr_fill(0,160,1024,16,0x8123,0x123456));
 for(size_t i=10*band;i<11*band;i++){e[i]=0x8123;if(color)f[i]=0x123456;}
 assert(rg.gpu_dirty==(1u<<10));
 /* Internal planner fixture: two disjoint CPU islands and a wrapped pair. */
 uint32_t bits=0x000003ffu | (7u<<11) | (1u<<31);
 for(unsigned b=0;b<32;b++)if(bits&(1u<<b))for(size_t i=b*band;i<(b+1)*band;i++){v[i]=e[i]=(uint16_t)(i*99u+0x8123);if(color)c[i]=f[i]=(uint32_t)((i*125u+5)&0xffffff);}
 rg.cpu_dirty=bits;calls=bytes=0;assert(rg_flush());assert(!rg.cpu_dirty&&rg.gpu_dirty==(1u<<10));
 assert(calls==(uint64_t)(legacy?14:4)*(1+color));assert(bytes==14*band*4*(1+color));
 uint64_t partial=calls;
 assert(glr_sync_cpu());assert(!memcmp(v,e,n*2));if(color)assert(!memcmp(c,f,n*4));
 /* Exercise the public CPU write boundary on a contiguous 9-band region. */
 glr_cpu_write(16*sy,144*sy);assert(rg.cpu_dirty==0x3feu);
 for(size_t i=band;i<10*band;i++){v[i]=e[i]=(uint16_t)(i*3u+0x4111);if(color)c[i]=f[i]=(uint32_t)((i*19u)&0xffffff);}
 calls=bytes=0;assert(glr_sync_cpu());assert(calls==(uint64_t)(legacy?9:2)*(1+color));assert(bytes==9*band*4*(1+color));
 /* Read directly from GPU: the CPU mirror alone cannot prove upload parity. */
 uint32_t *read=malloc(n*4);assert(read);glBindBuffer(SSBO,rg.surface[0]);glGetBufferSubData(SSBO,0,n*4,read);for(size_t i=0;i<n;i++)assert(read[i]==e[i]);if(color){glBindBuffer(SSBO,rg.surface[1]);glGetBufferSubData(SSBO,0,n*4,read);assert(!memcmp(read,f,n*4));}glBindBuffer(SSBO,0);assert(clean_errors());free(read);
 printf("scale=%dx%d RGB=%d legacy=%d startup=%"PRIu64" islands=%"PRIu64" CPU_write=%"PRIu64" exact GPU parity\n",sx,sy,color,legacy,initial,partial,calls);
 glBufferSubData=real_subdata;glp_stop();free(v);free(e);free(c);free(f);
}
int main(void){void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
#define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
#undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R167 upload",0,0,64,48,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 for(int color=0;color<2;color++)for(int old=1;old>=0;old--){check(current,old,1,1,color);check(current,old,2,3,color);}
 p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);puts("R167 enhanced upload coalescing full GPU parity PASS");return 0;}

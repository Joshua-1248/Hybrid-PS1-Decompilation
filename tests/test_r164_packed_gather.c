/* Retail-independent real GL native gather test: exact full-surface parity,
 * odd/even widths, disjoint bands, edge pixels and all-or-nothing validation. */
#define _POSIX_C_SOURCE 200809L
#include <assert.h>
#include <inttypes.h>
#include "../new/gl_primitives.c"
#define main renderer_fixture_main
#include "test_renderer_sdl.c"
#undef main
static void check(GLPContext current,int legacy,int full){
 if(legacy)setenv("HYBRID_GL_PACK_NATIVE_READBACK","0",1);else unsetenv("HYBRID_GL_PACK_NATIVE_READBACK");
 assert(glp_start(p_SDL_GL_GetProcAddress,current));assert(ng_init());assert(!!ng.gather_packed==!legacy);
 size_t n=1024u*512u;uint16_t *v=calloc(n,2),*expected=calloc(n,2),*source=malloc(n*2);uint32_t *rgb=calloc(n,4),*ce=calloc(n,4),*colors=malloc(n*4);assert(v&&expected&&source&&rgb&&ce&&colors);
 for(size_t i=0;i<n;i++){source[i]=(uint16_t)(i*371u+12345u);colors[i]=(uint32_t)((i*49999u+123u)&0xffffffu);}
 ng_upload_bands(source,colors,UINT32_MAX);glMemoryBarrier(BUFFER_UPDATE_BARRIER|SHADER_STORAGE_BARRIER);
 int rects[][4]={{0,0,1,1},{31,18,5,7},{32,32,256,16},{1021,64,3,15},{45,128,17,36},{1023,511,1,1}};
 if(full){int p[]={0,0,1024,512};ng_mark(p,UINT32_MAX);}else for(unsigned j=0;j<sizeof rects/sizeof *rects;j++)ng_mark(rects[j],band_mask(rects[j][1],rects[j][3]));
 GLNativeGatherRect plan[32];unsigned pixels,gx,gy;unsigned count=gl_native_gather_plan(ng.bounds,ng.dirty,plan,&pixels,&gx,&gy);size_t words=0;
 for(unsigned j=0;j<count;j++){GLNativeGatherRect r=plan[j];words+=(size_t)(3*(r.w/2)+2*(r.w%2))*r.h;for(int y=0;y<r.h;y++)for(int x=0;x<r.w;x++){size_t i=(size_t)(r.y+y)*1024+x+r.x;expected[i]=source[i];ce[i]=colors[i];}}
 glp_timing_enable(1);uint64_t reads0,reads1;glp_readback_timing(&reads0,NULL);assert(glr_native_run_finish(v,rgb));glp_readback_timing(&reads1,NULL);assert(reads1-reads0==1&&ng.bytes==(legacy?pixels*8:words*4));assert(!memcmp(v,expected,n*2)&&!memcmp(rgb,ce,n*4)&&!ng.dirty);
 printf("legacy=%d full=%d pixels=%u bytes=%"PRIu64" reads=%"PRIu64" PASS\n",legacy,full,pixels,ng.bytes,reads1-reads0);
 /* Bad value late in a dirty region must leave every CPU destination intact. */
 int p[]={0,0,3,1};for(int k=0;k<4;k++){int lane=k%2?2:1;unsigned buf=k<2?0:1;uint32_t bad=buf?0x1000000u:0x10000u,good=buf?colors[lane]:source[lane];glBindBuffer(SSBO,ng.surface[buf]);glBufferSubData(SSBO,lane*4,4,&bad);glMemoryBarrier(BUFFER_UPDATE_BARRIER|SHADER_STORAGE_BARRIER);ng_mark(p,1);assert(!glr_native_run_finish(v,rgb));assert(ng.dirty==1&&!memcmp(v,expected,n*2)&&!memcmp(rgb,ce,n*4));glBindBuffer(SSBO,ng.surface[buf]);glBufferSubData(SSBO,lane*4,4,&good);glMemoryBarrier(BUFFER_UPDATE_BARRIER|SHADER_STORAGE_BARRIER);ng.dirty=0;}
 glp_stop();free(v);free(expected);free(source);free(rgb);free(ce);free(colors);
}
int main(void){void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
#define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
#undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R164 packed native gather",0,0,64,48,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 for(int full=0;full<2;full++)for(int legacy=1;legacy>=0;legacy--)check(current,legacy,full);
 p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);puts("R164 full-surface parity and invalid-value rejection PASS");return 0;}

/* Isolated production GP0/DMA + desktop GL test, no proprietary game code.
 * The RAM/port shim supplies only the interfaces used by gpu.c. */
#define _POSIX_C_SOURCE 200809L
#define main old_sdl_main
#include "test_renderer_sdl.c"
#undef main
#include "runtime.h"
#include "pc_options.h"
#include "gpu_window.h"
#include "gl_surface.h"
#include <string.h>
#include <inttypes.h>
uint32_t pc_options;
int pc_full_vertical_look;
void stop(H*h,const char*s,uint32_t v){fprintf(stderr,"unexpected stop %s %08x\n",s,v);h->stopped=1;abort();}
uint32_t readmem(H*h,uint32_t a,unsigned n){assert(n==4);uint32_t v;if(a<RAM_SIZE-3){memcpy(&v,h->ram+a,4);return v;}assert(gpu_read_port(h,a,&v));return v;}
void writemem(H*h,uint32_t a,uint32_t v,unsigned n){assert(n==4);if(a<RAM_SIZE-3){memcpy(h->ram+a,&v,4);return;}assert(gpu_write_port(h,a,v));}
PCVertex pc_vertex_read(H*h,uint32_t a,uint32_t v){(void)h;(void)a;(void)v;return (PCVertex){0};}
static H*h;static uint16_t native[1024*512];static uint32_t ref[960*720],out[960*720],native_rgb[640*480],native_out[640*480];
static uint64_t reads;static int fault;static void(*real_read)(unsigned,ptrdiff_t,ptrdiff_t,void*);
static void counted(unsigned t,ptrdiff_t o,ptrdiff_t n,void*p){real_read(t,o,n,p);reads++;if(fault){((uint32_t*)p)[fault==2?(size_t)n/4-2:0]=0x10000;fault=0;}}
static void*resolve(const char*n){void*p=p_SDL_GL_GetProcAddress(n);if(!strcmp(n,"glGetBufferSubData")){memcpy(&real_read,&p,sizeof p);void(*f)(unsigned,ptrdiff_t,ptrdiff_t,void*)=counted;memcpy(&p,&f,sizeof p);}return p;}
static uint32_t xy(int x,int y){return ((unsigned)y&2047)<<16|((unsigned)x&2047);}
static void g0(uint32_t v){assert(gpu_write_port(h,0x1f801810,v));}
static void g1(uint32_t v){assert(gpu_write_port(h,0x1f801814,v));}
static void setup(void){pc_options=0;gpu_reset(h);uint32_t r=12345;for(unsigned i=0;i<1024*512;i++){r=r*1664525+1013904223;h->vram[i]=r>>16;}g0(0xe3000000);g0(0xe407ffff);pc_options=PC_TRUE_COLOR|PC_WINDOW_3D;g1(0x08000001);g1(0x03000000);g1(0x07000000|(240u<<10));gpu_color_prepare(h);gpu_window_prepare(h,960,720);}
static void dma(const uint32_t*s,unsigned n,int linked){const unsigned a=0x160000;h->dpcr|=0x800;g1(0x04000002);if(linked){for(unsigned i=0;i<n;i++){unsigned p=a+i*8;writemem(h,p,0x01000000|(i+1==n?0xffffff:p+8),4);writemem(h,p+4,s[i],4);}}else{for(unsigned i=0;i<n;i++)writemem(h,a+i*4,s[i],4);assert(gpu_write_port(h,0x1f8010a4,0x10000|n));}assert(gpu_write_port(h,0x1f8010a0,a));assert(gpu_write_port(h,0x1f8010a8,linked?0x01000401:0x01000201));assert(!h->stopped);}
static void scene(int mask,int mode,int linked,int wrap,int full){uint32_t s[]={0xe6000000u|mask,0xe1000200u|(mode<<5),0xe3001405,0xe403c0f0,0xe5000802,0x4a12c3e4,xy(11,12),xy(100,50),xy(12,50),xy(11,12),0x50005000,0x5a7124f0,xy(100,40),0x012345,xy(12,70),0x89abcd,xy(60,8),0x50005000,0x02978431,xy(full?0:18,full?16:20),xy(full?1023:65,full?32:45),0x4a8cf7d0,xy(12,30),xy(120,60),0x50005000};dma(s,sizeof s/4,linked);if(wrap){uint32_t w[]={0x02f37321,xy(1009,510),xy(48,8)};dma(w,3,linked);}}
static void snap(uint32_t*p,uint32_t*q){int w,y;assert(gpu_window_frame(h,p,&w,&y)&&w==960&&y==720);assert(gpu_frame(h,q,&w,&y));}
/* Independent row oracle: each source row is snapshotted, followed by
 * ascending writes with the original destination-mask semantics. */
static void copy_oracle(uint16_t *p,uint32_t *c,int sx,int sy,int dx,int dy,int w,int ht,int width,int height,unsigned mask){
 uint16_t row[8192];uint32_t rgb[8192];assert(w<=8192);
 for(int y=0;y<ht;y++){
  for(int x=0;x<w;x++){size_t i=(size_t)((sy+y)%height)*width+(sx+x)%width;row[x]=p[i];rgb[x]=c[i];}
  for(int x=0;x<w;x++){size_t i=(size_t)((dy+y)%height)*width+(dx+x)%width;if((mask&2)&&(p[i]&0x8000))continue;p[i]=row[x]|((mask&1)?0x8000:0);c[i]=rgb[x];}
 }
}
static void full_copy_grid(GLPContext current,int sx,int sy){
 static const int cases[][6]={
  {20,20,24,20,64,7},{24,20,20,20,64,7}, /* horizontal both directions */
  {20,20,20,23,65,15},{20,23,20,20,65,15}, /* vertical both directions */
  {1008,40,1000,40,44,9},{1000,40,1008,40,44,9}, /* X wrap overlaps */
  {16,508,16,2,41,15},{16,2,16,508,41,15}, /* Y wrap overlaps */
  {1011,507,1020,510,43,17},{1020,510,1011,507,43,17}, /* XY overlap */
  {1011,507,77,92,37,13},{77,92,1011,507,37,13}, /* disjoint wrapped */
  {1023,511,1023,511,1,1},{15,63,1010,64,1024,3}, /* identity/full width */
  {31,499,34,1,7,512},{0,0,0,0,1024,512}, /* full height/full surface */
  {240,450,700,500,79,29},{800,501,900,77,97,37} /* Y wrap disjoint */
 };
 const size_t n=1024u*512u,hn=n*sx*sy;uint16_t *v=malloc(n*2),*ev=malloc(n*2),*p=malloc(hn*2),*ep=malloc(hn*2);uint32_t *rgb=malloc(n*4),*ergb=malloc(n*4),*c=malloc(hn*4),*ec=malloc(hn*4);assert(v&&ev&&p&&ep&&rgb&&ergb&&c&&ec);
 glp_stop();assert(glp_start(resolve,current));glr_enable(1);
 uint32_t seed=0xa1b2c3d4;for(size_t i=0;i<n;i++){seed=seed*1664525u+1013904223u;v[i]=ev[i]=seed>>16;seed=seed*1664525u+1013904223u;rgb[i]=ergb[i]=seed&0xffffffu;}
 for(size_t i=0;i<hn;i++){seed=seed*1664525u+1013904223u;p[i]=ep[i]=seed>>16;seed=seed*1664525u+1013904223u;c[i]=ec[i]=seed&0xffffffu;}
 assert(glr_begin(p,c,sx,sy));unsigned count=0;uint64_t base=reads,blits=glr_native_run_blits();
 for(unsigned mask=0;mask<4;mask++)for(unsigned j=0;j<sizeof cases/sizeof *cases;j++){
  const int *t=cases[j];int32_t q[39]={t[2],t[3],t[4],t[5],0,t[0],t[1]};q[10]=GLH_COLOR;q[18]=mask;q[27]=2;
  assert(glr_native_run_blit(v,rgb,q));count++;assert(reads==base&&glr_native_run_blits()==blits+count);
  copy_oracle(ev,ergb,t[0],t[1],t[2],t[3],t[4],t[5],1024,512,mask);
  copy_oracle(ep,ec,t[0]*sx,t[1]*sy,t[2]*sx,t[3]*sy,t[4]*sx,t[5]*sy,1024*sx,512*sy,mask);
  /* Verify every copy on both complete grids, including offscreen RGB and
   * mask words. First three form an unbroken dependent chain. */
  if(j==0||j==1)continue;
  assert(glr_native_run_finish(v,rgb)&&reads==base+1);assert(glr_sync_cpu());
  assert(!memcmp(v,ev,n*2)&&!memcmp(rgb,ergb,n*4));assert(!memcmp(p,ep,hn*2)&&!memcmp(c,ec,hn*4));base=reads;
 }
 printf("R134 full native/enhanced surfaces: %u copy operations scale=%dx%d, all 16/24-bit words exact\n",count,sx,sy);
 glp_stop();free(v);free(ev);free(p);free(ep);free(rgb);free(ergb);free(c);free(ec);
}

int main(void){h=calloc(1,sizeof*h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
#define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
#undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R131 resident 2D",0,0,960,720,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 unsetenv("HYBRID_GL_NATIVE_RUN");unsetenv("HYBRID_GL_NATIVE_PAIR");unsetenv("HYBRID_GL_NATIVE_2D");unsetenv("HYBRID_GL_NATIVE_FILL");unsetenv("HYBRID_GL_NATIVE_COPY");unsetenv("HYBRID_GL_AUDIT");unsigned cases=0;
 for(int mask=0;mask<4;mask++)for(int mode=0;mode<4;mode++){int linked=mode&1,wrap=mask==3,full=mode==3;glp_stop();setup();scene(mask,mode,linked,wrap,full);snap(ref,native_rgb);memcpy(native,h->vram,sizeof native);gpu_window_release(h);gpu_color_release(h);
 assert(glp_start(resolve,current));glr_enable(1);setup();uint64_t before=reads;scene(mask,mode,linked,wrap,full);assert(glr_native_run_blits()==(wrap?11:7));assert(reads==before);if(mask==2&&mode==1)fault=1;snap(out,native_out);assert(!fault);assert(!memcmp(native,h->vram,sizeof native));assert(!memcmp(ref,out,sizeof ref));assert(!memcmp(native_rgb,native_out,sizeof native_rgb));uint64_t rr=0;glr_native_run_stats(NULL,NULL,NULL,&rr);assert(rr==(mask==2&&mode==1));printf("mask=%d blend=%d linked=%d wrap=%d fullwidth=%d GPU commands=%d replay=%"PRIu64" exact=1\n",mask,mode,linked,wrap,full,wrap?11:7,rr);cases++;gpu_window_release(h);gpu_color_release(h);}
 /* A full-width clear completely covers two fresh 16-row bands. No native
  * band upload or intermediate gather is needed; direct read is authoritative. */
 assert(glp_start(resolve,current));glr_enable(1);setup();uint64_t upload=0,base=reads;
 uint32_t clear[]={0xe6000003,0x02a98765,xy(0,32),xy(1023,32)};dma(clear,4,1);
 glr_native_upload_stats(NULL,&upload);assert(upload==0&&reads==base&&glr_native_run_blits()==1);
 uint16_t pixel=(0x65>>3)|((0x87>>3)<<5)|((0xa9>>3)<<10);g0(0xc0000000);g0(xy(0,32));g0(xy(2,1));uint32_t val=0;assert(gpu_read_port(h,0x1f801810,&val));assert(val==((uint32_t)pixel|(uint32_t)pixel<<16)&&reads==base+1);puts("full band overwrite: 0 native upload bytes; explicit guest read exact");gpu_window_release(h);gpu_color_release(h);glp_stop();
 /* Split Gouraud strip at a color/vertex boundary across two DMA runs. */
 uint32_t a[]={0xe1000200,0x5a112233,xy(10,20),0xabcdef,xy(40,60),0x556677};uint32_t b[]={xy(90,40),0x123456,xy(10,20),0x50005000};
 setup();dma(a,6,0);dma(b,4,1);snap(ref,native_rgb);memcpy(native,h->vram,sizeof native);gpu_window_release(h);gpu_color_release(h);
 assert(glp_start(resolve,current));glr_enable(1);setup();base=reads;dma(a,6,0);dma(b,4,1);assert(reads==base&&glr_native_run_blits()==3);snap(out,native_out);assert(!memcmp(native,h->vram,sizeof native)&&!memcmp(ref,out,sizeof ref)&&!memcmp(native_rgb,native_out,sizeof native_rgb));puts("split DMA Gouraud strip: 3 GPU segments, no intermediate gather, exact");gpu_window_release(h);gpu_color_release(h);
 /* Source written on the GPU, followed by two dependent disjoint copies.
  * Include destination mask, same-band copy, overlap and wrap now resident. */
 for(int m=0;m<4;m++)for(int fallback=0;fallback<2;fallback++){
  uint32_t t[]={0x02ac8721,xy(16,16),xy(48,24),0xe6000000u|m,0x80000000,xy(16,16),xy(80,16),xy(48,24),0x80000000,xy(80,16),xy(16,88),xy(48,24),0x80000000,xy(16,88),xy(fallback?24:96,fallback?88:128),xy(48,24),0x80000000,xy(fallback?1010:96,fallback?510:128),xy(144,96),xy(32,8)};
  glp_stop();setup();dma(t,sizeof t/4,m&1);snap(ref,native_rgb);memcpy(native,h->vram,sizeof native);gpu_window_release(h);gpu_color_release(h);
  assert(glp_start(resolve,current));glr_enable(1);setup();base=reads;dma(t,sizeof t/4,m&1);assert(glr_native_run_blits()==5);assert(reads==base);if(m==1)fault=1;snap(out,native_out);assert(!fault);assert(!memcmp(native,h->vram,sizeof native)&&!memcmp(ref,out,sizeof ref)&&!memcmp(native_rgb,native_out,sizeof native_rgb));printf("copy chain mask=%d overlap/wrap=%d exact; GPU commands=%"PRIu64"\n",m,fallback,glr_native_run_blits());gpu_window_release(h);gpu_color_release(h);
 }
 /* R133 sparse gather: blended first band detects partial commit on replay. */
 for(int bad=0;bad<2;bad++){
  uint32_t t[]={0x02947856,xy(32,1),xy(32,3),0xe1000200,0x42c09237,xy(32,2),xy(63,2),0x02aabbcc,xy(32,500),xy(32,4)};
  glp_stop();setup();dma(t,sizeof t/4,bad);snap(ref,native_rgb);memcpy(native,h->vram,sizeof native);gpu_window_release(h);gpu_color_release(h);
  assert(glp_start(resolve,current));glr_enable(1);setup();base=reads;dma(t,sizeof t/4,bad);assert(glr_native_run_blits()==3&&reads==base);
  uint64_t ub=0,ua=0,bytes=0,runs=0,replays=0;glr_native_upload_stats(NULL,&ub);
  if(bad)fault=2;gpu_native_sync(h);assert(!fault&&reads==base+1);glr_native_upload_stats(NULL,&ua);glr_native_run_stats(NULL,&runs,&bytes,&replays);
  assert(ub==ua&&bytes==32u*7u*8u&&runs==(unsigned)!bad&&replays==(unsigned)bad);
  snap(out,native_out);assert(!memcmp(native,h->vram,sizeof native)&&!memcmp(ref,out,sizeof ref)&&!memcmp(native_rgb,native_out,sizeof native_rgb));
  printf("R133 sparse gather: %"PRIu64" bytes versus 5888 (R157); gap upload=0; last-word fault=%d replay=%"PRIu64" exact\n",bytes,bad,replays);
  gpu_window_release(h);gpu_color_release(h);
 }
 /* R158: widely separated horizontal spans and vertical bands. */
 for(int bad=0;bad<2;bad++){
  uint32_t t[]={0x02aabbcc,xy(16,3),xy(16,3),0x02dd6622,xy(960,497),xy(32,5)};
  glp_stop();setup();dma(t,6,bad);snap(ref,native_rgb);memcpy(native,h->vram,sizeof native);gpu_window_release(h);gpu_color_release(h);
  assert(glp_start(resolve,current));glr_enable(1);setup();base=reads;dma(t,6,bad);assert(reads==base);if(bad)fault=2;gpu_native_sync(h);assert(!fault&&reads==base+1);
  uint64_t bytes=0,replays=0;glr_native_run_stats(NULL,NULL,&bytes,&replays);assert(bytes==(16u*3u+32u*5u)*8u&&replays==(unsigned)bad);
  snap(out,native_out);assert(!memcmp(native,h->vram,sizeof native)&&!memcmp(ref,out,sizeof ref)&&!memcmp(native_rgb,native_out,sizeof native_rgb));
  printf("R158 separated rectangles: %"PRIu64" bytes, R157 148352 bytes, fault=%d exact\n",bytes,bad);gpu_window_release(h);gpu_color_release(h);
 }
 for(int axes=1;axes<=3;axes++){
  uint32_t t[]={0xe6000003,0x023678ab,xy(axes&1?1008:16,axes&2?510:16),xy(48,8)};
  glp_stop();setup();g1(0x05000000|1000u|(500u<<10));dma(t,4,axes&1);snap(ref,native_rgb);memcpy(native,h->vram,sizeof native);gpu_window_release(h);gpu_color_release(h);
  assert(glp_start(resolve,current));glr_enable(1);setup();g1(0x05000000|1000u|(500u<<10));base=reads;dma(t,4,axes&1);assert(reads==base&&glr_native_run_blits()==(axes==3?4:2));snap(out,native_out);assert(!memcmp(native,h->vram,sizeof native)&&!memcmp(ref,out,sizeof ref)&&!memcmp(native_rgb,native_out,sizeof native_rgb));
  printf("R133 wrap axes=%d GPU pieces=%"PRIu64" no intermediate readback; exact\n",axes,glr_native_run_blits());gpu_window_release(h);gpu_color_release(h);
 }
 /* Explicit native run opt-out retains the legacy path and exact output. */
 glp_stop();setup();scene(0,0,0,0,0);snap(ref,native_rgb);memcpy(native,h->vram,sizeof native);gpu_window_release(h);gpu_color_release(h);
 setenv("HYBRID_GL_NATIVE_RUN","0",1);assert(glp_start(resolve,current));glr_enable(1);setup();scene(0,0,0,0,0);assert(glr_native_run_blits()==0);snap(out,native_out);assert(!memcmp(native,h->vram,sizeof native)&&!memcmp(ref,out,sizeof ref)&&!memcmp(native_rgb,native_out,sizeof native_rgb));puts("explicit native opt-out: zero native GPU blits, exact pixels");gpu_window_release(h);gpu_color_release(h);unsetenv("HYBRID_GL_NATIVE_RUN");
 /* Disable only copy acceleration: preserve old ordered CPU-native path. */
 uint32_t copy_off[]={0xe6000003,0x80000000,xy(1012,505),xy(1020,510),xy(40,16)};
 glp_stop();setup();g1(0x05000000|1000u|(500u<<10));dma(copy_off,5,1);snap(ref,native_rgb);memcpy(native,h->vram,sizeof native);gpu_window_release(h);gpu_color_release(h);
 setenv("HYBRID_GL_NATIVE_COPY","0",1);assert(glp_start(resolve,current));glr_enable(1);setup();g1(0x05000000|1000u|(500u<<10));dma(copy_off,5,1);assert(!glr_native_run_blits());snap(out,native_out);assert(!memcmp(native,h->vram,sizeof native)&&!memcmp(ref,out,sizeof ref)&&!memcmp(native_rgb,native_out,sizeof native_rgb));gpu_window_release(h);gpu_color_release(h);unsetenv("HYBRID_GL_NATIVE_COPY");puts("explicit copy opt-out: zero native GPU blits, exact pixels");
 full_copy_grid(current,1,2);full_copy_grid(current,3,2);
 glp_stop();free(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);printf("PASS %u mixed cases plus split strip, full band clear and 8 copy-chain cases\n",cases);return 0;}

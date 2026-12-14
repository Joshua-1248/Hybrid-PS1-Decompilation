/* Production GP0/DMA2 audit; same source also builds against R35. */
#define _POSIX_C_SOURCE 200809L
#define R35_TEST_EMBEDDED 1
#include "test_r33_gl.c"
#undef R35_TEST_EMBEDDED
#include <time.h>
#include <unistd.h>
#include "quicksave.h"
#ifndef R35_BASE
#include "gl_readback_plan.h"
#endif
static double sec(void){struct timespec t;assert(!clock_gettime(CLOCK_MONOTONIC,&t));return t.tv_sec+t.tv_nsec*1e-9;}
#define DMA 0x1f8010a0u
#define GP1 0x1f801814u
static uint32_t words[1024];static unsigned nw;
static void emit(uint32_t v){assert(nw<1024);words[nw++]=v;}
static void q(int mode,int raw,int semi,int shade,int mask,int x,int y,int variant){
 unsigned tp=10|(1<<4)|((semi<0?0:semi)<<5)|((mode<0?0:mode)<<7);
 emit(0xe1000200u|tp);emit(0xe6000000u|(unsigned)mask);emit(0xe2000000u|(variant==2?0x68c63u:0));
 unsigned cmd=0x28u|(mode>=0?4u:0u)|(raw?1u:0u)|(semi>=0?2u:0u)|(shade?16u:0u);
 const uint32_t cols[4]={0x6387cd,0xf02913,0x19ff90,0x6a31de};const unsigned uv[4]={0x0203,0xee19,0x31ec,0xefea};
 int xx[4]={x,x+80,x,x+80},yy[4]={y,y,y+80,y+80};
 if(variant==1){xx[3]=x+4;yy[3]=y+5;}if(variant==3){xx[3]=x+79;yy[3]=y+1;}
 emit(cmd<<24|cols[0]);for(int i=0;i<4;i++){if(i&&shade)emit(cols[i]);emit(xy(xx[i],yy[i]));if(mode>=0)emit(uv[i]|(i==0?((480u<<6)|8u)<<16:i==1?tp<<16:0));}
}
static void fill(int x,int y,int w,int ht){emit(0x02004080);emit(xy(x,y));emit(xy(w,ht));}
static void ww(uint32_t a,uint32_t v){writemem(h,a,v,4);assert(!h->stopped);}
/* Deliberately split GP0 packets across linked-list nodes. Also exercise
 * contiguous block DMA. Both use real guest memory and port writes. */
static void dma(int linked,int bad){
 const uint32_t base=0x160000;ww(0x1f8010f0,0x800);ww(0x1f8010f4,0x00840000);ww(GP1,0x04000002);
 if(linked){unsigned pos=0,node=0;while(pos<nw){unsigned n=nw-pos;if(n>17)n=17;uint32_t a=base+node*128;
 uint32_t next=pos+n==nw?(bad?0x600000:0xffffff):a+128;
 ww(a,(n<<24)|next);for(unsigned j=0;j<n;j++)ww(a+4+4*j,words[pos+j]);pos+=n;node++;}
 ww(DMA,base);writemem(h,DMA+8,0x01000401,4);
 }else{for(unsigned i=0;i<nw;i++)ww(base+4*i,words[i]);ww(DMA,base);ww(DMA+4,0x10000u|nw);writemem(h,DMA+8,0x01000201,4);}
 if(bad){assert(h->stopped);assert(h->gpu_dma[2]&0x01000000);}else{assert(!h->stopped);assert(!(h->gpu_dma[2]&0x01000000));assert(h->dicr==0x84840000);assert(h->irq_status&8);}
 nw=0;
}
static void scene(int f){nw=0;fill(0,0,320,240);for(int j=0;j<12;j++)q(j%3,j%2,j%5-1,1,0,(j%4)*78,(j/4)*76,(f+j)%3==0?2:0);}
static void warm(void){prep(2026);h->stopped=0;for(int i=0;i<8;i++){scene(i);dma(1,0);}}
static uint64_t audit_bench(int usegl){double rates[3];uint64_t result=0;enum{N=60};for(int rep=0;rep<3;rep++){
 warm();double start=sec();for(int i=0;i<N;i++){scene(i);dma(1,0);}double elapsed=sec()-start;rates[rep]=N/elapsed;uint64_t v=hash(h->vram,sizeof h->vram);if(rep)assert(result==v);result=v;
 printf("%s DMA synthetic rep=%d frames=%d seconds=%.6f fps=%.3f ms=%.3f hash=%016"PRIx64"\n",usegl?"GL":"CPU",rep,N,elapsed,rates[rep],elapsed*1000/N,v);}
 for(int i=0;i<3;i++)for(int j=i+1;j<3;j++)if(rates[i]>rates[j]){double t=rates[i];rates[i]=rates[j];rates[j]=t;}
 printf("%s DMA median %.3f FPS %.3f ms/frame\n",usegl?"GL":"CPU",rates[1],1000/rates[1]);return result;
}
static uint64_t expected_dma[16];static uint32_t expected_env[16][6],expected_status[16];
static void cases(int usegl){
 for(int i=0;i<16;i++){
  h->stopped=0;prep(4000+i);nw=0;
  /* same previously verified mode, many packets and changing env state */
  for(int j=0;j<9;j++)q(j%3,j%2,j%5-1,1,0,(j%3)*65,(j/3)*55,j%3==0?2:0);
  switch(i){
   case 0:break;
   case 1:fill(16,16,80,80);break;
   case 2:emit(0xa0000000);emit(xy(640,258));emit(xy(2,1));emit(0x12345678);break;
   case 3:emit(0x80000000);emit(xy(0,0));emit(xy(640,256));emit(xy(80,80));break;
   case 4:emit(0x600000ff);emit(xy(16,16));emit(xy(80,80));break;
   case 5:emit(0x400000ff);emit(xy(0,0));emit(xy(80,80));break;
   case 6:emit(0x480000ff);emit(xy(0,0));emit(xy(80,80));emit(xy(16,30));emit(0x50005000);break;
   case 7: q(1,0,1,1,3,12,10,1);break; /* mode may require first-use oracle */
   case 8: q(0,0,1,1,0,640,256,0);break; /* same texture page feedback: CPU */
   case 9: q(-1,0,-1,0,0,640,256,0);break; /* writes texture later sampled */
   case 10: emit(0xe3000000|20|(20<<10));emit(0xe5000000|3|(4<<11));break;
   case 11: q(0,0,1,1,0,10,10,3);break; /* skinny second triangle */
   case 12: emit(0xe6000003);emit(0x0200ff00);emit(xy(0,0));emit(xy(16,16));break;
   case 13: emit(0x1f000000);break;
   case 14:break; /* bad next pointer after valid draws */
   case 15:break; /* invalid command after valid draws */
  }
  if(i==15)emit(0xf0000000);else if(i!=14)for(int j=0;j<5;j++)q(j%3,j%2,j%5-1,1,0,j*25,j*15,0);
  dma(i!=1,i>=14);uint64_t v=hash(h->vram,sizeof h->vram);
  if(usegl){if(v!=expected_dma[i])fprintf(stderr,"DMA case %d mismatch\n",i);assert(v==expected_dma[i]);assert(!memcmp(expected_env[i],h->gpu_env,sizeof h->gpu_env));assert(expected_status[i]==h->gpu_status);}else{expected_dma[i]=v;memcpy(expected_env[i],h->gpu_env,sizeof h->gpu_env);expected_status[i]=h->gpu_status;}
 }
 h->stopped=0;printf("%s DMA boundary cases 16 PASS\n",usegl?"GL":"CPU");
}
/* Exact byte comparisons at DMA return, subsequent guest read, partial
 * packet continuation, dependency chains and queue capacity boundaries. */
static uint16_t exact[6][1024*512];static uint32_t exact_read[6];
static void flat_tri(int x,int y,int w,int ht){emit(0x2000a0f0);emit(xy(x,y));emit(xy(x+w,y));emit(xy(x,y+ht));}
static void flat_quad(int x,int y,int w,int ht){emit(0x2800a0f0);emit(xy(x,y));emit(xy(x+w,y));emit(xy(x,y+ht));emit(xy(x+w,y+ht));}
static void extended(int usegl){
 /* Warm flat and mask modes before exercising verified-only transactions. */
 prep(9122);nw=0;emit(0xe6000000);flat_tri(0,0,80,80);flat_tri(20,20,80,80);q(1,0,1,1,3,12,10,0);dma(1,0);
 for(int i=0;i<6;i++){
  prep(8000+i);nw=0;emit(0xe6000000);uint32_t read=0;
  switch(i){
   case 0: /* Verified standalone triangles, odd/even widths. */
    for(int j=0;j<19;j++)flat_tri(j*11,j*4,80+j%2,80+j%3);
    break;
   case 1: /* Two very large quads exceed the cumulative pixel cap. */
    flat_quad(0,0,900,500);flat_quad(7,3,900,500);break;
   case 2: /* Prior queued draw becomes a texture and CLUT source. */
    flat_tri(640,256,90,90);flat_tri(128,400,250,90);
    q(0,0,-1,1,0,0,0,0);q(1,1,2,1,0,50,40,0);break;
   case 3: /* Read transfer begins after queued draws. */
    for(int j=0;j<5;j++)flat_tri(j*11,j*4,80,80);
    emit(0xc0000000);emit(xy(20,20));emit(xy(2,1));break;
   case 4: /* DMA exits with unfinished packet; finish via GP0 MMIO. */
    for(int j=0;j<5;j++)flat_tri(j*11,j*4,80,80);
    emit(0x200000ff);emit(xy(0,0));emit(xy(80,0));break;
   case 5: /* Overlapping masked draws across packets. */
    for(int j=0;j<8;j++)q(1,0,1,1,3,j*7,j*6,j%2);
    break;
  }
  dma(1,0);if(i==3){assert(h->gpu_transfer==2);read=readmem(h,0x1f801810,4);assert(!h->gpu_transfer);}if(i==4){assert(h->gpu_need);g0(xy(0,80));assert(!h->gpu_need);}
  if(usegl){assert(!memcmp(exact[i],h->vram,sizeof h->vram));assert(read==exact_read[i]);}else{memcpy(exact[i],h->vram,sizeof h->vram);exact_read[i]=read;}
 }
 puts(usegl?"GL extended exact DMA comparisons: 6 PASS":"CPU extended exact DMA comparisons: 6 PASS");
}
static void (*real_read)(unsigned,ptrdiff_t,ptrdiff_t,void*);static int inject,corrupt;static ptrdiff_t injected_bytes;static unsigned dispatches,injected_dispatches;
static void (*real_dispatch)(unsigned,unsigned,unsigned);
static void counted_dispatch(unsigned x,unsigned y,unsigned z){dispatches++;real_dispatch(x,y,z);}
static void injected_read(unsigned t,ptrdiff_t o,ptrdiff_t n,void*p){if(inject){inject=0;injected_bytes=n;injected_dispatches=dispatches;real_read(0,o,n,p);}else {real_read(t,o,n,p);if(corrupt&&dispatches>=9){((uint32_t*)p)[0]^=1;corrupt=0;}}dispatches=0;}
static void *resolve(const char*n){void*p=p_SDL_GL_GetProcAddress(n);if(!strcmp(n,"glGetBufferSubData")){memcpy(&real_read,&p,sizeof p);void(*f)(unsigned,ptrdiff_t,ptrdiff_t,void*)=injected_read;memcpy(&p,&f,sizeof p);}else if(!strcmp(n,"glDispatchCompute")){memcpy(&real_dispatch,&p,sizeof p);void(*f)(unsigned,unsigned,unsigned)=counted_dispatch;memcpy(&p,&f,sizeof p);}return p;}
#ifndef R35_BASE
static void plan_test(void){
 uint32_t rng=9123;
 for(unsigned t=0;t<1000;t++){
  GLPrimitive jobs[GLP_BATCH_MAX]={0};GLPReadRect plan[GLP_BATCH_MAX]={0};unsigned n=t%GLP_BATCH_MAX+1;size_t input_words=0,merged=0;uint8_t needed[64][128]={{0}},covered[64][128]={{0}};unsigned bands=0;
  for(unsigned j=0;j<n;j++){int32_t*p=jobs[j].p;rng=rng*1664525u+1013904223u;p[0]=(rng>>16)%96;rng=rng*1664525u+1013904223u;p[1]=(rng>>16)%48;rng=rng*1664525u+1013904223u;p[2]=1+(rng>>16)%32;rng=rng*1664525u+1013904223u;p[3]=1+(rng>>16)%16;input_words+=(size_t)((p[2]+1)/2)*p[3];
   for(int y=p[1];y<p[1]+p[3];y++){bands|=1u<<(y/16);for(int x=p[0];x<p[0]+p[2];x++)needed[y][x]=1;}}
  unsigned nr=glp_readback_plan(jobs,n,plan,&merged);assert(nr>0&&nr<=n&&merged<=input_words);size_t off=0;
  for(unsigned j=0;j<nr;j++){GLPReadRect r=plan[j];assert(r.offset==(int32_t)off&&r.x>=0&&r.y>=0&&r.x+r.w<=128&&r.y+r.h<=64);off+=glp_rect_words(r);
   for(int y=r.y;y<r.y+r.h;y++){assert(bands&(1u<<(y/16)));for(int x=r.x;x<r.x+r.w;x++)covered[y][x]=1;}}
  assert(off==merged);for(int y=0;y<64;y++)for(int x=0;x<128;x++)assert(!needed[y][x]||covered[y][x]);
 }
 puts("1000 deterministic merged-readback plans: coverage, band containment, packed offsets and nonincreasing size PASS");
}
#endif
static void live_save(void){
 warm();h->pc=0x80010000;char path[]="/tmp/hybrid-r36-gl-save-XXXXXX",msg[160];int fd=mkstemp(path);assert(fd>=0);close(fd);
 uint64_t saved=hash(h->vram,sizeof h->vram);assert(quicksave_write(h,path,msg,sizeof msg));scene(9);dma(1,0);uint64_t next=hash(h->vram,sizeof h->vram);
 /* Dirty GPU-resident textures and destination, then restore old CPU VRAM. */
 nw=0;fill(640,256,256,128);fill(0,0,320,240);q(1,0,1,1,3,20,20,0);dma(1,0);assert(hash(h->vram,sizeof h->vram)!=saved);
 assert(quicksave_load(h,path,msg,sizeof msg));assert(hash(h->vram,sizeof h->vram)==saved);scene(9);dma(1,0);assert(hash(h->vram,sizeof h->vram)==next);unlink(path);assert(glp_available());puts("Active GL quicksave/restore: VRAM and next DMA frame identical PASS");
}
#ifdef R105_TEST_EMBEDDED
int r36_fixture_main(void){
#else
int main(void){
#endif
 #ifndef R35_BASE
 plan_test();
 #endif
 h=calloc(1,sizeof *h);assert(h);cases(0);extended(0);uint64_t cpu=audit_bench(0);
 void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));
 SDL_Window*w=p_SDL_CreateWindow("R36 DMA",0,0,64,48,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 assert(glp_start(resolve,current));warm();cases(1);extended(1);live_save();glp_stop();assert(glp_start(resolve,current));assert(audit_bench(1)==cpu);
 uint64_t g,c,f,u,uc,rb,hit,b,reads;glp_stats(&g,&c,&f);glp_transfer_stats(&u,&uc,&rb,&hit);glp_batch_stats(&b,&reads);assert(!f&&g>0&&b>0);
 printf("DMA benchmark gpu=%"PRIu64" checks=%"PRIu64" batches=%"PRIu64" reads=%"PRIu64" upload=%"PRIu64" readback bytes=%"PRIu64"\n",g,c,b,reads,u,rb);
 #ifndef R35_BASE
 assert(reads<(g+c)/3); /* greater than two triangles per read on average */
 uint64_t gathered,saved,checks;glp_gather_stats(&gathered,&saved,&checks);printf("Gathered batches=%"PRIu64" additional readback bytes saved=%"PRIu64" first-use checks=%"PRIu64"\n",gathered,saved,checks);assert(gathered>0&&saved>0&&checks==1);
 #endif
 /* GL error after prior verified draws have queued: original CPU replay
  * must recover all preceding draws and preserve later environment state. */
 glp_stop();assert(glp_start(resolve,current));warm();inject=1;cases(1);assert(!inject&&!glp_available());glp_stats(&g,&c,&f);assert(f==1);
 #ifndef R35_BASE
 assert(injected_dispatches>=8); /* an actual multi-packet batch, not a single draw */
 #endif
 printf("Injected readback size=%td bytes after %u dispatches\n",injected_bytes,injected_dispatches);puts("Injected GL readback failure: full VRAM, env and status replay PASS");
 #ifndef R35_BASE
 glp_stop();warm();uint64_t expected_warm=hash(h->vram,sizeof h->vram);
 assert(glp_start(resolve,current));corrupt=1;warm();assert(!corrupt&&!glp_available());glp_stats(&g,&c,&f);assert(f==1&&hash(h->vram,sizeof h->vram)==expected_warm);puts("Corrupted first gather: CPU parity gate and full VRAM recovery PASS");
 #endif
 glp_stop();p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);free(h);return 0;
}

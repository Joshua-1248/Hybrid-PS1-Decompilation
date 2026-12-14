/* Retail-independent direct GL regression, including the backend to instrument
 * only the ordered batch's uploads rather than unrelated texture transfers. */
#define _POSIX_C_SOURCE 200809L
#include <assert.h>
#include <dlfcn.h>
#include <inttypes.h>
#include "../new/gl_primitives.c"
#define main renderer_fixture_main
#include "test_renderer_sdl.c"
#undef main
static unsigned bound, stores, subs, populated;
static void (*real_bind)(unsigned,unsigned);
static void (*real_data)(unsigned,ptrdiff_t,const void*,unsigned);
static void (*real_sub)(unsigned,ptrdiff_t,ptrdiff_t,const void*);
static void trace_bind(unsigned t,unsigned b){if(t==SSBO)bound=b;real_bind(t,b);}
static void trace_data(unsigned t,ptrdiff_t n,const void*p,unsigned u){if(t==SSBO&&bound&&bound==pb.buffer){stores++;populated+=p!=NULL;}real_data(t,n,p,u);}
static void trace_sub(unsigned t,ptrdiff_t o,ptrdiff_t n,const void*p){if(t==SSBO&&bound&&bound==pb.buffer)subs++;real_sub(t,o,n,p);}
static void *resolve(const char*n){void*p=p_SDL_GL_GetProcAddress(n);
#define TRACE(name,real,trace) if(!strcmp(n,name)){memcpy(&real,&p,sizeof p);__typeof__(&trace) f=trace;memcpy(&p,&f,sizeof p);}
 TRACE("glBindBuffer",real_bind,trace_bind)
 TRACE("glBufferData",real_data,trace_data)
 TRACE("glBufferSubData",real_sub,trace_sub)
#undef TRACE
 return p;}
static void dbits(int32_t*p,double d){uint64_t u;memcpy(&u,&d,8);p[0]=(uint32_t)u;p[1]=(uint32_t)(u>>32);}
static void fbits(int32_t*p,float f){memcpy(p,&f,4);}
static GLHighPrimitive job(int s,int j,int depth,int blend){
 GLHighPrimitive a={0};int32_t*p=a.p;int x=3*s,y=5*s,w=98*s,h=78*s;
 p[0]=x;p[1]=y;p[2]=w+1;p[3]=h+1;
 int xx[]={x,x+w,x},yy[]={y,y,y+h};
 for(int i=0;i<3;i++){p[4+2*i]=xx[i]*256;p[5+2*i]=yy[i]*256;p[19+i*5]=96+(j%7)*8;p[20+i*5]=128+i*16;p[21+i*5]=96+i*32;p[22+i*5]=i==1?127:0;p[23+i*5]=i==2?127:0;double z=.125+((j+i)%5)*.0625;dbits(p+40+2*i,z);fbits(p+46+i,(float)z);}
 p[10]=GLP_TEXTURED|GLP_GOURAUD|GLH_COLOR|((j%4)?GLP_SEMI:0);p[11]=640;p[12]=256;p[13]=2;p[14]=blend;p[34]=p[35]=s;p[49]=256;p[39]=depth;double inv=1.0/(256.0*256*w*h);dbits(p+36,inv);fbits(p+38,(float)inv);return a;
}
static uint16_t *vref,*eref;static uint32_t *rgbref,*ergbref;
static int native_pack_ab;
static void run(GLPContext current,int legacy,int depth,int scale,int layers,int blend){
 int old_upload=legacy&&!native_pack_ab;
 if(old_upload)setenv("HYBRID_GL_BATCH_UPLOAD","0",1);else unsetenv("HYBRID_GL_BATCH_UPLOAD");
 if(native_pack_ab){if(legacy)setenv("HYBRID_GL_PACK_NATIVE_READBACK","0",1);else unsetenv("HYBRID_GL_PACK_NATIVE_READBACK");}
 assert(glp_start(resolve,current));glr_enable(1);glr_pair_batch_enable(1);
 size_t n=1024u*512u,en=n*scale*scale;
 uint16_t*v=malloc(n*2),*e=malloc(en*2);uint32_t*rgb=malloc(n*4),*ergb=malloc(en*4);assert(v&&rgb&&e&&ergb);
 for(size_t i=0;i<n;i++){v[i]=0x4210;rgb[i]=0x808080;}
 for(int y=256;y<384;y++)for(int x=640;x<768;x++)v[y*1024+x]=(x+y)%11==0?0:((x+y)%3?0x83ff:0x7c1f);
 for(size_t i=0;i<en;i++){e[i]=0x4210;ergb[i]=0x808080;}
 assert(glr_begin(e,ergb,scale,scale));stores=subs=populated=0;uint64_t b0=depth?pb.depth_batches:pb.batches,t0=depth?pb.depth_triangles:pb.triangles;
 int64_t bias[3]={0};int32_t fixed[11]={0};glr_dma_begin();
 for(int j=0;j<layers;j++){GLHighPrimitive a=job(scale,j,depth,blend),native=job(1,j,depth,blend);if(depth)assert(glr_depth_draw(v,&a,bias,0,0));else assert(glr_native_pair_draw(v,rgb,&native,bias,0,0,fixed,&a,bias,0,0));}
 glr_dma_end();if(!depth)assert(glr_native_run_finish(v,rgb));assert(glr_sync_cpu());assert(!glr_pair_faulted());
 uint64_t batches=(depth?pb.depth_batches:pb.batches)-b0,tri=(depth?pb.depth_triangles:pb.triangles)-t0;
 assert(batches>0&&tri==(unsigned)layers);assert(stores==batches);assert(old_upload?(subs==2*batches&&populated==0):(subs==0&&populated==batches));
 if(native_pack_ab){assert(!depth&&!!ng.gather_packed==!legacy&&ng.runs==1);printf("packed native A/B legacy=%d bytes=%"PRIu64" ",legacy,ng.bytes);}
 size_t changed=0;for(size_t i=0;i<en;i++)changed+=e[i]!=0x4210;assert(changed>0);
 if(legacy){vref=malloc(n*2);rgbref=malloc(n*4);eref=malloc(en*2);ergbref=malloc(en*4);assert(vref&&rgbref&&eref&&ergbref);memcpy(vref,v,n*2);memcpy(rgbref,rgb,n*4);memcpy(eref,e,en*2);memcpy(ergbref,ergb,en*4);}else{assert(!memcmp(vref,v,n*2)&&!memcmp(rgbref,rgb,n*4)&&!memcmp(eref,e,en*2)&&!memcmp(ergbref,ergb,en*4));free(vref);free(rgbref);free(eref);free(ergbref);}
 printf("depth=%d scale=%d layers=%d blend=%d legacy=%d batches=%"PRIu64" data=%u sub=%u populated=%u PASS\n",depth,scale,layers,blend,legacy,batches,stores,subs,populated);fflush(stdout);
 glp_stop();free(v);free(rgb);free(e);free(ergb);
}
int main(void){void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
#define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
#undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R162 direct upload",0,0,64,48,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 native_pack_ab=getenv("HYBRID_TEST_NATIVE_PACK_AB")!=NULL;int counts[]={1,32,33};for(int depth=0;depth<(native_pack_ab?1:2);depth++)for(int j=0;j<3;j++)for(int legacy=1;legacy>=0;legacy--)run(current,legacy,depth,1+j%2,counts[j],j);
 p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);puts(native_pack_ab?"R164 three paired full-surface native pack A/B comparisons PASS":"R162 six direct full-surface A/B comparisons PASS");return 0;}

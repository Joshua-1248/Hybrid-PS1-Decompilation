/* R142: clipped room UVs against independent perspective interpolation,
 * GPU snapshot restoration after live rendering, and mounted-disc reuse. */
#define R106_TEST_EMBEDDED
#include "test_r106_corrected_batch.c"
#undef R106_TEST_EMBEDDED
#include "geometry_projection.h"
#include "vertex_cache.h"
#include "gl_surface.h"
#include <sys/stat.h>
extern int cdrom_asset_available(H*,const char*);
static void texture_scene(int offset){
 setup(PC_TRUE_COLOR,960,720);pc_true_3d=1;
 g0(0xe6000000);g0(0xe3000000);g0(0xe4000000|319|(239<<10));g0(0xe5000000);g0(0xe2000000);
 g0(0xa0000000);g0(xy(640,0));g0(xy(64,64));
 for(int y=0;y<64;y++)for(int x=0;x<64;x+=2){unsigned a=0x4000|(x&31)|((x>>5)<<5),b=0x4000|((x+1)&31)|(((x+1)>>5)<<5);g0(a|(b<<16));}
 unsigned p=0x160000;writemem(h,p,0x0cffffff,4);vertex_put(h,p,(PCVertex){0,0,PC_GEOMETRY_FULL_ROOM_LINK,0x0cffffff});
 const int x[]={-37+offset,80+offset,-37+offset,80+offset},y[]={20,20,220,220};
 for(int i=0;i<4;i++){unsigned a=p+8+12*i;writemem(h,a-4,0x808080|(i?0:0x3e000000),4);writemem(h,a,0,4);vertex_put(h,a,(PCVertex){x[i]*100.0,y[i]*100.0,PC_GEOMETRY_NEAR_Z_BASE+100,0});writemem(h,a+4,(i&1?63:0)|(i&2?63<<8:0)|(i==1?0x10a<<16:0),4);}
 writemem(h,0x1f8010f0,0x800,4);g1(0x04000002);writemem(h,0x1f8010a0,p,4);writemem(h,0x1f8010a8,0x01000401,4);assert(!h->stopped);
 snapshot(actual_frame,960,720);
 unsigned n=0,bad=0;for(int j=90;j<600;j+=37)for(int i=6;i<3*(70+offset);i++){double t=((i+.5)/3.0+37-offset)*63/117.0;int u=(int)(t+.5);double d=t+.5-u;if(d<.01||d>.99)continue;unsigned v=actual_frame[j*960+i]&0xffffff;unsigned ex=((u&31)*8u<<16)|((u>>5)*8u<<8)|128u;n++;bad+=v!=ex;}
 printf("clipped texture offset=%d samples=%u mismatches=%u GPU depth draws=%"PRIu64"\n",offset,n,bad,glr_depth_draws());fflush(stdout);assert(n>1000&&!bad);
}
int main(void){h=calloc(1,sizeof*h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
#define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
#undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R142 restore texture",0,0,960,720,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 for(int i=0;i<3;i++){glp_stop();texture_scene(i);memcpy(expected_frame,actual_frame,sizeof expected_frame);memcpy(expected_vram,h->vram,sizeof expected_vram);assert(glp_start(count_resolve,current));glr_enable(1);texture_scene(i);assert(glr_depth_draws()>0);assert(!memcmp(expected_frame,actual_frame,sizeof expected_frame)&&!memcmp(expected_vram,h->vram,sizeof expected_vram));}
 char root[]="/tmp/r142-disc-XXXXXX",game[256],asset[256],save[256],msg[256];assert(mkdtemp(root));snprintf(game,sizeof game,"%s/game",root);assert(!mkdir(game,0700));snprintf(asset,sizeof asset,"%s/game/TEST.DAT",root);FILE*f=fopen(asset,"wb");assert(f);fputs("fixture",f);fclose(f);snprintf(save,sizeof save,"%s/state.hqs",root);cdrom_set_root(root);assert(cdrom_asset_available(h,"\\TEST.DAT;1"));
 unsigned char saved_byte=h->ram[1234];assert(quicksave_write(h,save,msg,sizeof msg));cdrom_set_root("/nonexistent/r142-disc");
 for(int k=0;k<4;k++){g0(0x020000ff);g0(0);g0(xy(320,240));h->ram[1234]=k+1;h->stopped=k==1;h->boot_phase=k==2;h->irq_active=k==3;assert(quicksave_load(h,save,msg,sizeof msg));assert(!h->stopped&&!h->boot_phase&&!h->irq_active&&h->ram[1234]==saved_byte);gpu_color_prepare(h);gpu_window_prepare(h,960,720);snapshot(actual_frame,960,720);assert(!memcmp(expected_frame,actual_frame,sizeof expected_frame)&&!memcmp(expected_vram,h->vram,sizeof expected_vram));assert(cdrom_asset_available(h,"\\TEST.DAT;1"));printf("GPU quickload state %d: %s, disc reuse and exact surfaces PASS\n",k,msg);}
 unlink(save);cdrom_free(h);unlink(asset);rmdir(game);rmdir(root);gpu_window_release(h);gpu_color_release(h);glp_stop();free(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);return 0;}

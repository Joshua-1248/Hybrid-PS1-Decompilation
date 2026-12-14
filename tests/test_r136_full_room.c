/* R136: execute the authenticated room entry and consume its real OT packet
 * via DMA2; test the clipping with an exact +/-90-degree camera matrix. */
#define R106_TEST_EMBEDDED
#include "test_r106_corrected_batch.c"
#undef R106_TEST_EMBEDDED
#include "geometry_projection.h"
#include "gl_surface.h"
static const uint32_t p=0x80160000,ot=0x80161000,verts=0x1f800094,uv=0x1f80010c;
static void init_room(int sign,int shape,int enabled,int pitch){
 setup(PC_TRUE_COLOR,960,720);pc_true_3d=enabled;pc_full_vertical_look=1;
 g0(0xe6000000);g0(0xe3000000);g0(0xe4000000|319|(239<<10));g0(0xe5000000);g0(0xe2000000);
 g0(0x020000ff);g0(xy(0,0));g0(xy(320,240));
 g0(0x0200ff00);g0(xy(640,0));g0(xy(64,64));
 h->stopped=h->boot_phase=h->irq_active=h->ldreg=0;h->at=0;h->timing_active=0;
 writemem(h,0x8009e7b8u,(uint32_t)pitch,4);writemem(h,0x8009e888u,p,4);writemem(h,0x8009e860u,p+0x1000,4);writemem(h,0x8009e78cu,ot,4);writemem(h,ot+128,0xffffff,4);writemem(h,0x8009e84cu,0x808080,4);writemem(h,0x8009e972u,0,2);
 memset(h->gte_ctrl,0,sizeof h->gte_ctrl);h->gte_ctrl[0]=4096;h->gte_ctrl[2]=(uint32_t)(uint16_t)(-sign*4096)<<16;h->gte_ctrl[3]=(uint32_t)(uint16_t)(sign*4096)<<16;
 h->gte_ctrl[24]=160<<16;h->gte_ctrl[25]=120<<16;h->gte_ctrl[26]=256;for(int i=21;i<=23;i++)h->gte_ctrl[i]=128*16;
 for(int i=0;i<4;i++){
  int x=i&1?100:-100,z=i&2?100:-100,y=sign*64;
  if(shape==1)z=i&2?-1:-100; /* all yaw-space depths negative */
  if(shape==2){y=i&2?-sign*64:sign*64;z=i&2?-100:-5;} /* crosses camera plane */
  if(shape==3)y=-sign*64; /* entirely behind */
  writemem(h,verts+i*8,(uint16_t)x|((uint32_t)(uint16_t)y<<16),4);writemem(h,verts+i*8+4,(uint16_t)z,4);
 }
 writemem(h,uv,0x3f3f0000,4);h->r[4]=verts;h->r[5]=0;h->r[6]=uv;h->r[28]=0x8009d000;writemem(h,h->r[28]+0x191c,0x10a,2);h->r[29]=0x801ff000;h->r[31]=sign>0?0x800313e0:0x80031458;
 h->pc=0x80032610;h->limit=h->steps+100000;h->yield_at=h->steps+1;
}
static unsigned sample(int x,int y){return actual_frame[(3*y+1)*960+3*x+1]&0xffffff;}
static void room_scene(int sign,int shape,int usec){
 init_room(sign,shape,1,sign*1024);uint32_t ra=h->r[31];execute(h,usec);assert(!h->stopped&&h->pc==ra);h->yield_at=0;
 assert(readmem(h,0x8009e888u,4)==p+(shape==3?0:52));
 if(shape!=3){assert(pc_vertex_read(h,p,readmem(h,p,4)).invz==PC_GEOMETRY_FULL_ROOM_LINK);writemem(h,0x1f8010f0,0x800,4);g1(0x04000002);writemem(h,0x1f8010a0,p,4);writemem(h,0x1f8010a8,0x01000401,4);assert(!h->stopped);gpu_native_sync(h);}
 snapshot(actual_frame,960,720);unsigned c=sample(160,120),a=sample(160,sign>0?180:60),b=sample(160,sign>0?60:180);printf("sign=%d shape=%d c=%06x a=%06x b=%06x\n",sign,shape,c,a,b);fflush(stdout);
 if(shape==0)assert(c==0x00f800&&a==0x00f800&&b==0x00f800);
 if(shape==1)assert(a==0x00f800&&b==0xff0000);
 if(shape==2)assert(a==0x00f800&&b==0xff0000);
 if(shape==3)assert(c==0xff0000&&a==0xff0000&&b==0xff0000);
}
#ifndef R136_TEST_EMBEDDED
int main(void){h=calloc(1,sizeof*h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
#define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
#undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R136 room",0,0,960,720,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 for(int sign=-1;sign<=1;sign+=2)for(int shape=0;shape<4;shape++){
  room_scene(sign,shape,0);memcpy(expected_frame,actual_frame,sizeof expected_frame);memcpy(expected_vram,h->vram,sizeof expected_vram);
  assert(glp_start(count_resolve,current));glr_enable(1);room_scene(sign,shape,1);assert(!memcmp(expected_frame,actual_frame,sizeof expected_frame)&&!memcmp(expected_vram,h->vram,sizeof expected_vram));glp_stop();
 }
 for(int i=0;i<3;i++){init_room(1,0,i!=0,i==1?340:1024);if(i==2)pc_full_vertical_look=0;execute(h,0);assert(!h->stopped&&h->pc!=h->r[31]&&readmem(h,0x8009e888u,4)==p);}
 puts("R136 extreme pitch room: positive and negative 90 degree camera, rear yaw depth, camera-plane crossing, wholly behind, complete CPU/GL pixel and VRAM agreement, disabled and normal-range gates PASS");gpu_window_release(h);gpu_color_release(h);free(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);return 0;
}
#endif

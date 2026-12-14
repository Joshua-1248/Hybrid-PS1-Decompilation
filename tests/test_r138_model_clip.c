/* R138: exercise original RTPT and all 8 packet writers, without requiring
 * the legacy crack-repair option. No authored substitute projection tags. */
#define R87_CULL_FIXTURE
#include "test_r87_model_near.c"
#include <inttypes.h>
#include "gl_primitives.h"
#include "gl_surface.h"
#define main r138_embedded_sdl_main
#include "test_renderer_sdl.c"
#undef main
static void sample_face(int micro,int full,int pattern,unsigned kind){
 pc_true_3d=full;pc_full_vertical_look=full;
 prepare(0,micro);
 const int dz[][4]={{64,64,64,64},{-32,256,-32,256},{-32,-32,-32,-32},{512,512,512,512}};
 int xyz[6][3]={{0}};
 for(int i=0;i<6;i++){
  xyz[i][0]=i&1?12:-12;xyz[i][1]=i&2?10:-10;xyz[i][2]=i<4?dz[pattern][i]:512;
 }
 project_points(micro,xyz);face(micro,kind);
 unsigned nv=3+(kind&1),stride=(unsigned[]){4,4,8,8,8,8,12,12}[kind];
 unsigned tags=0;
 for(unsigned i=0;i<nv;i++){
  uint32_t dst=packet+8+stride*i,raw=readmem(h,dst,4);PCVertex v=pc_vertex_read(h,dst,raw);
  tags+=pc_model_near_tag(v.invz);
 }
 unsigned expected=0;for(unsigned i=0;i<nv;i++)expected+=full&&dz[pattern][i]<129;
 assert(tags==expected);
 draw();gpu_native_sync(h);unsigned n=changed_native(),hi=changed_high();
 printf("micro=%d full=%d pattern=%d kind=%u tags=%u pixels=%u/%u\n",micro,full,pattern,kind,tags,n,hi);fflush(stdout);
 if(full&&pattern==0)assert(n>=(kind&1?7680u:3840u)&&n<=(kind&1?7900u:4000u)&&hi==(kind&1?30720u:15360u));
 if(full&&pattern==2)assert(!n&&!hi);
}
/* Exercise the original NCLIP rejection, including native dispatch's
 * handoff to the original branch. Validate positive camera-space winding
 * against an independent integer determinant. */
static uint32_t rnd=0x1382a728u;
static int random_coord(void){rnd=rnd*1664525u+1013904223u;return (int)((rnd>>16)%101)-50;}
static int64_t determinant(const int p[6][3]){
 const int *a=p[0],*b=p[1],*c=p[2];
 return (int64_t)a[0]*(b[1]*c[2]-b[2]*c[1])+(int64_t)a[1]*(b[2]*c[0]-b[0]*c[2])+(int64_t)a[2]*(b[0]*c[1]-b[1]*c[0]);
}
static int cull_case(int native,int full,const int xyz[6][3],int stale,int *culled){
 pc_true_3d=pc_full_vertical_look=full;prepare(0,1);project_points(1,xyz);h->at=0;
 uint32_t record=0x80163000;for(unsigned i=0;i<8;i++)w(record+4*i,0);
 w(record,0x03020100u);writemem(h,record+0x1b,1,1);writemem(h,record+0x13,1,1);
 w(sp+24,7);h->r[3]=0;h->r[30]=record;h->r[19]=0x80164000;h->r[22]=0;h->pc=0x8002a690;h->limit=h->steps+100000;h->ldreg=0;
 block(1);assert(h->pc==0x8002a71c);int32_t area=(int32_t)h->gte_data[24];*culled=area<=0;
 if(stale){h->at=0;w(scratch,readmem(h,scratch,4));}
 uint32_t before[32],ctrl[32];memcpy(before,h->gte_data,sizeof before);memcpy(ctrl,h->gte_ctrl,sizeof ctrl);uint64_t steps=h->steps;
 h->yield_at=steps+4;execute(h,native);h->yield_at=0;
 assert(!h->stopped&&h->steps==steps+4&&!h->ldreg&&h->r[2]==(uint32_t)area);
 assert(!memcmp(before,h->gte_data,sizeof before)&&!memcmp(ctrl,h->gte_ctrl,sizeof ctrl));
 assert(h->pc==0x8002a72c||h->pc==0x8002b2e8);return h->pc==0x8002a72c;
}
static void cull_matrix(void){
 unsigned recovered=0,back=0,stale=0;
 for(int native=0;native<2;native++)for(int i=0;i<96;i++){
  int xyz[6][3];for(int j=0;j<6;j++){xyz[j][0]=random_coord();xyz[j][1]=random_coord();xyz[j][2]=512;}
  xyz[0][2]=i%2?-32:32;if(i%3==0)xyz[1][2]=32;
  int c0,c1;int baseline=cull_case(native,0,xyz,0,&c0),actual=cull_case(native,1,xyz,0,&c1);
  assert(c0==c1&&baseline==!c0);
  int64_t d=determinant(xyz);assert(actual==(baseline||d>0));
  if(c0&&d>0){recovered++;int c2;assert(!cull_case(native,1,xyz,1,&c2)&&c2);stale++;}
  if(c0&&d<=0)back++;
 }
 assert(recovered&&back&&stale);printf("192 original culling branches: %u recovered, %u true back-facing, %u stale-tag checks PASS\n",recovered,back,stale);
}
static void gpu_matrix(void){
 void *lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD138(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD138)
 #undef LOAD138
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);
 assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window *window=p_SDL_CreateWindow("R138 models",0,0,640,480,SDL_WINDOW_RESIZABLE);assert(window);
 SDL_Renderer *renderer=NULL;for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){renderer=p_SDL_CreateRenderer(window,i,SDL_RENDERER_ACCELERATED);break;}}assert(renderer);
 uint32_t *ref=malloc(640*480*4);uint16_t *native=malloc(sizeof h->vram);assert(ref&&native);
 for(int pattern=0;pattern<3;pattern++)for(unsigned kind=0;kind<8;kind++){
  sample_face(0,1,pattern,kind);memcpy(ref,out,640*480*4);memcpy(native,h->vram,sizeof h->vram);
  assert(glp_start(p_SDL_GL_GetProcAddress,current));glr_enable(1);
  sample_face(1,1,pattern,kind);uint64_t depth=glr_depth_draws();
  if(pattern==0&&kind<=5)assert(depth>0);
  assert(!memcmp(ref,out,640*480*4)&&!memcmp(native,h->vram,sizeof h->vram));
  printf("GPU exact pattern=%d kind=%u depth=%" PRIu64 "\n",pattern,kind,depth);glp_stop();
 }
 free(ref);free(native);p_SDL_DestroyRenderer(renderer);p_SDL_DestroyWindow(window);p_SDL_Quit();dlclose(lib);puts("24 software/OpenGL full-frame and native VRAM comparisons PASS");
}
int main(void){h=calloc(1,sizeof*h);out=malloc(640*480*4);assert(h&&out);
 for(int micro=0;micro<2;micro++)for(int full=0;full<2;full++)for(int pattern=0;pattern<4;pattern++)for(unsigned kind=0;kind<8;kind++)sample_face(micro,full,pattern,kind);
 cull_matrix();gpu_matrix();pc_true_3d=pc_full_vertical_look=0;gpu_window_release(h);gpu_color_release(h);free(out);free(h);puts("R138 model packet tests PASS");return 0;
}

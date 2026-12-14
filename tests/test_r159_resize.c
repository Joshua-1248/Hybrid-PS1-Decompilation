/* Resize the live enhanced surface without restarting the GL context.
 * Compare the default paired batch to the single-pair path across sizes. */
#define R159_TEST_EMBEDDED
#include "test_r159_pair_batch.c"
#undef R159_TEST_EMBEDDED
static const int sizes[][2]={{640,480},{1170,877},{1280,960},{640,480},{960,720},{1600,1200},{1170,877},{640,480}};
static uint32_t *frames[8];
static uint16_t *natives[8];
static void render_size(int i,int full){
 int w=sizes[i][0],ht=sizes[i][1];
 gpu_window_prepare(h,w,ht);assert(glr_active());
 /* Exercise the second display page, well past the original allocation
  * after a scale increase; a viewport near x=0 alone misses the bug. */
 g1(0x05000000|512u);g0(0xe3000000|512u);g0(0xe4000000|(239u<<10)|831u);g0(0xe5000000|512u);
 g0(0xe6000000);g0(0x02004080);g0(xy(512,0));g0(xy(320,240));
 /* A deliberately large textured quad reaches beyond the old surface's
  * absolute tile rows/columns after growing from 2x to 4x. */
 pb_scene(1,0,0,12);tagged_run(6,full?2:0,1,0);
 gpu_native_sync(h);
}
int main(void){
 h=calloc(1,sizeof*h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,nm,a) *(void**)(&p_##nm)=dlsym(lib,#nm);assert(p_##nm);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R159 resize",0,0,640,480,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 for(int full=0;full<2;full++){
 for(int batch=0;batch<2;batch++){
  assert(glp_start(batch_resolve,current));glr_enable(1);glr_pair_batch_enable(batch);effect_setup(1,0);pc_options|=PC_NO_WARP|PC_NO_AFFINE;pc_true_3d=full;
  uint64_t before,after;glr_pair_batch_stats(&before,NULL);
  for(int i=0;i<8;i++){
   int w=sizes[i][0],ht=sizes[i][1];size_t bytes=(size_t)w*ht*4;uint32_t *f=malloc(bytes);assert(f);render_size(i,full);int fw,fh;assert(gpu_window_frame(h,f,&fw,&fh)&&fw==w&&fh==ht);
   if(!batch){frames[i]=f;natives[i]=malloc(sizeof h->vram);assert(natives[i]);memcpy(natives[i],h->vram,sizeof h->vram);}
   else{int fd=memcmp(frames[i],f,bytes),vd=memcmp(natives[i],h->vram,sizeof h->vram);printf("full=%d size=%dx%d frame=%s native=%s\n",full,w,ht,fd?"DIFF":"exact",vd?"DIFF":"exact");fflush(stdout);if(fd||vd)return 1;free(f);free(frames[i]);free(natives[i]);}
  }
  glr_pair_batch_stats(&after,NULL);printf("full=%d batch=%d batches=%llu\n",full,batch,(unsigned long long)(after-before));fflush(stdout);if(batch)assert(after>before);glp_stop();gpu_window_release(h);gpu_color_release(h);
 }
 }
 puts("PASS 16 live surface resize parity comparisons");free(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);return 0;
}

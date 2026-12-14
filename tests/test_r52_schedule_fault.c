/* Exercise failure recovery specifically at a combined scheduled/quad readback. */
#define R52_QUAD_EMBEDDED 1
#include "test_r52_quad_schedule.c"
#undef R52_QUAD_EMBEDDED
static int fault_armed=1,fault_seen;
static void scheduled_fault_read(unsigned t,ptrdiff_t o,ptrdiff_t n,void*p){
 counted_read(t,o,n,p);uint64_t d=0;glh_pair_schedule_stats(&d,NULL);
 if(fault_armed&&d){uint32_t *words=p;for(size_t i=0;i+1<(size_t)n/4;i+=2){if((words[i]&131071u)<65536u){words[i]^=1u;fault_seen=1;fault_armed=0;break;}}}
}
static void*scheduled_fault_resolve(const char*n){void*p=count_resolve(n);if(!strcmp(n,"glGetBufferSubData")){void(*f)(unsigned,ptrdiff_t,ptrdiff_t,void*)=scheduled_fault_read;memcpy(&p,&f,sizeof p);}return p;}
int main(void){
 h=calloc(1,sizeof*h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
 #define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
 #undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R52 scheduled quad fault",0,0,64,48,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 uint64_t refs[12],vr[12];setup(0,960,720);for(int i=0;i<12;i++){benchframe(i);refs[i]=snapshot(actual_frame,960,720);vr[i]=hash(h->vram,sizeof h->vram);}
 setenv("HYBRID_GL_HIGH_QUAD","1",1);setenv("HYBRID_GL_HIGH_SCHEDULE","1",1);setenv("HYBRID_GL_HIGH_REPLAY","0",1);
 assert(glp_start(scheduled_fault_resolve,current));setup(0,960,720);
 for(int i=0;i<12;i++){benchframe(i);assert(snapshot(actual_frame,960,720)==refs[i]&&hash(h->vram,sizeof h->vram)==vr[i]);}
 uint64_t f,d,s;glh_stats(NULL,NULL,&f,NULL);glh_pair_schedule_stats(&d,&s);assert(fault_seen&&f==1&&d&&s);puts("first combined scheduled quad corruption: exact CPU result preserved for 12 frames PASS");glp_stop();
 assert(glp_start(count_resolve,current));setup(PC_TRUE_COLOR,960,720);for(int i=0;i<4;i++)benchframe(i);glh_pair_schedule_stats(&d,&s);assert(d&&s);
 h->pc=0x80010000;char save[]="/tmp/hybrid-r52-scheduled-XXXXXX",msg[160];int fd=mkstemp(save);assert(fd>=0);close(fd);uint64_t before=snapshot(actual_frame,960,720),vbefore=hash(h->vram,sizeof h->vram);assert(quicksave_write(h,save,msg,sizeof msg));benchframe(4);uint64_t after=snapshot(actual_frame,960,720),vafter=hash(h->vram,sizeof h->vram);assert(quicksave_load(h,save,msg,sizeof msg));assert(snapshot(actual_frame,960,720)==before&&hash(h->vram,sizeof h->vram)==vbefore);benchframe(4);assert(snapshot(actual_frame,960,720)==after&&hash(h->vram,sizeof h->vram)==vafter);unlink(save);glh_stats(NULL,NULL,&f,NULL);assert(!f);puts("combined scheduled True Color quicksave and next-frame replay PASS");glp_stop();
 gpu_window_release(h);gpu_color_release(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);free(h);return 0;
}

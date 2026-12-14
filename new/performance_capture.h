#ifndef HYBRID_PERFORMANCE_CAPTURE_H
#define HYBRID_PERFORMANCE_CAPTURE_H
/* Diagnostic-only instrumentation; never inserted in the ordinary build. */
#include <inttypes.h>
#include <stdio.h>
#include <time.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
 FILE *frames,*gpu;
 double start,frame_start,thread_start,process_start,prep_start,prep_ms;
 double guest0,extract0,present0,pace0,audio0,readback0;
 uint64_t before[33];
 unsigned active,initialized;
 int slot;
 void *ctx;
 unsigned ids[64];
 uint64_t frame_id[32];
 unsigned pending[32];
 void (*gen)(int,unsigned*);void (*del)(int,const unsigned*);
 void (*stamp)(unsigned,unsigned);void (*geti)(unsigned,unsigned,int*);
 void (*get64)(unsigned,unsigned,uint64_t*);void (*getq)(unsigned,unsigned,int*);
} PerfCapture;
static double perf_clock(clockid_t id){struct timespec t;if(clock_gettime(id,&t))return 0;return (double)t.tv_sec+1e-9*t.tv_nsec;}
static uint64_t perf_delta(uint64_t now,uint64_t old){return now>=old?now-old:now;}
static double perf_deltad(double now,double old){return now>=old?now-old:now;}
static void perf_counts(H*h,uint64_t v[33]){
 RasterAudit r=gpu_raster_audit_get();
 v[0]=h->steps;v[1]=h->gte_cmds;v[2]=h->aot_blocks;v[3]=h->c_calls;v[4]=h->vblanks;
 glr_stats(&v[5],&v[6],NULL,&v[7],&v[8],NULL);
 glr_native_run_stats(&v[9],&v[10],&v[11],&v[12]);
 glr_pair_batch_stats(&v[13],&v[14]);v[15]=glr_pair_batch_tiles();
 glr_submission_stats(&v[16],NULL,&v[17],NULL);glp_readback_timing(&v[18],NULL);
 v[19]=r.native_loops;v[20]=r.precise_loops;v[21]=r.enhanced_loops;v[22]=r.enhanced_mirror_loops;
 v[23]=r.native_box_pixels;v[24]=r.precise_box_pixels;v[25]=r.enhanced_box_pixels;v[26]=glr_depth_draws();v[27]=glr_native_run_blits();glr_depth_batch_stats(&v[28],&v[29]);glr_depth_cache_stats(&v[30],&v[31]);v[32]=glr_pair_cached_batches();
}
static void perf_open(PerfCapture*p){
 const char *prefix=getenv("HYBRID_PROFILE_PREFIX");if(!prefix||!*prefix)prefix="hybrid_r165_profile";
 char name[4096];int n=snprintf(name,sizeof name,"%s_frames.csv",prefix);if(n<0||n>=(int)sizeof name)return;
 p->frames=fopen(name,"w");if(!p->frames){perror("Performance capture");return;}
 n=snprintf(name,sizeof name,"%s_gpu.csv",prefix);if(n>=0&&n<(int)sizeof name)p->gpu=fopen(name,"w");
 setvbuf(p->frames,NULL,_IOFBF,65536);if(p->gpu)setvbuf(p->gpu,NULL,_IOFBF,16384);
 fprintf(p->frames,"frame,elapsed_s,frame_ms,work_ms,main_cpu_ms,process_cpu_ms,guest_ms,prepare_ms,extract_ms,present_ms,pace_ms,audio_wait_ms,glp_readback_ms,other_ms,drawable_w,drawable_h,hardware,direct,menu,boot,stopped,rapid_fire,true3d,window3d,guest_steps,gte_cmds,aot_blocks,c_calls,vblanks,resident_triangles,resident_rasterized,enhanced_readbacks,enhanced_readback_bytes,native_triangles,native_runs,native_readback_bytes,native_replays,pair_batches,pair_triangles,pair_tiles,barriers,uniform_updates,glp_readbacks,cpu_native_loops,cpu_precise_loops,cpu_enhanced_loops,cpu_mirror_loops,cpu_native_box_pixels,cpu_precise_box_pixels,cpu_enhanced_box_pixels,depth_draws,native_blits,depth_batches,depth_batched_triangles,depth_cached_batches,depth_batch_tiles,pair_cached_batches\n");
 if(p->gpu)fprintf(p->gpu,"frame,gpu_timeline_span_ms\n");
 p->active=1;p->slot=-1;p->start=perf_clock(CLOCK_MONOTONIC);
 fprintf(stderr,"Performance capture: %s_frames.csv and %s_gpu.csv (GPU samples when supported)\n",prefix,prefix);
}
/* Asynchronous GL timestamps measure the GPU timeline, not GPU busy time.
 * Never wait for a query; skip unavailable slots and discard on context loss. */
static void perf_gpu_reset(PerfCapture*p,int destroy){
 if(p->initialized&&destroy&&p->ctx==p_SDL_GL_GetCurrentContext()&&p->del)p->del(64,p->ids);
 p->initialized=0;p->ctx=NULL;p->slot=-1;memset(p->pending,0,sizeof p->pending);
}
static void perf_gpu_poll(PerfCapture*p){
 if(!p->initialized||p->ctx!=p_SDL_GL_GetCurrentContext())return;
 for(unsigned i=0;i<32;i++)if(p->pending[i]){int ready=0;p->geti(p->ids[i*2+1],0x8867,&ready);if(ready){uint64_t a=0,b=0;p->get64(p->ids[2*i],0x8866,&a);p->get64(p->ids[2*i+1],0x8866,&b);if(b>=a)fprintf(p->gpu,"%"PRIu64",%.6f\n",p->frame_id[i],(double)(b-a)*1e-6);p->pending[i]=0;}}
}
static void perf_gpu_begin(PerfCapture*p,uint64_t frame,int hw){
 if(!p->active||!p->gpu||!hw||!glp_available())return;
 const char *opt=getenv("HYBRID_PROFILE_GPU");if(opt&&!strcmp(opt,"0"))return;
 void *ctx=p_SDL_GL_GetCurrentContext();if(!ctx)return;
 if(p->ctx!=ctx){perf_gpu_reset(p,0);p->ctx=ctx;}
 if(!p->initialized){
 #define PERF_LOAD(field,name) do{void*q=p_SDL_GL_GetProcAddress(name);if(!q)return;memcpy(&p->field,&q,sizeof q);}while(0)
 PERF_LOAD(gen,"glGenQueries");PERF_LOAD(del,"glDeleteQueries");PERF_LOAD(stamp,"glQueryCounter");PERF_LOAD(geti,"glGetQueryObjectiv");PERF_LOAD(get64,"glGetQueryObjectui64v");PERF_LOAD(getq,"glGetQueryiv");
 #undef PERF_LOAD
 int bits=0;p->getq(0x8e28,0x8864,&bits);if(bits<=0)return;
 p->gen(64,p->ids);if(!p->ids[0])return;p->initialized=1;
 }
 perf_gpu_poll(p);if(frame%4)return;
 for(unsigned i=0;i<32;i++)if(!p->pending[i]){p->slot=(int)i;p->frame_id[i]=frame;p->stamp(p->ids[2*i],0x8e28);return;}
}
static void perf_gpu_end(PerfCapture*p){if(p->slot<0)return;unsigned i=(unsigned)p->slot;p->stamp(p->ids[2*i+1],0x8e28);p->pending[i]=1;p->slot=-1;}
static void perf_begin(PerfCapture*p,H*h,double guest,double extract,double present,double pace,double audio){
 if(!p->active)return;p->frame_start=perf_clock(CLOCK_MONOTONIC);p->thread_start=perf_clock(CLOCK_THREAD_CPUTIME_ID);p->process_start=perf_clock(CLOCK_PROCESS_CPUTIME_ID);p->guest0=guest;p->extract0=extract;p->present0=present;p->pace0=pace;p->audio0=audio;p->prep_ms=0;perf_counts(h,p->before);glp_readback_timing(NULL,&p->readback0);
}
static void perf_end(PerfCapture*p,H*h,uint64_t frame,double guest,double extract,double present,double pace,double audio,int dw,int dh,int hw,int direct,int menu,int rapid,int true3d,int window3d){
 if(!p->active)return;
 double elapsed=perf_clock(CLOCK_MONOTONIC),thread=perf_clock(CLOCK_THREAD_CPUTIME_ID)-p->thread_start,process=perf_clock(CLOCK_PROCESS_CPUTIME_ID)-p->process_start,rb;glp_readback_timing(NULL,&rb);
 double g=(guest-p->guest0)*1000,e=(extract-p->extract0)*1000,s=(present-p->present0)*1000,z=(pace-p->pace0)*1000,a=(audio-p->audio0)*1000,total=(elapsed-p->frame_start)*1000,work=total-z,other=work-g-e-s-p->prep_ms;
 uint64_t v[33];perf_counts(h,v);
 fprintf(p->frames,"%"PRIu64",%.6f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%d,%d,%d,%d,%d,%u,%d,%d,%d,%d",frame,elapsed-p->start,total,work,thread*1000,process*1000,g,p->prep_ms,e,s,z,a,perf_deltad(rb,p->readback0)*1000,other,dw,dh,hw,direct,menu,h->boot_phase,h->stopped,rapid,true3d,window3d);
 for(unsigned i=0;i<33;i++)fprintf(p->frames,",%"PRIu64,perf_delta(v[i],p->before[i]));fputc('\n',p->frames);
 if(frame%60==0){fflush(p->frames);if(p->gpu)fflush(p->gpu);}
}
static void perf_close(PerfCapture*p){if(!p->active)return;perf_gpu_poll(p);perf_gpu_reset(p,1);fclose(p->frames);if(p->gpu)fclose(p->gpu);p->active=0;}
#endif

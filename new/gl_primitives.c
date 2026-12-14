/* Original Hybrid PC host code, R33/R34. No third-party shader or loader copied.
 * Minimal Linux OpenGL ABI declarations; see THIRD_PARTY_NOTICES.md. */
#define _POSIX_C_SOURCE 200809L
#include "gl_primitives.h"
#include <time.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "gl_readback_plan.h"
#include "gl_resident_plan.h"
#include "gl_vram_upload.h"
enum { SSBO=0x90d2, SSBO_BINDING=0x90d3, CURRENT_PROGRAM=0x8b8d,
 COMPUTE_SHADER=0x91b9, COMPILE_STATUS=0x8b81, LINK_STATUS=0x8b82,
 STREAM_DRAW=0x88e0, STREAM_READ=0x88e1, BUFFER_UPDATE_BARRIER=0x200,
 SHADER_STORAGE_BARRIER=0x2000, VERSION=0x1f02, VENDOR=0x1f00, RENDERER=0x1f01 };
#define API(X) \
 X(const unsigned char*,GetString,(unsigned)) \
 X(void,GetIntegerv,(unsigned,int*)) \
 X(void,GetIntegeri_v,(unsigned,unsigned,int*)) \
 X(unsigned,GetError,(void)) \
 X(unsigned,CreateShader,(unsigned)) \
 X(void,ShaderSource,(unsigned,int,const char *const*,const int*)) \
 X(void,CompileShader,(unsigned)) \
 X(void,GetShaderiv,(unsigned,unsigned,int*)) \
 X(void,GetShaderInfoLog,(unsigned,int,int*,char*)) \
 X(void,DeleteShader,(unsigned)) \
 X(unsigned,CreateProgram,(void)) \
 X(void,AttachShader,(unsigned,unsigned)) \
 X(void,LinkProgram,(unsigned)) \
 X(void,GetProgramiv,(unsigned,unsigned,int*)) \
 X(void,GetProgramInfoLog,(unsigned,int,int*,char*)) \
 X(void,DeleteProgram,(unsigned)) \
 X(void,UseProgram,(unsigned)) \
 X(int,GetUniformLocation,(unsigned,const char*)) \
 X(void,Uniform1iv,(int,int,const int*)) \
 X(void,Uniform4iv,(int,int,const int*)) \
 X(void,GenBuffers,(int,unsigned*)) \
 X(void,DeleteBuffers,(int,const unsigned*)) \
 X(void,BindBuffer,(unsigned,unsigned)) \
 X(void,BindBufferBase,(unsigned,unsigned,unsigned)) \
 X(void,BufferData,(unsigned,ptrdiff_t,const void*,unsigned)) \
 X(void,BufferSubData,(unsigned,ptrdiff_t,ptrdiff_t,const void*)) \
 X(void,GetBufferSubData,(unsigned,ptrdiff_t,ptrdiff_t,void*)) \
 X(void,DispatchCompute,(unsigned,unsigned,unsigned)) \
 X(void,MemoryBarrier,(unsigned))
#define DECL(r,n,a) static r(*gl##n)a;
API(DECL)
#undef DECL
/* Optional GL 4.3 clear: enables a bounded enhanced GPU overlay. */
static void (*glClearBufferSubData)(unsigned,unsigned,ptrdiff_t,ptrdiff_t,unsigned,unsigned,const void*);
static GLPContext get_context;
static void *context;
static unsigned program,gather_program,buffers[2];
static int gather_plan_location,gather_verified;
static uint64_t gather_count,gather_saved,gather_checks;
static uint64_t resident_runs,resident_triangles,resident_bytes;
static unsigned dma_limit=GLP_BATCH_MAX;
unsigned glp_dma_limit(void){return gather_program?dma_limit:GLP_BATCH_MAX;}
void glp_resident_stats(uint64_t*r,uint64_t*t,uint64_t*b){if(r)*r=resident_runs;if(t)*t=resident_triangles;if(b)*b=resident_bytes;}
static GLPReadRect pending_plan[GLP_BATCH_MAX];
static unsigned pending_rects;
static size_t pending_saved;
static int location,offset_location,disabled,pending;
static unsigned high_policy;
unsigned glh_policy_active(void){return high_policy;}
/* CPU VRAM stays authoritative, including direct writes, quickload and reset.
 * Each GPU-resident 16-row band has an exact 16-bit shadow. Only bands that
 * a command may read (destination, texture page, CLUT) are examined.
 * Full-width bands avoid hundreds of tiny row transfers and handle X wrap. */
enum { VRAM_WORDS=1024*512, BAND_WORDS=1024*16, BAND_COUNT=32 };
static uint32_t *input,*output;
static uint16_t *shadow;
static uint32_t valid_bands;
static int storage_ready,partial_upload;
static uint64_t partial_saved;
static uint64_t upload_bytes,upload_calls,readback_bytes,cache_hits,readback_calls,batch_count;
static int timing_enabled;
static uint64_t timing_calls;
static double timing_seconds;
void glp_timing_enable(int enabled){timing_enabled=!!enabled;}
void glp_readback_timing(uint64_t*calls,double*seconds){if(calls)*calls=timing_calls;if(seconds)*seconds=timing_seconds;}
static double glp_now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec*1e-9;}
static void glp_readback(unsigned target,ptrdiff_t off,ptrdiff_t size,void*dst){
 if(!timing_enabled){glGetBufferSubData(target,off,size,dst);return;}
 double t=glp_now();glGetBufferSubData(target,off,size,dst);timing_seconds+=glp_now()-t;timing_calls++;
}

static uint32_t band_mask(int y,int height){
 uint32_t mask=0;for(int b=y/16;b<=(y+height-1)/16;b++)mask|=UINT32_C(1)<<b;return mask;
}
static uint32_t dependencies(const int32_t *p){
 uint32_t needed=band_mask(p[1],p[3]);
 if(p[10]&GLP_TEXTURED){needed|=band_mask(p[12],256);if(p[13]<2)needed|=band_mask(p[16],1);}
 return needed;
}
static uint32_t input_dirty(const uint16_t *vram,uint32_t needed){
 uint32_t dirty=0;
 for(unsigned b=0;b<BAND_COUNT;b++)if(needed&(UINT32_C(1)<<b)){
  size_t start=b*BAND_WORDS;
  if(!(valid_bands&(UINT32_C(1)<<b))||memcmp(shadow+start,vram+start,BAND_WORDS*sizeof *shadow))dirty|=UINT32_C(1)<<b;
  else cache_hits++;
 }
 return dirty;
}
static void sync_dirty_input(const uint16_t *vram,uint32_t dirty){
 /* Coalesce adjacent dirty bands. No unexamined VRAM is assumed current. */
 for(unsigned b=0;b<BAND_COUNT;){
  if(!(dirty&(UINT32_C(1)<<b))){b++;continue;}
  unsigned first=b;while(b<BAND_COUNT&&(dirty&(UINT32_C(1)<<b)))b++;
  size_t start=first*BAND_WORDS,n=(b-first)*BAND_WORDS;
  /* Trim only valid endpoint bands. Interior bands remain fully covered;
   * coalescing therefore never increases the number of GL upload calls. */
  if(partial_upload){size_t lo=0,hi=0;
   if(valid_bands&(UINT32_C(1)<<first))lo=glp_equal_prefix(shadow+start,vram+start,BAND_WORDS);
   if(valid_bands&(UINT32_C(1)<<(b-1)))hi=glp_equal_suffix(shadow+start+n-BAND_WORDS,vram+start+n-BAND_WORDS,BAND_WORDS);
   if(lo+hi<n){start+=lo;n-=lo+hi;partial_saved+=(lo+hi)*sizeof *input;}
  }
  memcpy(shadow+start,vram+start,n*sizeof *shadow);
  for(size_t i=start;i<start+n;i++)input[i]=vram[i];
  glBufferSubData(SSBO,(ptrdiff_t)(start*sizeof *input),(ptrdiff_t)(n*sizeof *input),input+start);
  upload_bytes+=n*sizeof *input;upload_calls++;
 }
 valid_bands|=dirty;
}
static void sync_input(const uint16_t *vram,uint32_t needed){sync_dirty_input(vram,input_dirty(vram,needed));}
static unsigned char verified[2048];
static uint64_t gpu_count,check_count,fail_count;
/* Integer native coverage, texture/CLUT, shading, mask and blending.
 * Packed output has two 16-bit pixels per uint, row-aligned (odd width
 * has a zero high halfword). One invocation owns both pixels, no races.
 * Output includes untouched destination values for complete rectangle checks.
 * Eligible jobs cannot read any other invocation's destination: texture/CLUT
 * feedback is excluded and each invocation owns one destination word. Thus
 * native VRAM can be written in-place with no intra-dispatch dependency. */
static const char shader[]=
"#version 430\n"
"layout(local_size_x=8,local_size_y=8) in;\n"
"layout(std430,binding=0) buffer Input { uint src[]; };\n"
"layout(std430,binding=1) writeonly buffer Output { uint dst[]; };\n"
"uniform int p[34]; uniform int out_offset;\n"
"int edge(ivec2 a,ivec2 b,ivec2 q){ivec2 d=b-a,z=q-a;return d.x*z.y-d.y*z.x;}\n"
"int bias(ivec2 a,ivec2 b){ivec2 d=b-a;return (d.y<0||(d.y==0&&d.x>0))?0:-1;}\n"
"int attr(int i,ivec2 z){return clamp((p[19+i]*65536+p[24+i]*z.x+p[29+i]*z.y+32768)>>16,0,255);}\n"
"uint readpx(int x,int y){return src[(y&511)*1024+(x&1023)];}\n"
"uint texel(int u,int v){int mx=(p[17]&31)*8,my=((p[17]>>5)&31)*8;\n"
" int ox=((p[17]>>10)&31)*8,oy=((p[17]>>15)&31)*8;\n"
" u=((u&255)&~mx)|(ox&mx);v=((v&255)&~my)|(oy&my);\n"
" if(p[13]==0){uint w=readpx(p[11]+u/4,p[12]+v);return readpx(p[15]+int((w>>((u&3)*4))&15u),p[16]);}\n"
" if(p[13]==1){uint w=readpx(p[11]+u/2,p[12]+v);return readpx(p[15]+int((w>>((u&1)*8))&255u),p[16]);}\n"
" return readpx(p[11]+u,p[12]+v);}\n"
"ivec3 rgb(uint t){return ivec3(int(t&31u),int((t>>5)&31u),int((t>>10)&31u));}\n"
"const int dither[16]=int[16](-4,0,-3,1,2,-2,3,-1,-3,1,-4,0,3,-1,2,-2);\n"
"uint draw_pixel(ivec2 i){\n"
" ivec2 q=i+ivec2(p[0],p[1]),a=ivec2(p[4],p[5]),b=ivec2(p[6],p[7]),c=ivec2(p[8],p[9]);\n"
" uint old=readpx(q.x,q.y);\n"
" if(edge(a,b,q)+bias(a,b)<0||edge(b,c,q)+bias(b,c)<0||edge(c,a,q)+bias(c,a)<0)return old;\n"
" if((p[18]&2)!=0&&(old&32768u)!=0u)return old;\n"
" bool textured=(p[10]&1)!=0,raw=(p[10]&2)!=0,semi=(p[10]&4)!=0;\n"
" ivec2 z=q-a;ivec3 color=ivec3(attr(0,z),attr(1,z),attr(2,z));\n"
" int d=(p[10]&16)!=0?dither[(q.y&3)*4+(q.x&3)]:0;uint mbit=0u;\n"
" if(textured){uint t=texel(attr(3,z),attr(4,z));if(t==0u)return old;mbit=t&32768u;semi=semi&&mbit!=0u;\n"
"  if(raw)color=rgb(t);else color=clamp(((rgb(t)*color)>>4)+ivec3(d),ivec3(0),ivec3(255))>>3;\n"
" }else color=clamp(color+ivec3(d),ivec3(0),ivec3(255))>>3;\n"
" if(semi){ivec3 bg=rgb(old);if(p[14]==0)color=(bg+color)>>1;else if(p[14]==1)color=bg+color;else if(p[14]==2)color=bg-color;else color=bg+color/4; color=clamp(color,ivec3(0),ivec3(31));}\n"
" if((p[18]&1)!=0)mbit=32768u;uint value=uint(color.r|(color.g<<5)|(color.b<<10))|mbit;src[q.y*1024+q.x]=value;return value;\n"
"}\n"
"void main(){ivec2 i=ivec2(gl_GlobalInvocationID.xy);int stride=(p[2]+1)/2;if(i.x>=stride||i.y>=p[3])return;\n"
" ivec2 z=ivec2(i.x*2,i.y);uint a=draw_pixel(z),b=0u;if(z.x+1<p[2])b=draw_pixel(z+ivec2(1,0));\n"
" if(out_offset>=0)dst[out_offset+i.y*stride+i.x]=a|(b<<16);\n"
"}\n";
/* Gather the final (not intermediate) GPU VRAM rectangles once per batch. */
_Static_assert(GLP_PLAN_INTS==GLP_BATCH_MAX*5,"gather plan size");
static const char gather_shader[]=
"#version 430\n"
"layout(local_size_x=8,local_size_y=8) in;\n"
"layout(std430,binding=0) readonly buffer Input { uint src[]; };\n"
"layout(std430,binding=1) writeonly buffer Output { uint dst[]; };\n"
#define GLP_STR_I(x) #x
#define GLP_STR(x) GLP_STR_I(x)
"uniform int plan[" GLP_STR(GLP_PLAN_INTS) "];\n"
"void main(){ivec3 p=ivec3(gl_GlobalInvocationID.xyz);int i=p.z*5,w=plan[i+2],stride=(w+1)/2;\n"
" if(p.x>=stride||p.y>=plan[i+3])return;\n"
" int x=2*p.x,idx=(plan[i+1]+p.y)*1024+plan[i]+x;\n"
" uint a=src[idx],b=0u;if(x+1<w)b=src[idx+1];dst[plan[i+4]+p.y*stride+p.x]=a|(b<<16);\n"
"}\n";
/* Save a useful error report for direct executable launches. No shell or
 * diagnostic flag is required. The shader source is host-authored code. */
static void glp_shader_error(const char*stage,const char*label,const char*msg,const char*source){
 fprintf(stderr,"GL primitive %s [%s]: %s\n",stage,label,msg);
 FILE*f=fopen("hybrid_gl_shader_errors.txt","a");if(!f)return;
 const unsigned char*v=glGetString(VENDOR),*r=glGetString(RENDERER),*ver=glGetString(VERSION);
 fprintf(f,"\nHybrid GL %s [%s]\nVendor: %s\nRenderer: %s\nVersion: %s\n%s\n--- GLSL ---\n%s\n--- end ---\n",stage,label,v?(const char*)v:"unknown",r?(const char*)r:"unknown",ver?(const char*)ver:"unknown",msg,source);fclose(f);
}
static unsigned compile_program_named(const char*source,const char*label){
 unsigned s=glCreateShader(COMPUTE_SHADER);if(!s)return 0;
 glShaderSource(s,1,&source,NULL);glCompileShader(s);int ok=0;glGetShaderiv(s,COMPILE_STATUS,&ok);
 if(!ok){char msg[8192]={0};glGetShaderInfoLog(s,sizeof msg,NULL,msg);glp_shader_error("compile",label,msg,source);glDeleteShader(s);return 0;}
 unsigned p=glCreateProgram();if(!p){glDeleteShader(s);return 0;}
 glAttachShader(p,s);glLinkProgram(p);glDeleteShader(s);glGetProgramiv(p,LINK_STATUS,&ok);
 if(!ok){char msg[8192]={0};glGetProgramInfoLog(p,sizeof msg,NULL,msg);glp_shader_error("link",label,msg,source);glDeleteProgram(p);return 0;}
 return p;
}
static unsigned compile_program(const char*source){return compile_program_named(source,"legacy/auxiliary compute");}
static int clean_errors(void){int ok=1;for(int i=0;i<32;i++){if(!glGetError())break;ok=0;}return ok;}
static int live(void){return context&&get_context&&get_context()==context;}
int glp_available(void){return program&&!disabled;}
static void glh_stop(void);
static void glr_shutdown(void);
static GLPResolve rg_resolve;
static void high_run_policy_start(void);
void glp_stop(void){
 glr_shutdown();
 const char*audit=getenv("HYBRID_GL_AUDIT");if(program&&audit&&!strcmp(audit,"1")){
  uint64_t d,c,f,b,span_draws,span_saved,span_checks;glh_stats(&d,&c,&f,&b);glh_span_stats(&span_draws,&span_saved,&span_checks);
  fprintf(stderr,"OpenGL audit: native triangles=%llu checks=%llu failures=%llu batches=%llu readbacks=%llu upload=%llu readback_bytes=%llu; enhanced triangles=%llu checks=%llu failures=%llu readback_bytes=%llu\n",
   (unsigned long long)gpu_count,(unsigned long long)check_count,(unsigned long long)fail_count,(unsigned long long)batch_count,(unsigned long long)readback_calls,(unsigned long long)upload_bytes,(unsigned long long)readback_bytes,(unsigned long long)d,(unsigned long long)c,(unsigned long long)f,(unsigned long long)b);
  fprintf(stderr,"OpenGL resident DMA audit: runs=%llu triangles=%llu final_readback_bytes=%llu limit=%u\n",(unsigned long long)resident_runs,(unsigned long long)resident_triangles,(unsigned long long)resident_bytes,glp_dma_limit());
  fprintf(stderr,"OpenGL VRAM partial upload: saved_bytes=%llu enabled=%d\n",(unsigned long long)partial_saved,partial_upload);
  uint64_t dd,db,dc;glh_dest_stats(&dd,&db,&dc);fprintf(stderr,"OpenGL enhanced blend/mask audit: committed=%llu oracle_checks=%llu destination_upload_bytes=%llu\n",(unsigned long long)dd,(unsigned long long)dc,(unsigned long long)db);
  uint64_t ds,ps,dh,ph;glh_upload_stats(&ds,&ps,&dh,&ph);fprintf(stderr,"OpenGL enhanced exact upload cache: destination_saved=%llu plan_saved=%llu destination_hits=%llu plan_hits=%llu\n",(unsigned long long)ds,(unsigned long long)ps,(unsigned long long)dh,(unsigned long long)ph);
  uint64_t pd,pc,pa;glh_persp_stats(&pd,&pc,&pa);fprintf(stderr,"OpenGL perspective audit: committed=%llu oracle_checks=%llu ambiguous_CPU_fallback=%llu\n",(unsigned long long)pd,(unsigned long long)pc,(unsigned long long)pa);
  uint64_t rh,rb,rs,rm;glh_replay_stats(&rh,&rb,&rs,&rm);fprintf(stderr,"OpenGL enhanced replay audit: hits=%llu avoided_readback_bytes=%llu stores=%llu misses=%llu\n",(unsigned long long)rh,(unsigned long long)rb,(unsigned long long)rs,(unsigned long long)rm);
  uint64_t sd,ss,st;glh_schedule_stats(&sd,&ss,&st);fprintf(stderr,"OpenGL enhanced row schedule audit: draws=%llu groups_avoided=%llu rectangular_groups=%llu\n",(unsigned long long)sd,(unsigned long long)ss,(unsigned long long)st);
  uint64_t dep_bands,dep_draws;glh_dependency_stats(&dep_bands,&dep_draws);fprintf(stderr,"OpenGL enhanced texture dependencies: omitted_bands=%llu narrowed_draws=%llu\n",(unsigned long long)dep_bands,(unsigned long long)dep_draws);
  uint64_t qb,qc,qr;glh_pair_stats(&qb,&qc,&qr);uint64_t qsd,qss;glh_pair_schedule_stats(&qsd,&qss);fprintf(stderr,"OpenGL paired schedule audit: draws=%llu groups_avoided=%llu\n",(unsigned long long)qsd,(unsigned long long)qss);fprintf(stderr,"OpenGL enhanced quad audit: batches=%llu oracle_checks=%llu readbacks=%llu\n",(unsigned long long)qb,(unsigned long long)qc,(unsigned long long)qr);
  uint64_t dmb,dmc;glh_dma_pair_stats(&dmb,&dmc);fprintf(stderr,"OpenGL enhanced DMA pair audit: batches=%llu oracle_attempts=%llu (included in enhanced quad totals)\n",(unsigned long long)dmb,(unsigned long long)dmc);
  uint64_t runb,runt,runc,runr;glh_run_stats(&runb,&runt,&runc,&runr);fprintf(stderr,"OpenGL enhanced DMA run: batches=%llu triangles=%llu oracle_checks=%llu readbacks=%llu max=%u\n",(unsigned long long)runb,(unsigned long long)runt,(unsigned long long)runc,(unsigned long long)runr,glh_run_limit());
  uint64_t cb,ct,cc,ca;glh_corrected_stats(&cb,&ct,&cc,&ca);fprintf(stderr,"OpenGL corrected batch audit: batches=%llu triangles=%llu first_use_checks=%llu ambiguous_fallbacks=%llu\n",(unsigned long long)cb,(unsigned long long)ct,(unsigned long long)cc,(unsigned long long)ca);
  uint64_t ob,ot,os,oc;glh_overlay_stats(&ob,&ot,&os,&oc);fprintf(stderr,"OpenGL enhanced overlay audit: batches=%llu triangles=%llu avoided_intermediate_bytes=%llu first_use_checks=%llu\n",(unsigned long long)ob,(unsigned long long)ot,(unsigned long long)os,(unsigned long long)oc);
  uint64_t ac,aa;glh_run_admission_stats(&ac,&aa);fprintf(stderr,"OpenGL enhanced admission audit: new_job_checks=%llu prior_job_rescans_avoided=%llu\n",(unsigned long long)ac,(unsigned long long)aa);
  fprintf(stderr,"OpenGL readback timing: calls=%llu blocking_ms=%.3f (includes queued GPU work)\n",(unsigned long long)timing_calls,timing_seconds*1000);
  fprintf(stderr,"OpenGL compact enhanced audit: committed=%llu oracle_checks=%llu readback_bytes_saved=%llu\n",(unsigned long long)span_draws,(unsigned long long)span_checks,(unsigned long long)span_saved);
 }
 glh_stop();high_policy=0;
 if(live()){if(program)glDeleteProgram(program);if(gather_program)glDeleteProgram(gather_program);if(buffers[0]||buffers[1])glDeleteBuffers(2,buffers);}
 program=gather_program=buffers[0]=buffers[1]=0;context=NULL;get_context=NULL;disabled=pending=gather_verified=0;pending_rects=0;pending_saved=0;
 free(input);free(output);free(shadow);input=output=NULL;shadow=NULL;valid_bands=0;storage_ready=0;memset(verified,0,sizeof verified);
}
int glp_start(GLPResolve resolve,GLPContext current){
 glp_stop();timing_calls=0;timing_seconds=0;const char*audit=getenv("HYBRID_GL_AUDIT");glp_timing_enable(audit&&!strcmp(audit,"1"));gpu_count=check_count=fail_count=0;upload_bytes=upload_calls=readback_bytes=cache_hits=readback_calls=batch_count=gather_count=gather_saved=gather_checks=0;
 resident_runs=resident_triangles=resident_bytes=0;
 const char*run=getenv("HYBRID_GL_NATIVE_RUN");dma_limit=run&&!strcmp(run,"16")?GLP_BATCH_MAX:GLP_DMA_RUN_MAX;
 partial_saved=0;const char*partial=getenv("HYBRID_GL_VRAM_PARTIAL");partial_upload=!partial||strcmp(partial,"0");
 if(!resolve||!current||!current())return 0;
 #define LOAD(r,n,a) do {void *address=resolve("gl" #n);if(!address)return 0;memcpy(&gl##n,&address,sizeof address);}while(0);
 API(LOAD)
 #undef LOAD
 {void*address=resolve("glClearBufferSubData");memcpy(&glClearBufferSubData,&address,sizeof address);}
 const char *version=(const char*)glGetString(VERSION);int major=0,minor=0;
 if(!version||sscanf(version,"%d.%d",&major,&minor)!=2||major<4||(major==4&&minor<3)||!clean_errors())return 0;
 const unsigned char*vendor=glGetString(VENDOR),*renderer=glGetString(RENDERER);
 fprintf(stderr,"OpenGL device: vendor=%s renderer=%s version=%s\n",vendor?(const char*)vendor:"unknown",renderer?(const char*)renderer:"unknown",version);
 context=current();get_context=current;rg_resolve=resolve;
 program=compile_program(shader);if(!program)goto fail;
 location=glGetUniformLocation(program,"p[0]");offset_location=glGetUniformLocation(program,"out_offset");if(location<0||offset_location<0)goto fail;
 gather_program=compile_program(gather_shader);
 if(gather_program){gather_plan_location=glGetUniformLocation(gather_program,"plan[0]");
  if(gather_plan_location<0){glDeleteProgram(gather_program);gather_program=0;}}
 /* Optional gather optimization: leave the proven packed path available. */
 if(!clean_errors()&&gather_program){glDeleteProgram(gather_program);gather_program=0;}
 glGenBuffers(2,buffers);input=malloc(VRAM_WORDS*sizeof *input);output=malloc(GLP_BATCH_WORDS*sizeof *output);shadow=malloc(VRAM_WORDS*sizeof *shadow);
 if(!buffers[0]||!buffers[1]||!input||!output||!shadow||!clean_errors())goto fail;
 high_policy=glh_policy_load();high_run_policy_start();
 fprintf(stderr,"OpenGL 4.3 native triangle compute ready (persistent VRAM cache; CPU authoritative; first-use parity gate).\n");
 fprintf(stderr,"OpenGL enhanced policy: quad=%u schedule=%u dma_pair=%u warp=%u replay=%u (eligible draws only).\n",
 !!(high_policy&GLH_POLICY_QUAD),!!(high_policy&GLH_POLICY_SCHEDULE),!!(high_policy&GLH_POLICY_DMA_PAIR),!!(high_policy&GLH_POLICY_WARP),!!(high_policy&GLH_POLICY_REPLAY));return 1;
 fail:glp_stop();return 0;
}
/* Reject texture feedback: the whole possible page and palette must be
 * disjoint from the destination rectangle, including wrapped X addresses. */
static int x_overlap(int x0,int w,int tx,int tw){
 for(int i=0;i<tw;i++){int x=(tx+i)&1023;if(x>=x0&&x<x0+w)return 1;}return 0;
}
int glp_eligible(const GLPrimitive *job){
 const int32_t *p=job->p;
 if(p[0]<0||p[1]<0||p[2]<=0||p[3]<=0||p[2]>1024||p[3]>512||p[0]>1024-p[2]||p[1]>512-p[3]||p[2]*p[3]<4096)return 0;
 if(p[10]<0||p[10]>31||p[11]<0||p[11]>960||p[12]<0||p[12]>256||p[13]<0||p[13]>3||p[14]<0||p[14]>3||p[15]<0||p[15]>1008||p[16]<0||p[16]>511)return 0;
 for(int i=4;i<10;i++)if(p[i]<-2048||p[i]>2047)return 0;
 int64_t area=((int64_t)p[6]-p[4])*(p[9]-p[5])-((int64_t)p[7]-p[5])*(p[8]-p[4]);if(area<=0)return 0;
 int64_t dx=llabs((int64_t)p[0]-p[4]),dy=llabs((int64_t)p[1]-p[5]);
 int64_t x1=llabs((int64_t)p[0]+p[2]-1-p[4]),y1=llabs((int64_t)p[1]+p[3]-1-p[5]);if(x1>dx)dx=x1;if(y1>dy)dy=y1;
 for(int i=0;i<5;i++){
  if(p[19+i]<0||p[19+i]>255)return 0;
  if((int64_t)p[19+i]*65536+32768+llabs((int64_t)p[24+i])*dx+llabs((int64_t)p[29+i])*dy>INT_MAX)return 0;
 }
 if(p[10]&GLP_TEXTURED){int tw=p[13]==0?64:p[13]==1?128:256;
  if(p[1]<p[12]+256&&p[1]+p[3]>p[12]&&x_overlap(p[0],p[2],p[11],tw))return 0;
  if(p[13]<2&&p[16]>=p[1]&&p[16]<p[1]+p[3]&&x_overlap(p[0],p[2],p[15],p[13]==0?16:256))return 0;
 }
 return 1;
}
static unsigned key(const int32_t*p){return (unsigned)p[10]|((unsigned)p[13]<<5)|((unsigned)p[14]<<7)|((unsigned)(p[18]&3)<<9);}
void glp_transfer_stats(uint64_t *uploaded,uint64_t *calls,uint64_t *readback,uint64_t *hits){if(uploaded)*uploaded=upload_bytes;if(calls)*calls=upload_calls;if(readback)*readback=readback_bytes;if(hits)*hits=cache_hits;}
void glp_stats(uint64_t *gpu,uint64_t *checks,uint64_t *failures){if(gpu)*gpu=gpu_count;if(checks)*checks=check_count;if(failures)*failures=fail_count;}
/* R37: a transaction contains up to sixteen ordered triangles. All input
 * dependencies are synchronized BEFORE dispatch. If profitable, gather only
 * final merged regions; otherwise retain the packed per-draw output path.
 * CPU VRAM is committed only after a successful readback. */
void glp_gather_stats(uint64_t *batches,uint64_t *bytes,uint64_t *checks){if(batches)*batches=gather_count;if(bytes)*bytes=gather_saved;if(checks)*checks=gather_checks;}
void glp_batch_stats(uint64_t *batches,uint64_t *reads){if(batches)*batches=batch_count;if(reads)*reads=readback_calls;}
int glp_batch_ready(const GLPrimitive *jobs,unsigned count){
 if(!glp_available()||pending||!live()||!count||count>GLP_BATCH_MAX)return 0;
 size_t n=0;
 for(unsigned j=0;j<count;j++){
  const int32_t*p=jobs[j].p;
  if(!glp_eligible(&jobs[j])||!verified[key(p)])return 0;
  n+=(size_t)p[2]*p[3];
 }
 return n<=GLP_BATCH_WORDS;
}
static int submit(uint16_t *vram,const GLPrimitive *jobs,unsigned count,int allow_gather){
 int resident=count>GLP_BATCH_MAX;
 if(!glp_available()||pending||!live()||count<1||count>(resident?glp_dma_limit():GLP_BATCH_MAX)||
    (resident&&(!gather_program||allow_gather!=2)))return 0;
 size_t n=0,pixels=0;uint32_t needed=0;
 for(unsigned j=0;j<count;j++){
  const int32_t*p=jobs[j].p;
  if(!glp_eligible(&jobs[j])||(count>1&&!verified[key(p)]))return 0;
  pixels+=(size_t)p[2]*p[3];n+=(size_t)((p[2]+1)/2)*p[3];needed|=dependencies(p);
 }
 if((!resident&&pixels>GLP_BATCH_WORDS)||!clean_errors())return 0;
 GLPReadRect plan[GLP_BATCH_MAX]={0};size_t packed=n,merged=0;
 unsigned rects=0,gx=0,gy=0;int gather=0;
 if(resident){
  rects=glp_resident_plan(jobs,count,plan,&merged);
  for(unsigned j=0;j<rects;j++){
   unsigned x=((unsigned)plan[j].w+15)/16,y=((unsigned)plan[j].h+7)/8;
   if(x>gx)gx=x;
   if(y>gy)gy=y;
   needed|=band_mask(plan[j].y,plan[j].h);
  }
  if(!rects||merged>GLP_BATCH_WORDS)return 0;
  gather=1;n=merged;
 }else if(allow_gather&&gather_program&&count>1){rects=glp_readback_plan(jobs,count,plan,&merged);
  for(unsigned j=0;j<rects;j++){unsigned x=((unsigned)plan[j].w+15)/16,y=((unsigned)plan[j].h+7)/8;if(x>gx)gx=x;if(y>gy)gy=y;}
  /* Avoid an extra dispatch unless enough transfers will be eliminated;
   * skip heavily padded multi-rectangle dispatches as well. */
  if(merged<=n&&n-merged>=4096&&merged<=n-n/4&&(size_t)gx*gy*rects*64<=2*merged){gather=1;n=merged;}}
 int prev=0,bind=0,slots[2]={0};
 glGetIntegerv(CURRENT_PROGRAM,&prev);glGetIntegerv(SSBO_BINDING,&bind);
 for(unsigned i=0;i<2;i++)glGetIntegeri_v(SSBO_BINDING,i,&slots[i]);
 if(slots[0]||slots[1]||!clean_errors())return 0;
 if(!storage_ready){
  glBindBuffer(SSBO,buffers[0]);glBufferData(SSBO,VRAM_WORDS*sizeof *input,NULL,STREAM_DRAW);
  glBindBuffer(SSBO,buffers[1]);glBufferData(SSBO,GLP_BATCH_WORDS*sizeof *output,NULL,STREAM_READ);
  storage_ready=1;
 }
 glBindBuffer(SSBO,buffers[0]);
 sync_input(vram,needed);
 glBindBufferBase(SSBO,0,buffers[0]);glBindBuffer(SSBO,buffers[1]);glBindBufferBase(SSBO,1,buffers[1]);
 glUseProgram(program);size_t offset=0;
 for(unsigned j=0;j<count;j++){
  const int32_t*p=jobs[j].p;int off=gather?-1:(int)offset;
  glUniform1iv(location,34,p);glUniform1iv(offset_location,1,&off);
  glDispatchCompute(((unsigned)p[2]+15)/16,((unsigned)p[3]+7)/8,1);
  glMemoryBarrier(BUFFER_UPDATE_BARRIER|SHADER_STORAGE_BARRIER);
  offset+=(size_t)((p[2]+1)/2)*p[3];
 }
 if(gather){
  int packed_plan[GLP_PLAN_INTS]={0};for(unsigned j=0;j<rects;j++){packed_plan[j*5]=plan[j].x;packed_plan[j*5+1]=plan[j].y;packed_plan[j*5+2]=plan[j].w;packed_plan[j*5+3]=plan[j].h;packed_plan[j*5+4]=plan[j].offset;}
  glUseProgram(gather_program);glUniform1iv(gather_plan_location,GLP_PLAN_INTS,packed_plan);
  glDispatchCompute(gx,gy,rects);glMemoryBarrier(BUFFER_UPDATE_BARRIER|SHADER_STORAGE_BARRIER);
 }
 glp_readback(SSBO,0,(ptrdiff_t)(n*sizeof *output),output);readback_bytes+=n*sizeof *output;readback_calls++;
 glUseProgram((unsigned)prev);glBindBufferBase(SSBO,0,0);glBindBufferBase(SSBO,1,0);glBindBuffer(SSBO,(unsigned)bind);
 if(!clean_errors()){disabled=1;fail_count++;fprintf(stderr,"OpenGL primitive compute error; retaining CPU rasterizer.\n");return 0;}
 if(count==1&&!verified[key(jobs[0].p)]){pending=1;return 2;}
 if(gather&&!gather_verified){pending=2;pending_rects=rects;pending_saved=packed>n?(packed-n)*sizeof *output:0;memcpy(pending_plan,plan,sizeof plan);return 2;}
 if(gather){gather_count++;if(packed>n)gather_saved+=(packed-n)*sizeof *output;}
 else {rects=count;offset=0;for(unsigned j=0;j<count;j++){const int32_t*p=jobs[j].p;plan[j]=(GLPReadRect){p[0],p[1],p[2],p[3],(int32_t)offset};offset+=glp_rect_words(plan[j]);}}
 for(unsigned j=0;j<rects;j++){
  GLPReadRect r=plan[j];int stride=(r.w+1)/2;
  for(int y=0;y<r.h;y++){
   size_t i=(size_t)(r.y+y)*1024+r.x;const uint32_t*src=output+r.offset+(size_t)y*stride;
   int x=0;for(;x+1<r.w;x+=2){uint32_t v=src[x/2];vram[i+x]=shadow[i+x]=(uint16_t)v;vram[i+x+1]=shadow[i+x+1]=(uint16_t)(v>>16);}
   if(x<r.w)vram[i+x]=shadow[i+x]=(uint16_t)src[x/2];
  }
 }
 gpu_count+=count;if(count>1)batch_count++;if(resident){resident_runs++;resident_triangles+=count;resident_bytes+=n*sizeof *output;}return 1;
}
int glp_try(uint16_t *vram,const GLPrimitive *job){return submit(vram,job,1,0);}
int glp_try_dma_run(uint16_t *vram,const GLPrimitive *jobs,unsigned count){
 if(count<=GLP_BATCH_MAX)return glp_try_batch(vram,jobs,count);
 return submit(vram,jobs,count,2);
}
int glp_try_pair(uint16_t *vram,const GLPrimitive jobs[2]){return submit(vram,jobs,2,0);}
int glp_try_batch(uint16_t *vram,const GLPrimitive *jobs,unsigned count){return glp_batch_ready(jobs,count)?submit(vram,jobs,count,1):0;}
void glp_verify(const uint16_t *vram,const GLPrimitive *job){
 if(pending!=1)return;
 pending=0;const int32_t*p=job->p;check_count++;
 for(int y=0;y<p[3];y++)for(int x=0;x<p[2];x++)if(vram[(p[1]+y)*1024+p[0]+x]!=(uint16_t)(output[(size_t)y*((p[2]+1)/2)+x/2]>>((x&1)*16))){
  disabled=1;fail_count++;fprintf(stderr,"OpenGL primitive parity mismatch at %d,%d; retaining CPU rasterizer.\n",p[0]+x,p[1]+y);return;
 }
 /* The GPU has already written the same rectangle in-place. Only after
  * parity succeeds may its shadow reflect the CPU oracle's result. */
 for(int y=0;y<p[3];y++){
  size_t i=(size_t)(p[1]+y)*1024+p[0];
  memcpy(shadow+i,vram+i,(size_t)p[2]*sizeof *shadow);
 }
 verified[key(p)]=1;
}

/* First merged gather must also match the CPU oracle, including any extra
 * pixels enclosed by merged rectangles. CPU replay already completed. */
void glp_verify_batch(const uint16_t *vram){
 if(pending!=2)return;
 pending=0;gather_checks++;
 for(unsigned j=0;j<pending_rects;j++){
  GLPReadRect r=pending_plan[j];int stride=(r.w+1)/2;
  for(int y=0;y<r.h;y++)for(int x=0;x<r.w;x++)if(vram[(r.y+y)*1024+r.x+x]!=(uint16_t)(output[r.offset+(size_t)y*stride+x/2]>>((x&1)*16))){
   disabled=1;fail_count++;pending_rects=0;fprintf(stderr,"OpenGL gathered VRAM parity mismatch; retaining CPU rasterizer.\n");return;
  }
 }
 for(unsigned j=0;j<pending_rects;j++){
  GLPReadRect r=pending_plan[j];for(int y=0;y<r.h;y++){size_t i=(size_t)(r.y+y)*1024+r.x;memcpy(shadow+i,vram+i,(size_t)r.w*sizeof *shadow);}
 }
 gather_verified=1;gather_count++;gather_saved+=pending_saved;pending_rects=0;
}

#include "gl_high.inc"
#include "gl_surface.inc"

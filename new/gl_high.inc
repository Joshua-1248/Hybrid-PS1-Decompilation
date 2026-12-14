#include "gl_high_validate.h"
/* Original host compute implementation, no imported shader code. The CPU
 * native VRAM is never written here. Each invocation independently samples
 * the existing high-resolution pixel grid, and returns a covered color or
 * a sentinel. Destination-dependent draws consume an immutable, packed
 * snapshot of the exact CPU enhanced surface before shading. */
#include "gl_high_spans.h"
#include "gl_high_schedule.h"
#include "gl_high_upload.h"
#include "gl_high_replay.h"
#include "gl_high_mask_pack.h"
#include "gl_high_color_pairs.h"
#include "gl_high_dependencies.h"
static int high_narrow_dependencies;
static uint64_t high_dependency_saved,high_dependency_draws;
void glh_dependency_stats(uint64_t*s,uint64_t*d){if(s)*s=high_dependency_saved;if(d)*d=high_dependency_draws;}
/* Exact packed input caches; CPU enhanced surfaces remain authoritative. */
typedef struct { unsigned char *shadow; size_t capacity,valid,gpu_capacity; } HighUploadCache;
static HighUploadCache high_dest_cache,high_plan_cache;
static int high_upload_enabled;
static uint64_t high_upload_saved[2],high_upload_hits[2];
static void high_upload_free(HighUploadCache*c){free(c->shadow);*c=(HighUploadCache){0};}
/* Buffer already bound. On allocation failure use full upload and invalidate shadow. */
static size_t high_upload(HighUploadCache*c,const void*data,size_t n,unsigned kind){
 if(n>c->gpu_capacity){glBufferData(SSBO,n,data,STREAM_DRAW);c->gpu_capacity=n;c->valid=0;}
 else if(high_upload_enabled&&c->shadow&&c->capacity>=n){
  GLHUploadRange r=glh_upload_range(c->shadow,data,c->valid,n);
  if(r.count){glBufferSubData(SSBO,r.first,r.count,(const unsigned char*)data+r.first);memcpy(c->shadow+r.first,(const unsigned char*)data+r.first,r.count);}
  high_upload_saved[kind]+=n-r.count;high_upload_hits[kind]+=!r.count;
  if(n>c->valid)c->valid=n;
  return r.count;
 }else glBufferSubData(SSBO,0,n,data);
 if(high_upload_enabled){
  if(c->capacity<n){unsigned char*q=realloc(c->shadow,n);if(q){c->shadow=q;c->capacity=n;}else{size_t cap=c->gpu_capacity;high_upload_free(c);c->gpu_capacity=cap;return n;}}
  memcpy(c->shadow,data,n);c->valid=n;
 }else c->valid=0;
 return n;
}
void glh_upload_stats(uint64_t*dest_saved,uint64_t*plan_saved,uint64_t*dest_hits,uint64_t*plan_hits){if(dest_saved)*dest_saved=high_upload_saved[0];if(plan_saved)*plan_saved=high_upload_saved[1];if(dest_hits)*dest_hits=high_upload_hits[0];if(plan_hits)*plan_hits=high_upload_hits[1];}
/* R43: bounded exact replay of verified destination-independent affine
 * compact results. CPU remains authoritative; never replay blending, masking
 * checks or perspective rounding. Context teardown frees every entry. */
enum { HIGH_REPLAY_SLOTS=16, HIGH_REPLAY_MAX_BYTES=2*1024*1024 };
typedef struct { int32_t p[40]; uint32_t *out; uint16_t *source; size_t n; uint64_t age; } HighReplay;
static HighReplay high_replay[HIGH_REPLAY_SLOTS];
static uint64_t high_replay_clock,high_replay_hits,high_replay_bytes,high_replay_stores,high_replay_misses;
static int high_replay_enabled;
static HighReplay *high_replay_pending;
void glh_replay_stats(uint64_t*h,uint64_t*b,uint64_t*s,uint64_t*m){if(h)*h=high_replay_hits;if(b)*b=high_replay_bytes;if(s)*s=high_replay_stores;if(m)*m=high_replay_misses;}
static void high_replay_clear(void){for(int i=0;i<HIGH_REPLAY_SLOTS;i++){free(high_replay[i].out);free(high_replay[i].source);high_replay[i]=(HighReplay){0};}high_replay_pending=NULL;high_replay_clock=high_replay_hits=high_replay_bytes=high_replay_stores=high_replay_misses=0;}
static HighReplay*high_replay_find(const int32_t*p,const uint16_t*vram,size_t n){
 for(int i=0;i<HIGH_REPLAY_SLOTS;i++){HighReplay*r=high_replay+i;if(r->age&&r->out&&r->n==n&&!memcmp(r->p,p,sizeof r->p)&&glh_replay_source(p,vram,r->source,1)){r->age=++high_replay_clock;return r;}}
 return NULL;
}
static HighReplay*high_replay_stage(const int32_t*p,const uint16_t*vram,const uint32_t*out,size_t n){
 HighReplay*r=high_replay;for(int i=0;i<HIGH_REPLAY_SLOTS;i++){HighReplay*q=high_replay+i;if(q->out&&!memcmp(q->p,p,sizeof q->p)){r=q;break;}if(!q->out||q->age<r->age)r=q;}
 size_t sw=glh_replay_source_words(p);uint32_t*data=malloc(n*sizeof *data);uint16_t*source=sw?malloc(sw*sizeof *source):NULL;
 if(!data||(sw&&!source)){free(data);free(source);return NULL;}
 memcpy(data,out,n*sizeof *data);glh_replay_source(p,vram,source,0);
 free(r->out);free(r->source);memcpy(r->p,p,sizeof r->p);r->out=data;r->source=source;r->n=n;r->age=0;return r;
}
static unsigned high_persp_program;
static int high_persp_location,high_persp_compact_location,high_persp_grid_location,high_persp_base_location,high_persp_plan_base_location,high_persp_resident_location,high_persp_attempted;
static unsigned high_program,high_buffer,high_plan_buffer,high_dest_buffer;
static uint32_t *high_dest;
static size_t high_dest_capacity;
static int high_dest_enabled,high_dest_ready,high_persp_enabled;
static uint64_t high_dest_draws,high_dest_bytes,high_dest_checks;
static int high_compact_location,high_compact_enabled,high_plan_ready;
enum { HIGH_SCHEDULE_MAX=GLH_MAX_PIXELS/128+4096 };
static int32_t high_rows_plan[3*4096+HIGH_SCHEDULE_MAX];
static int high_schedule_enabled,high_schedule_pending;
static unsigned high_schedule_verified;
static uint64_t high_schedule_draws,high_schedule_saved,high_schedule_total;
void glh_schedule_stats(uint64_t*d,uint64_t*s,uint64_t*t){if(d)*d=high_schedule_draws;if(s)*s=high_schedule_saved;if(t)*t=high_schedule_total;}
static uint64_t high_compact_draws,high_saved_bytes,high_compact_checks;
static unsigned high_compact_verified;
static uint32_t *high_expected; /* full bounding rectangle oracle, first compact use per color mode */
static int high_location,high_grid_location,high_disabled,high_pending,high_base_location,high_plan_base_location,high_resident_location;
static void high_pair_stop(void);
static void high_run_policy_start(void);
static uint32_t *high_output;
static size_t high_capacity;
static unsigned char high_verified[1u<<20];
static uint64_t high_draws,high_checks,high_failures,high_bytes;
static uint64_t high_persp_draws,high_persp_checks,high_persp_ambiguous;
void glh_persp_stats(uint64_t*d,uint64_t*c,uint64_t*a){if(d)*d=high_persp_draws;if(c)*c=high_persp_checks;if(a)*a=high_persp_ambiguous;}
static const char high_shader[]=
"layout(local_size_x=8,local_size_y=8) in;\n"
"layout(std430,binding=0) readonly buffer Input { uint src[]; };\n"
"layout(std430,binding=1) buffer Output { uint dst[]; };\n"
"layout(std430,binding=2) readonly buffer SpanPlan { int rows[]; };\n"
"layout(std430,binding=3) readonly buffer Destination { uint old_dst[]; };\n"
"#if PERSPECTIVE\n uniform int p[49];\n#else\n uniform int p[39];\n#endif\n uniform int compact;\n#if QUAD_BATCH\n uniform int output_base; uniform int plan_base; uniform int resident_rect[4];\n#else\n const int output_base=0; const int plan_base=0;\n#endif\n#if SUBPIXEL\n uniform int grid;\n#else\n const int grid=0;\n#endif\n"
"int edge(ivec2 a,ivec2 b,ivec2 q){ivec2 d=b-a,z=q-a;return d.x*z.y-d.y*z.x;}\n"
"int bias(ivec2 a,ivec2 b){ivec2 d=b-a;return (d.y<0||(d.y==0&&d.x>0))?0:-1;}\n"
"uint readpx(int x,int y){return src[(y&511)*1024+(x&1023)];}\n"
"uint texel(int u,int v){int mx=(p[17]&31)*8,my=((p[17]>>5)&31)*8;\n"
" int ox=((p[17]>>10)&31)*8,oy=((p[17]>>15)&31)*8;\n"
" u=((u&255)&~mx)|(ox&mx);v=((v&255)&~my)|(oy&my);\n"
" if(p[13]==0){uint w=readpx(p[11]+u/4,p[12]+v);return readpx(p[15]+int((w>>((u&3)*4))&15u),p[16]);}\n"
" if(p[13]==1){uint w=readpx(p[11]+u/2,p[12]+v);return readpx(p[15]+int((w>>((u&1)*8))&255u),p[16]);}\n"
" return readpx(p[11]+u,p[12]+v);}\n"
"ivec3 rgb(uint t){return ivec3(int(t&31u),int((t>>5)&31u),int((t>>10)&31u));}\n"
/* Inside an unwarped, non-seam triangle, weights are nonnegative and sum
 * to one. Binary32 relative error from int conversion, reciprocal, products
 * and additions is conservatively < 0.001 for values in [0,255.5]. Only
 * use the cheaper FP32 result when > 1/256 away from *both* integer ties;
 * near ties use the exact original FP64 expression and CPU reciprocal. */
"int attr(int i,ivec3 e,vec3 w){if(p[19+i]==p[24+i]&&p[19+i]==p[29+i])return p[19+i];precise float f=w.x*float(p[19+i])+w.y*float(p[24+i])+w.z*float(p[29+i])+0.5;\n"
" float frac=fract(f);if(frac>0.00390625&&frac<0.99609375)return clamp(int(f),0,255);\n"
" precise double inv=packDouble2x32(uvec2(uint(p[36]),uint(p[37])));precise dvec3 dw=dvec3(e)*inv;\n"
" precise double v=dw.x*double(p[19+i])+dw.y*double(p[24+i])+dw.z*double(p[29+i])+0.5;return clamp(int(v),0,255); }\n"
"#if PERSPECTIVE\n"
"double depth(int i){return packDouble2x32(uvec2(uint(p[40+2*i]),uint(p[41+2*i]))); }\n"
/* Positive reciprocal depths and nonnegative barycentric weights make
 * the normalized UV interpolation a convex combination. The binary32
 * path uses a deliberately wide 1/64 guard around integer rounding ties:
 * even a 2.5 ulp divide plus all conversions and products stays well
 * below this margin at 8-bit attribute range. Re-evaluate close samples
 * in FP64, and reject the draw if even FP64 is near a tie. */
"int uv_fast(int i,vec3 w){if(p[19+i]==p[24+i]&&p[19+i]==p[29+i])return (p[10]&64)!=0?(p[19+i]+32768)/65536:p[19+i];precise float s=(p[10]&64)!=0?1.0/65536.0:1.0;precise float v=(w.x*float(p[19+i])+w.y*float(p[24+i])+w.z*float(p[29+i]))*s+0.5;float f=fract(v);return (f>0.015625&&f<0.984375)?clamp(int(v),0,255):-1;}\n"
"int uv_attr(int i,dvec3 w){if(p[19+i]==p[24+i]&&p[19+i]==p[29+i])return (p[10]&64)!=0?(p[19+i]+32768)/65536:p[19+i];precise double s=(p[10]&64)!=0?1.0lf/65536.0lf:1.0lf;precise double v=(w.x*double(p[19+i])+w.y*double(p[24+i])+w.z*double(p[29+i]))*s+0.5;double f=fract(v);if(f<1e-9lf||f>1.0lf-1e-9lf)return -1;return clamp(int(v),0,255); }\n"
"#endif\n"
"const int dither[16]=int[16](-4,0,-3,1,2,-2,3,-1,-3,1,-4,0,3,-1,2,-2);\n"
"ivec3 blend(ivec3 bg,ivec3 fg,int limit){if(p[14]==0)fg=(bg+fg)>>1;else if(p[14]==1)fg=bg+fg;else if(p[14]==2)fg=bg-fg;else fg=bg+fg/4;return clamp(fg,ivec3(0),ivec3(limit));}\n"
"uvec2 draw_pixel(ivec2 i,int end,uint old,uint oldrgb){if(i.x>=end)return uvec2(65536u,0u);\n"
" if((p[18]&2)!=0&&(old&32768u)!=0u)return uvec2(65536u,0u);\n"
/* Compact spans prove coverage. Constant opaque flat colors do not need
 * edge equations, reciprocal weights, texture reads or dither. */
" if(compact!=0&&(p[10]&29)==0){uvec3 c=uvec3(p[19],p[20],p[21]);uvec3 v=c>>3;return uvec2(v.r|(v.g<<5)|(v.b<<10)|((p[18]&1)!=0?32768u:0u),(c.r<<16)|(c.g<<8)|c.b);}\n"
" int scale=grid==0?2:grid,vs=grid==0?2:1;ivec2 pixel=i+ivec2(p[0],p[1]),q=scale*pixel+scale/2,a=vs*ivec2(p[4],p[5]),b=vs*ivec2(p[6],p[7]),c=vs*ivec2(p[8],p[9]);\n"
" ivec3 e=ivec3(edge(b,c,q),edge(c,a,q),edge(a,b,q));\n"
" if(compact==0&&any(lessThan(e+ivec3(bias(b,c),bias(c,a),bias(a,b)),ivec3(0))))return uvec2(65536u,0u);\n"
" precise vec3 w=vec3(e)*uintBitsToFloat(uint(p[38]));\n"
" ivec3 col=ivec3(p[19],p[20],p[21]);if((p[10]&8)!=0)col=ivec3(attr(0,e,w),attr(1,e,w),attr(2,e,w));\n"
" int d=(p[10]&16)!=0?dither[((pixel.y/p[35])&3)*4+((pixel.x/p[34])&3)]:0;uint mask=0u;ivec3 native,wide;bool semi=(p[10]&4)!=0;\n"
" if((p[10]&1)!=0){int u,v;\n"
"#if PERSPECTIVE\n"
" {precise vec3 pw=w*vec3(uintBitsToFloat(uint(p[46])),uintBitsToFloat(uint(p[47])),uintBitsToFloat(uint(p[48])));precise float pq=pw.x+pw.y+pw.z;precise float pi=1.0/pq;pw*=pi;u=uv_fast(3,pw);v=uv_fast(4,pw);if(u<0||v<0){precise double inv=packDouble2x32(uvec2(uint(p[36]),uint(p[37])));precise dvec3 dw=dvec3(e)*inv;dw.x*=depth(0);dw.y*=depth(1);dw.z*=depth(2);precise double q=dw.x+dw.y+dw.z;if(q<=0.0)return uvec2(65536u,0u);precise double iq=1.0/q;dw*=iq;u=uv_attr(3,dw);v=uv_attr(4,dw);if(u<0||v<0)return uvec2(65537u,0u);}}\n"
"#else\n"
" u=attr(3,e,w);v=attr(4,e,w);\n"
"#endif\n"
" uint t=texel(u,v);if(t==0u)return uvec2(65536u,0u);mask=t&32768u;semi=semi&&mask!=0u;ivec3 tr=rgb(t);\n"
"  if((p[10]&2)!=0){native=tr;wide=(tr<<3)|(tr>>2);}else{ivec3 shaded=(tr*col)>>4;native=clamp(shaded+ivec3(d),ivec3(0),ivec3(255))>>3;wide=clamp(shaded,ivec3(0),ivec3(255));}\n"
" }else{native=clamp(col+ivec3(d),ivec3(0),ivec3(255))>>3;wide=col;}\n"
" if(semi){native=blend(rgb(old),native,31);if((p[10]&32)!=0)wide=blend(ivec3(int((oldrgb>>16)&255u),int((oldrgb>>8)&255u),int(oldrgb&255u)),wide,255);}\n"
" if((p[18]&1)!=0)mask=32768u;return uvec2(uint(native.r|(native.g<<5)|(native.b<<10))|mask,uint((wide.r<<16)|(wide.g<<8)|wide.b));\n"
"}\n"
/* A bounded overlay contains one independent native lane (and optional RGB
 * lane) per pixel. Zero is untouched; bit16 marks a valid native value.
 * Every dispatch owns distinct pixels; caller orders overlapping draws. */
"#if QUAD_BATCH\n"
"void overlay_store(ivec2 q,uvec2 a,bool full){if(a.x==65536u)return;int step=full?2:1;\n"
" if(a.x==65537u){atomicOr(dst[resident_rect[2]*resident_rect[3]*step],1u);return;}\n"
" ivec2 z=q+ivec2(p[0]-resident_rect[0],p[1]-resident_rect[1]);int o=(z.y*resident_rect[2]+z.x)*step;\n"
" dst[o]=a.x|65536u;if(full)dst[o+1]=a.y;}\n"
"#endif\n"
"void main(){ivec2 i=ivec2(gl_GlobalInvocationID.xy);bool full=(p[10]&32)!=0;int group=full?2:3,stride=(p[2]+group-1)/group;\n"
"#if ROW_SCHEDULE\n"
" if(compact==2){int job=rows[plan_base+3*p[3]+int(gl_WorkGroupID.x)];i=ivec2((job&65535)+int(gl_LocalInvocationIndex),job>>16);}\n"
"#endif\n"
" if(i.y>=p[3])return;int first=0,count=p[2],offset=i.y*stride*(full?3:2);\n"
" if(compact!=0){first=rows[plan_base+i.y*3];count=rows[plan_base+i.y*3+1];offset=rows[plan_base+i.y*3+2];stride=(count+group-1)/group;}\n"
" if(i.x>=stride)return;int o=offset+i.x*(full?3:2);ivec2 q=ivec2(first+i.x*group,i.y);\n"
" uint oa=0u,ob=0u,oc=0u,ra=0u,rb=0u;if((p[10]&4)!=0){uint x=old_dst[o],y=old_dst[o+1];if(full){oa=x&65535u;ob=x>>16;ra=y;rb=old_dst[o+2];}else{oa=x&131071u;ob=(x>>17)|((y&3u)<<15);oc=y>>2;}}else if((p[18]&2)!=0){int bit=(o/(full?3:2))*group;oa=((old_dst[bit>>5]>>(bit&31))&1u)<<15;int next=bit+1;ob=((old_dst[next>>5]>>(next&31))&1u)<<15;if(!full){next=bit+2;oc=((old_dst[next>>5]>>(next&31))&1u)<<15;}}\n"
" int end=first+count;uvec2 a=draw_pixel(q,end,oa,ra),b=draw_pixel(q+ivec2(1,0),end,ob,rb);\n"
"#if QUAD_BATCH\n"
" if(resident_rect[2]>0){overlay_store(q,a,full);overlay_store(q+ivec2(1,0),b,full);if(!full)overlay_store(q+ivec2(2,0),draw_pixel(q+ivec2(2,0),end,oc,0u),false);return;}\n"
"#endif\n"
" if(full){dst[output_base+o]=(a.x&65535u)|(b.x<<16);dst[output_base+o+1]=a.x==65537u?0x40000000u:(a.x==65536u?0x80000000u:a.y);dst[output_base+o+2]=b.x==65537u?0x40000000u:(b.x==65536u?0x80000000u:b.y);}\n"
" else{uvec2 c=draw_pixel(q+ivec2(2,0),end,oc,0u);dst[output_base+o]=a.x|(b.x<<17);dst[output_base+o+1]=(b.x>>15)|(c.x<<2);}\n"
"}\n";
/* Compile the affine program without perspective instructions, so the
 * original hot path has no new dynamic branch or FP64 division. */
static unsigned high_compile(int perspective){
 const char *head=perspective?"#version 430\n#define PERSPECTIVE 1\n":"#version 430\n#define PERSPECTIVE 0\n";
 const char*schedule=(high_policy&GLH_POLICY_SCHEDULE)?"#define ROW_SCHEDULE 1\n":"#define ROW_SCHEDULE 0\n";
 const char*subpixel=(high_policy&GLH_POLICY_WARP)?"#define SUBPIXEL 1\n":"#define SUBPIXEL 0\n";
 const char*quad=(high_policy&GLH_POLICY_QUAD)?"#define QUAD_BATCH 1\n":"#define QUAD_BATCH 0\n";
 size_t n=strlen(head)+strlen(schedule)+strlen(subpixel)+strlen(quad)+sizeof high_shader;char *source=malloc(n);if(!source)return 0;
 snprintf(source,n,"%s%s%s%s%s",head,schedule,subpixel,quad,high_shader);unsigned program=compile_program(source);free(source);return program;
}
static void glh_stop(void){
 high_pair_stop();
 high_dependency_saved=high_dependency_draws=0;
 high_replay_clear();high_schedule_draws=high_schedule_saved=high_schedule_total=0;high_schedule_verified=0;high_schedule_pending=0;
 if(live()){if(high_persp_program)glDeleteProgram(high_persp_program);if(high_program)glDeleteProgram(high_program);if(high_buffer)glDeleteBuffers(1,&high_buffer);if(high_plan_buffer)glDeleteBuffers(1,&high_plan_buffer);if(high_dest_buffer)glDeleteBuffers(1,&high_dest_buffer);}
 free(high_dest);high_dest=NULL;high_dest_capacity=0;high_upload_free(&high_dest_cache);high_upload_free(&high_plan_cache);memset(high_upload_saved,0,sizeof high_upload_saved);memset(high_upload_hits,0,sizeof high_upload_hits);high_dest_ready=0;high_dest_draws=high_dest_bytes=high_dest_checks=0;
 high_persp_program=0;high_persp_attempted=0;high_program=high_buffer=high_plan_buffer=high_dest_buffer=0;high_plan_ready=0;high_compact_draws=high_saved_bytes=high_compact_checks=0;high_compact_verified=0;free(high_expected);high_expected=NULL;high_disabled=high_pending=0;free(high_output);high_output=NULL;high_capacity=0;
 memset(high_verified,0,sizeof high_verified);high_draws=high_checks=high_failures=high_bytes=0;high_persp_draws=high_persp_checks=high_persp_ambiguous=0;
}
static int high_dependent(const int32_t*p){return !!((p[10]&GLP_SEMI)||(p[18]&2));}
static unsigned high_key(const int32_t*p){return (unsigned)p[10]|((unsigned)p[13]<<6)|((unsigned)p[18]<<8)|((unsigned)(p[34]-1)<<10)|((unsigned)(p[35]-1)<<13)|((unsigned)((p[10]&GLP_SEMI)?p[14]:0)<<16)|((unsigned)p[39]<<18)|((unsigned)!!p[49]<<19);}
static unsigned high_compact_bit(const int32_t*p,const uint32_t*rgb){return 1u<<((rgb?1:0)+2*((p[10]&GLP_SEMI)?2:((p[18]&2)?1:0))+6*p[39]+12*!!p[49]);}
void glh_dest_stats(uint64_t*d,uint64_t*b,uint64_t*c){if(d)*d=high_dest_draws;if(b)*b=high_dest_bytes;if(c)*c=high_dest_checks;}
/* Blending uses the same row packing as output. Mask-only snapshots
 * are one bit per padded lane, including groups crossing 32-bit words. Each
 * invocation reads only its own previous pixels. Padded lanes are zero;
 * no access to CPU memory outside the span or bounding box is needed. */
static void high_pack_dest(const int32_t*p,const uint16_t*surface,const uint32_t*rgb,int stride,int compact,int groups){
 int group=rgb?2:3,words=rgb?3:2,mask_only=!(p[10]&GLP_SEMI);
 for(int y=0;y<p[3];y++){
  int first=compact?high_rows_plan[3*y]:0,count=compact?high_rows_plan[3*y+1]:p[2];
  size_t row=(size_t)(p[1]+y)*stride+p[0]+first;
  size_t offset=compact?(size_t)high_rows_plan[3*y+2]:(size_t)y*groups*words;
  if(mask_only){size_t bit=offset/(size_t)words*group;glh_pack_mask(high_dest,bit,surface+row,(size_t)count);continue;}
  uint32_t*o=high_dest+offset;
  if(rgb){glh_pack_color(o,surface+row,rgb+row,(size_t)count);continue;}
  for(int x=0;x<count;x+=group,o+=words){uint32_t a=surface[row+x],b=x+1<count?surface[row+x+1]:0;
   uint32_t c=x+2<count?surface[row+x+2]:0;o[0]=a|(b<<17);o[1]=(b>>15)|(c<<2);
  }
 }
}
void glh_stats(uint64_t*d,uint64_t*c,uint64_t*f,uint64_t*b){if(d)*d=high_draws;if(c)*c=high_checks;if(f)*f=high_failures;if(b)*b=high_bytes;}
void glh_span_stats(uint64_t*d,uint64_t*b,uint64_t*c){if(d)*d=high_compact_draws;if(b)*b=high_saved_bytes;if(c)*c=high_compact_checks;}
static int high_eligible_grid(const int32_t*p,int stride,const uint32_t*rgb,size_t min_area,int wide){
 if(p[34]<1||p[34]>8||p[35]<1||p[35]>8||stride!=1024*p[34])return 0;
 if(p[0]<0||p[1]<0||p[2]<=0||p[3]<=0||p[2]>stride||p[3]>512*p[35]||p[0]>stride-p[2]||p[1]>512*p[35]-p[3])return 0;
 size_t n=(size_t)p[2]*p[3];if(n<min_area||(!wide&&n>GLH_MAX_PIXELS))return 0;
 if(p[10]<0||p[10]>127||!!(p[10]&GLH_COLOR)!=!!rgb||p[18]<0||p[18]>3)return 0;
 if(p[11]<0||p[11]>960||p[12]<0||p[12]>256||p[13]<0||p[13]>3||p[14]<0||p[14]>3||p[15]<0||p[15]>1008||p[16]<0||p[16]>511)return 0;
 /* Reject any edge whose products or subtraction can overflow GLSL int.
  * Using the exact reduced grid avoids quantizing projected vertices. */
 int grid=p[49],scale=grid?grid:2,vs=grid?1:2;
 if(grid&&(grid<2||grid>256||(grid&(grid-1))))return 0;
 int limit=grid?2097152:8192;for(int i=4;i<10;i++)if(p[i]<-limit||p[i]>limit)return 0;
 int64_t ax=(int64_t)vs*p[4],ay=(int64_t)vs*p[5],bx=(int64_t)vs*p[6],by=(int64_t)vs*p[7],cx=(int64_t)vs*p[8],cy=(int64_t)vs*p[9];
 if((bx-ax)*(cy-ay)-(by-ay)*(cx-ax)<=0)return 0;
 for(int i=0;i<3;i++){
  int j=(i+1)%3;int64_t x=(int64_t)vs*p[4+2*i],y=(int64_t)vs*p[5+2*i],dx=(int64_t)vs*p[4+2*j]-x,dy=(int64_t)vs*p[5+2*j]-y;
  int64_t qx=llabs(scale*(int64_t)p[0]+scale/2-x),qx2=llabs(scale*((int64_t)p[0]+p[2]-1)+scale/2-x);
  int64_t qy=llabs(scale*(int64_t)p[1]+scale/2-y),qy2=llabs(scale*((int64_t)p[1]+p[3]-1)+scale/2-y);
  if(!wide&&llabs(dx)*(qy>qy2?qy:qy2)+llabs(dy)*(qx>qx2?qx:qx2)>=INT_MAX)return 0;
 }
 if(!wide&&llabs(bx-ax)*llabs(cy-ay)+llabs(by-ay)*llabs(cx-ax)>=INT_MAX)return 0;
 if((p[10]&GLH_FRACTIONAL_UV)&&(!(p[10]&GLP_TEXTURED)||!p[39]))return 0;
 for(int i=19;i<34;i++)if(p[i]<0||p[i]>(((p[10]&GLH_FRACTIONAL_UV)&&(i-19)%5>=3)?255*65536:255))return 0;
 if(p[39]<0||p[39]>1)return 0;
 if(p[39]){if(!(p[10]&GLP_TEXTURED))return 0;for(int i=0;i<3;i++){uint64_t bits=(uint32_t)p[40+2*i]|((uint64_t)(uint32_t)p[41+2*i]<<32);double z;memcpy(&z,&bits,8);if(!(z>=1.0/65536.0&&z<=4096.0))return 0;}}
 return 1;
}
static int high_eligible_limit(const int32_t*p,int stride,const uint32_t*rgb,size_t min_area){return high_eligible_grid(p,stride,rgb,min_area,0);}
static int high_eligible(const int32_t*p,int stride,const uint32_t*rgb){return high_eligible_limit(p,stride,rgb,32768);}
static void high_commit(const int32_t*p,uint16_t*surface,uint32_t*rgb,int stride,const int32_t*plan,int groups,const uint32_t*output_words){
 int words=rgb?3:2;
 for(int y=0;y<p[3];y++){
   int first=plan?plan[3*y]:0,count=plan?plan[3*y+1]:p[2];
   size_t row=(size_t)(p[1]+y)*stride+p[0]+first;
   const uint32_t*o=output_words+(plan?(size_t)plan[3*y+2]:(size_t)y*groups*words);
   if(rgb)glh_commit_color(surface+row,rgb+row,o,(size_t)count);
   else{for(int x=0;x<count;x+=3,o+=2){uint32_t a=o[0]&131071u,b=(o[0]>>17)|((o[1]&3u)<<15),c=o[1]>>2;if(a!=65536u)surface[row+x]=(uint16_t)a;if(x+1<count&&b!=65536u)surface[row+x+1]=(uint16_t)b;if(x+2<count&&c!=65536u)surface[row+x+2]=(uint16_t)c;}}
  }
}
int glh_try(const uint16_t*vram,const GLHighPrimitive*job,uint16_t*surface,uint32_t*rgb,int stride){
 const int32_t*p=job->p;if(!surface||!vram||!glp_available()||!live()||pending||high_pending||high_disabled||!high_eligible(p,stride,rgb)||!clean_errors())return 0;
 if(!high_program){const char*depopt=getenv("HYBRID_GL_HIGH_NARROW_DEPS");high_narrow_dependencies=!depopt||strcmp(depopt,"0");const char*opt=getenv("HYBRID_GL_ENHANCED");if(opt&&!strcmp(opt,"0")){high_disabled=1;return 0;}
  high_program=high_compile(0);if(high_program){high_location=glGetUniformLocation(high_program,"p[0]");high_compact_location=glGetUniformLocation(high_program,"compact");high_grid_location=glGetUniformLocation(high_program,"grid");high_base_location=glGetUniformLocation(high_program,"output_base");high_plan_base_location=glGetUniformLocation(high_program,"plan_base");high_resident_location=glGetUniformLocation(high_program,"resident_rect[0]");}
  if(!high_program||high_location<0||high_compact_location<0){high_disabled=1;return 0;}glGenBuffers(1,&high_buffer);glGenBuffers(1,&high_plan_buffer);glGenBuffers(1,&high_dest_buffer);const char*cacheopt=getenv("HYBRID_GL_HIGH_UPLOAD_CACHE");high_upload_enabled=!cacheopt||strcmp(cacheopt,"0");high_replay_enabled=!!(high_policy&GLH_POLICY_REPLAY);const char*blendopt=getenv("HYBRID_GL_ENHANCED_BLEND");high_dest_enabled=!blendopt||strcmp(blendopt,"0");const char*perspopt=getenv("HYBRID_GL_HIGH_PERSPECTIVE");high_persp_enabled=!perspopt||strcmp(perspopt,"0");const char*spanopt=getenv("HYBRID_GL_COMPACT");high_compact_enabled=!spanopt||strcmp(spanopt,"0");high_schedule_enabled=!!(high_policy&GLH_POLICY_SCHEDULE);if(!high_buffer||!high_plan_buffer||!high_dest_buffer){high_disabled=1;return 0;}fprintf(stderr,"OpenGL enhanced triangle compute ready (bounded affine/perspective with PS1 blending/masking; native VRAM read-only).\n");}
 int dependent=high_dependent(p);if((dependent&&!high_dest_enabled)||(p[39]&&!high_persp_enabled))return 0;
 if(p[39]&&!high_persp_attempted){
  high_persp_attempted=1;high_persp_program=high_compile(1);
  if(high_persp_program){high_persp_location=glGetUniformLocation(high_persp_program,"p[0]");high_persp_compact_location=glGetUniformLocation(high_persp_program,"compact");high_persp_grid_location=glGetUniformLocation(high_persp_program,"grid");high_persp_base_location=glGetUniformLocation(high_persp_program,"output_base");high_persp_plan_base_location=glGetUniformLocation(high_persp_program,"plan_base");high_persp_resident_location=glGetUniformLocation(high_persp_program,"resident_rect[0]");
   if(high_persp_location<0||high_persp_compact_location<0||!clean_errors()){glDeleteProgram(high_persp_program);high_persp_program=0;}}
 }
 if(p[39]&&!high_persp_program)return 0;
 if(p[49]&&(p[39]?high_persp_grid_location:high_grid_location)<0)return 0;
 int prev=0,bind=0,slots[4]={0};glGetIntegerv(CURRENT_PROGRAM,&prev);glGetIntegerv(SSBO_BINDING,&bind);
 for(unsigned i=0;i<4;i++)glGetIntegeri_v(SSBO_BINDING,i,&slots[i]);
 if(slots[0]||slots[1]||slots[2]||slots[3]||!clean_errors())return 0;
 int group=rgb?2:3,words=rgb?3:2,groups=(p[2]+group-1)/group;
 size_t n=(size_t)groups*p[3]*words,full_n=n;
 int verify=!high_verified[high_key(p)],compact=0,dispatch_groups=groups;
 if(!verify&&high_compact_enabled){int widest=0;size_t planned=glh_plan_spans_grid(p,group,words,high_rows_plan,&widest,p[49]);
  /* Require savings to comfortably exceed the row-plan upload cost. */
  if(planned&&planned+(size_t)p[3]*3<n*9/10){compact=1;n=planned;dispatch_groups=widest;}
 }
 int replayable=high_replay_enabled&&compact&&!verify&&!dependent&&!p[39]&&!p[49]&&(high_compact_verified&high_compact_bit(p,rgb))&&n<=HIGH_REPLAY_MAX_BYTES/sizeof(uint32_t);
 if(replayable){HighReplay*r=high_replay_find(p,vram,n);if(r){high_commit(p,surface,rgb,stride,compact?high_rows_plan:NULL,groups,r->out);high_replay_hits++;high_replay_bytes+=n*sizeof(uint32_t);return 1;}high_replay_misses++;}
 size_t scheduled=0,rect_groups=((size_t)dispatch_groups+7)/8*((p[3]+7)/8);
 if(compact&&high_schedule_enabled){
  size_t candidate=glh_schedule_rows(high_rows_plan,p[3],group,high_rows_plan+3*p[3],HIGH_SCHEDULE_MAX);
  /* Only use the alternate layout if it eliminates at least 20% of the workgroups. */
  if(candidate&&candidate<=65535&&candidate*5<=rect_groups*4){scheduled=candidate;compact=2;}
 }
 size_t dest_n=(p[10]&GLP_SEMI)?n:(n/(size_t)words*group+31)/32;
 if(dependent&&dest_n>high_dest_capacity){uint32_t*tmp=realloc(high_dest,dest_n*sizeof *tmp);if(!tmp)return 0;high_dest=tmp;high_dest_capacity=dest_n;}
 if(n>high_capacity){uint32_t*tmp=realloc(high_output,n*sizeof *tmp);if(!tmp)return 0;high_output=tmp;high_capacity=n;glBindBuffer(SSBO,high_buffer);glBufferData(SSBO,n*sizeof *tmp,NULL,STREAM_READ);}
 glBindBuffer(SSBO,high_dest_buffer);if(dependent){if(!(p[10]&GLP_SEMI))memset(high_dest,0,dest_n*sizeof *high_dest);high_pack_dest(p,surface,rgb,stride,compact,groups);high_dest_bytes+=high_upload(&high_dest_cache,high_dest,dest_n*sizeof *high_dest,0);high_dest_ready=1;}else if(!high_dest_ready){glBufferData(SSBO,sizeof(uint32_t),NULL,STREAM_DRAW);high_dest_cache.gpu_capacity=sizeof(uint32_t);high_dest_ready=1;}
 if(!storage_ready){glBindBuffer(SSBO,buffers[0]);glBufferData(SSBO,VRAM_WORDS*sizeof *input,NULL,STREAM_DRAW);glBindBuffer(SSBO,buffers[1]);glBufferData(SSBO,GLP_BATCH_WORDS*sizeof *output,NULL,STREAM_READ);storage_ready=1;}
 glBindBuffer(SSBO,buffers[0]);if(p[10]&GLP_TEXTURED){uint32_t full=glh_texture_bands(p,0),needed=glh_texture_bands(p,high_narrow_dependencies);uint32_t omitted=full&~needed;if(omitted){high_dependency_draws++;while(omitted){high_dependency_saved++;omitted&=omitted-1;}}sync_input(vram,needed);}
 glBindBuffer(SSBO,high_plan_buffer);if(compact)high_upload(&high_plan_cache,high_rows_plan,((size_t)p[3]*3+scheduled)*sizeof(int32_t),1);else if(!high_plan_ready){glBufferData(SSBO,3*sizeof(int32_t),NULL,STREAM_DRAW);high_plan_cache.gpu_capacity=3*sizeof(int32_t);}high_plan_ready=1;
 glBindBufferBase(SSBO,0,buffers[0]);glBindBufferBase(SSBO,1,high_buffer);glBindBufferBase(SSBO,2,high_plan_buffer);glBindBufferBase(SSBO,3,high_dest_buffer);
 glUseProgram(p[39]?high_persp_program:high_program);glUniform1iv(p[39]?high_persp_location:high_location,p[39]?49:39,p);glUniform1iv(p[39]?high_persp_compact_location:high_compact_location,1,&compact);int grid_location=p[39]?high_persp_grid_location:high_grid_location;if(grid_location>=0)glUniform1iv(grid_location,1,p+49);
 if(scheduled){glDispatchCompute((unsigned)scheduled,1,1);high_schedule_draws++;high_schedule_saved+=rect_groups-scheduled;}
 else glDispatchCompute(((unsigned)dispatch_groups+7)/8,((unsigned)p[3]+7)/8,1);
 high_schedule_total+=rect_groups;glMemoryBarrier(BUFFER_UPDATE_BARRIER|SHADER_STORAGE_BARRIER);
 glBindBuffer(SSBO,high_buffer);glp_readback(SSBO,0,n*sizeof *high_output,high_output);high_bytes+=n*sizeof *high_output;
 glUseProgram((unsigned)prev);glBindBufferBase(SSBO,0,0);glBindBufferBase(SSBO,1,0);glBindBufferBase(SSBO,2,0);glBindBufferBase(SSBO,3,0);glBindBuffer(SSBO,(unsigned)bind);
 if(!clean_errors()){high_disabled=disabled=1;high_failures++;return 0;}
 /* Driver FP64 division can differ at a UV rounding boundary. An
  * ambiguous lane is an explicit per-draw CPU fallback, never a commit.
  * The full readback is still validated before any CPU surface write. */
 unsigned flags=glh_validate_words(high_output,n,!!rgb);
 int ambiguous=!!(flags&1),invalid=!!(flags&2);
 if(invalid||(ambiguous&&!p[39])){high_disabled=1;high_failures++;return 0;}
 if(ambiguous){high_persp_ambiguous++;return 0;}
 /* Verify the new compact addressing separately, once per color mode.
  * Capture the complete expected rectangle (including omitted pixels) before
  * CPU dispatch, then compare the CPU oracle in glh_verify. No GPU result is
  * committed until the compact layout has passed this independent gate. */
 if(compact&&(!(high_compact_verified&high_compact_bit(p,rgb))||replayable||(scheduled&&!(high_schedule_verified&high_compact_bit(p,rgb))))){
  size_t pixels=(size_t)p[2]*p[3];high_expected=malloc(pixels*(rgb?2u:1u)*sizeof *high_expected);if(!high_expected)return 0;
  for(int y=0;y<p[3];y++){
   size_t row=(size_t)(p[1]+y)*stride+p[0],dst=(size_t)y*p[2];
   for(int x=0;x<p[2];x++){high_expected[dst+x]=surface[row+x];if(rgb)high_expected[pixels+dst+x]=rgb[row+x];}
   int first=high_rows_plan[3*y],count=high_rows_plan[3*y+1];const uint32_t*o=high_output+high_rows_plan[3*y+2];
   for(int x=0;x<count;x++){
    const uint32_t*a=o+(x/group)*words;int lane=x%group;uint32_t value;
    if(rgb){if(a[1+lane]&0x80000000u)continue;value=(a[0]>>(lane*16))&65535u;high_expected[pixels+dst+first+x]=a[1+lane];}
    else{value=lane==0?a[0]&131071u:lane==1?(a[0]>>17)|((a[1]&3u)<<15):a[1]>>2;if(value==65536u)continue;}
    high_expected[dst+first+x]=value;
   }
  }
  high_schedule_pending=scheduled!=0;
  if(replayable){high_replay_pending=high_replay_stage(p,vram,high_output,n);high_pending=3;}else high_pending=2;
  return 2;
 }
 /* Hot commit path: decode contiguous groups instead of dividing for every
  * pixel. First-use oracle retains the full rectangle comparison below. */
 if(!verify){high_commit(p,surface,rgb,stride,compact?high_rows_plan:NULL,groups,high_output);if(compact){high_compact_draws++;high_saved_bytes+=(full_n-n)*sizeof *high_output;}high_draws++;if(p[39])high_persp_draws++;if(dependent)high_dest_draws++;return 1;}
 for(int y=0;y<p[3];y++)for(int x=0;x<p[2];x++){
  size_t i=(size_t)(p[1]+y)*stride+p[0]+x;uint32_t*o=high_output+((size_t)y*groups+x/group)*words;
  uint32_t value,wide=0;int lane=x%group;
  if(rgb){wide=o[1+lane];value=(wide&0x80000000u)?65536u:((o[0]>>(lane*16))&65535u);}
  else value=lane==0?o[0]&131071u:lane==1?(o[0]>>17)|((o[1]&3u)<<15):(o[1]>>2)&131071u;
  if(verify&&value==65536u){value=surface[i];if(rgb){o[0]=(o[0]&~(65535u<<(lane*16)))|(value<<(lane*16));o[1+lane]=rgb[i];}
   else if(lane==0)o[0]=(o[0]&~131071u)|value;
   else if(lane==1){o[0]=(o[0]&131071u)|(value<<17);o[1]=(o[1]&~3u)|(value>>15);}
   else o[1]=(o[1]&3u)|(value<<2);}

 }
 high_pending=1;return 2;
}
void glh_verify(const GLHighPrimitive*job,const uint16_t*surface,const uint32_t*rgb,int stride){
 if(!high_pending)return;
 int replay=high_pending==3,compact=high_pending>=2;high_pending=0;const int32_t*p=job->p;if(p[39])high_persp_checks++;
 if(compact){
  size_t pixels=(size_t)p[2]*p[3];int match=1;if(!replay)high_compact_checks++;
  for(int y=0;y<p[3]&&match;y++)for(int x=0;x<p[2];x++){
   size_t i=(size_t)(p[1]+y)*stride+p[0]+x,k=(size_t)y*p[2]+x;
   if(surface[i]!=high_expected[k]||(rgb&&rgb[i]!=high_expected[pixels+k])){match=0;break;}
  }
  free(high_expected);high_expected=NULL;
  if(high_dependent(p))high_dest_checks++;
  if(replay){HighReplay*r=high_replay_pending;high_replay_pending=NULL;
   if(match&&r){r->age=++high_replay_clock;high_replay_stores++;}
   else if(r){free(r->out);free(r->source);*r=(HighReplay){0};}
  }
  if(match){high_compact_verified|=high_compact_bit(p,rgb);if(high_schedule_pending)high_schedule_verified|=high_compact_bit(p,rgb);}
  else{high_disabled=1;high_failures++;fprintf(stderr,"OpenGL compact enhanced parity mismatch; retaining CPU enhanced rasterizer.\n");}
  high_schedule_pending=0;
  return;
 }
 high_checks++;if(high_dependent(p))high_dest_checks++;int group=rgb?2:3,words=rgb?3:2,groups=(p[2]+group-1)/group;
 for(int y=0;y<p[3];y++)for(int x=0;x<p[2];x++){
  size_t i=(size_t)(p[1]+y)*stride+p[0]+x;const uint32_t*o=high_output+((size_t)y*groups+x/group)*words;
  int lane=x%group;uint32_t value=rgb?(o[0]>>(lane*16))&65535u:lane==0?o[0]&131071u:lane==1?(o[0]>>17)|((o[1]&3u)<<15):(o[1]>>2)&131071u;
  if(surface[i]!=value||(rgb&&rgb[i]!=o[1+lane])){high_disabled=1;high_failures++;fprintf(stderr,"OpenGL enhanced triangle parity mismatch at %d,%d; retaining CPU enhanced rasterizer.\n",p[0]+x,p[1]+y);return;}}
 high_verified[high_key(p)]=1;
}

#include "gl_high_pair.inc"

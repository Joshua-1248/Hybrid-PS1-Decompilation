#include <ctype.h>
/* R108 independently authored GPU-owned enhanced surface. The old enhanced
 * compute shader supplies the same edge/shade routine, but no polygon result
 * is downloaded. Affine opaque geometry uses the fixed-function triangle
 * rasterizer; exact-grid/destination-dependent draws use compute. */
#include "gl_surface.h"
#include "gl_dispatch_grid.h"
#include "gl_tile_plan.h"
#include "gl_uniform_delta.h"
#include "gl_native_gather.h"
#define RAPI(X) \
 X(void,GenVertexArrays,(int,unsigned*)) X(void,DeleteVertexArrays,(int,const unsigned*)) X(void,BindVertexArray,(unsigned)) \
 X(void,GenFramebuffers,(int,unsigned*)) X(void,DeleteFramebuffers,(int,const unsigned*)) X(void,BindFramebuffer,(unsigned,unsigned)) \
 X(void,FramebufferParameteri,(unsigned,unsigned,int)) X(unsigned,CheckFramebufferStatus,(unsigned)) \
 X(void,DrawBuffer,(unsigned)) X(void,ReadBuffer,(unsigned)) X(void,DrawArrays,(unsigned,int,int)) \
 X(void,Viewport,(int,int,int,int)) X(void,Scissor,(int,int,int,int)) X(void,Enable,(unsigned)) X(void,Disable,(unsigned)) \
 X(unsigned char,IsEnabled,(unsigned)) X(void,ColorMask,(unsigned char,unsigned char,unsigned char,unsigned char)) \
 X(void,GetBooleanv,(unsigned,unsigned char*)) X(void,GetFloatv,(unsigned,float*)) X(void,ClearColor,(float,float,float,float)) X(void,Clear,(unsigned))
#define RDECL(r,n,a) static r(*rg##n)a;
RAPI(RDECL)
#undef RDECL
/* Separate native-resolution transaction buffers. Never alias the enhanced
 * surface or the immutable texture snapshot. */
static struct {
 unsigned program[2],pair[4],pair_failed,surface[2],gather,gather_packed,output,blit,copy_ordered;uint32_t dirty,source_ready;int cache_source,skip_copy_overwrite;
 int pair_fault; /* sticky until enhanced surface is released */
 GLNativeBounds bounds[32];
 uint32_t *stage[2];int disabled;
 uint64_t triangles,runs,bytes,replays,blits,paired,upload_calls,upload_bytes;
} ng;
static void pb_destroy(void);
static void pb_release_tiles(void);
static void ng_destroy(void){
 pb_destroy();
 if(live()){if(ng.surface[0]||ng.surface[1])glDeleteBuffers(2,ng.surface);if(ng.output)glDeleteBuffers(1,&ng.output);if(ng.gather)glDeleteProgram(ng.gather);if(ng.gather_packed)glDeleteProgram(ng.gather_packed);if(ng.blit)glDeleteProgram(ng.blit);if(ng.copy_ordered)glDeleteProgram(ng.copy_ordered);for(int i=0;i<2;i++)if(ng.program[i])glDeleteProgram(ng.program[i]);for(int i=0;i<4;i++)if(ng.pair[i])glDeleteProgram(ng.pair[i]);}
 free(ng.stage[0]);free(ng.stage[1]);memset(&ng,0,sizeof ng);
}
static int rg_requested;
#define RG_BATCH_MAX 16
#define RG_JOB_WORDS 58
static struct {
 uint16_t *px; uint32_t *rgb; int sx,sy,w,h; unsigned surface[2],commands,compute[4],raster,block,fill,copy[2],display,vao,fbo;
 uint32_t cpu_dirty,gpu_dirty,queued_bands; unsigned n;
 unsigned depth_buffer,depth_program,depth_epoch;
 unsigned tile_ssbo;int tile_ssbo_bound,tile_storage,tile_ssbo_count;int32_t tile_ssbo_rows[GL_TILE_DENSE_ROWS]; int depth_active,depth_request,depth_failed; uint64_t depth_draws;
 uint32_t *scratch; unsigned scratch_bands; int coalesce_download,coalesce_upload;
 unsigned batch_program[4],batch_n,batch_variant,batch_buffer[2],batch_deps,batch_bands;
 int batch_jobs[RG_BATCH_MAX][RG_JOB_WORDS];
 uint32_t *tile_mask,*tile_list;
 unsigned tile_n;
 int narrow_texture, scoped_enabled, dma_scope, scoped_bound, scoped_prev, native_bound, depth_bound;
 int texture_scope,texture_active,clut_cache; uint16_t texture_clean[32];
 uint32_t clut_valid; uint64_t clut_bits[32][16][2];
 /* Bounded replacement is retained only for R169/R170 diagnostic comparisons. */
 uint16_t clut_key[32][4]; uint8_t clut_next[32]; unsigned clut_ways;
 uint64_t texture_compared_bytes,texture_skipped_bytes,texture_invalidations;
 unsigned scoped_program;
 int defer_barriers,elide_barriers,uniform_cache,partial_uniforms,rect_batch,pair_enabled,tile_enabled; unsigned pending_n; int pending_rect[64][5];
 uint64_t barriers,barriers_saved,uniform_calls,uniform_saved,rect_dispatches,rect_triangles;
 uint64_t scoped_draws,scoped_runs,scoped_switches;
 struct RGTileCache {int valid,native,seam,grid,n;int32_t geom[10],rows[GL_TILE_SURFACE_ROWS];int64_t bias[3];unsigned groups;} tile_cache[8];
 unsigned tile_next;uint64_t tile_hits,tile_misses;
 uint64_t batch_dispatches,batch_triangles,batch_texture_breaks,batch_tiles;
 int cross_on,cross_values[5],cross_rows[24];
 uint32_t queue[8192][4],seen[1024*512/32];
 uint64_t triangles,rasterized,blocks,copies,downloads,download_bytes,frames,uploads,upload_bytes,fallbacks;
} rg;
static uint32_t rg_bands(int y,int ht){return ht>0?band_mask(y/rg.sy,(y+ht-1)/rg.sy-y/rg.sy+1):0;}
int glr_active(void){return rg.px!=NULL;}
void glr_enable(int on){rg_requested=!!on;}
void glr_batch_stats(uint64_t*b,uint64_t*t,uint64_t*tiles,uint64_t*breaks){if(b)*b=rg.batch_dispatches;if(t)*t=rg.batch_triangles;if(tiles)*tiles=rg.batch_tiles;if(breaks)*breaks=rg.batch_texture_breaks;}
void glr_stats(uint64_t*t,uint64_t*r,uint64_t*b,uint64_t*d,uint64_t*bytes,uint64_t*f){if(t)*t=rg.triangles;if(r)*r=rg.rasterized;if(b)*b=rg.blocks;if(d)*d=rg.downloads;if(bytes)*bytes=rg.download_bytes;if(f)*f=rg.frames;}
static void rg_bind(void){glBindBufferBase(SSBO,4,rg.surface[0]);glBindBufferBase(SSBO,5,rg.surface[1]);}
static void rg_unbind(void){glBindBufferBase(SSBO,4,0);glBindBufferBase(SSBO,5,0);glBindBuffer(SSBO,0);}
/* R110: keep compute bindings across consecutive draws inside one synchronous
 * DMA2 command list. No SDL/legacy renderer call occurs inside an open run.
 * All other surface operations close the run before touching GL state.
 * R112 defers storage barriers only across independent output rectangles. */
/* Distinct output rectangles cannot share a destination word. Native
 * texture input is a separate read-only buffer. Flush before any overlap,
 * external GL operation, or the end of DMA. No dependency on pixel opacity. */
static void rg_scope_barrier(void){
 if(rg.pending_n){glMemoryBarrier(SHADER_STORAGE_BARRIER|BUFFER_UPDATE_BARRIER);rg.barriers++;if(rg.barriers_saved)rg.barriers_saved--;rg.pending_n=0;}
}
static void rg_scope_rect_kind(const int *p,int kind){
 int x=p[0],y=p[1],r=x+p[2],b=y+p[3];
 if(rg.pending_n==64)rg_scope_barrier();
 for(unsigned i=0;i<rg.pending_n;i++){const int*q=rg.pending_rect[i];if(q[4]==kind&&x<q[2]&&q[0]<r&&y<q[3]&&q[1]<b){rg_scope_barrier();break;}}
 int*q=rg.pending_rect[rg.pending_n++];q[0]=x;q[1]=y;q[2]=r;q[3]=b;q[4]=kind;
}
static void rg_scope_rect(const int*p){rg_scope_rect_kind(p,0);}
void glr_submission_stats(uint64_t*b,uint64_t*s,uint64_t*u,uint64_t*v){if(b)*b=rg.barriers;if(s)*s=rg.barriers_saved;if(u)*u=rg.uniform_calls;if(v)*v=rg.uniform_saved;}
static void pb_flush(void);
static void pb_depth_flush(void);
static void pb_flush_for_native(void);
static void pb_reset(void);
static void rg_scope_close(void){
 pb_flush();
 if(!rg.scoped_bound)return;
 if(live()){rg_scope_barrier();glUseProgram((unsigned)rg.scoped_prev);glBindBufferBase(SSBO,0,0);if(rg.native_bound){glBindBufferBase(SSBO,2,0);glBindBufferBase(SSBO,3,0);}if(rg.depth_bound)glBindBufferBase(SSBO,6,0);rg_unbind();}
 rg.native_bound=0;rg.depth_bound=0;rg.scoped_bound=0;rg.scoped_program=0;
}
void glr_depth_boundary(void){if(rg.depth_active){pb_depth_flush();rg.depth_active=0;if(++rg.depth_epoch==0)rg.depth_failed=1;}}
uint64_t glr_depth_draws(void){return rg.depth_draws;}
void glr_dma_begin(void){glr_depth_boundary();rg.dma_scope=rg.px&&rg.scoped_enabled;rg.texture_active=rg.px&&rg.texture_scope&&rg.narrow_texture;memset(rg.texture_clean,0,sizeof rg.texture_clean);rg.clut_valid=0;}
/* A clean bit proves equality of every word in a 64x16 native tile with
 * the uploaded shadow, only during this synchronous DMA invocation. */
void glr_native_invalidate(void){ng.source_ready=0;if(rg.texture_active){memset(rg.texture_clean,0,sizeof rg.texture_clean);rg.clut_valid=0;rg.texture_invalidations++;}}
void glr_native_write(int x0,int y0,int x1,int y1){
 if(x0<=x1&&y0<=y1){if(x0<0||y0<0||x1>=1024||y1>=512)ng.source_ready=0;else ng.source_ready&=~band_mask(y0,y1-y0+1);}
 if(!rg.texture_active||x0>x1||y0>y1)return;
 if(x0<0||y0<0||x1>=1024||y1>=512){glr_native_invalidate();return;}
 unsigned a=(unsigned)x0/64,b=(unsigned)x1/64;
 uint16_t mask=(uint16_t)(((UINT32_C(1)<<(b-a+1))-1)<<a);
 for(unsigned y=(unsigned)y0/16;y<=(unsigned)y1/16;y++)rg.texture_clean[y]&=(uint16_t)~mask;
 rg.clut_valid&=~band_mask(y0,y1-y0+1);
}
void glr_texture_scope_stats(uint64_t*c,uint64_t*s,uint64_t*i){if(c)*c=rg.texture_compared_bytes;if(s)*s=rg.texture_skipped_bytes;if(i)*i=rg.texture_invalidations;}

static int rg_flush_tri(void);
static void rg_failed(void);
void glr_dma_end(void){glr_depth_boundary();if(rg.rect_batch&&rg.batch_n&&!rg_flush_tri())rg_failed();rg_scope_close();rg.dma_scope=0;rg.texture_active=0;}
void glr_scope_stats(uint64_t*draws,uint64_t*runs,uint64_t*switches){if(draws)*draws=rg.scoped_draws;if(runs)*runs=rg.scoped_runs;if(switches)*switches=rg.scoped_switches;}
static void rg_scope_use_kind(unsigned prog,int native_only){
 if(native_only)pb_flush_for_native();else pb_flush();
 if(!rg.scoped_bound){glGetIntegerv(CURRENT_PROGRAM,&rg.scoped_prev);glBindBufferBase(SSBO,0,buffers[0]);rg_bind();rg.scoped_bound=1;rg.scoped_runs++;}
 /* R147: depth binding 6 is shared with batch jobs. Release it on program changes. */
 if(rg.depth_bound&&prog!=rg.depth_program){glBindBufferBase(SSBO,6,0);rg.depth_bound=0;}
 if(rg.scoped_program!=prog){glUseProgram(prog);rg.scoped_program=prog;rg.scoped_switches++;}
 rg.scoped_draws++;
}
static void rg_scope_use(unsigned prog){rg_scope_use_kind(prog,0);}
/* R172: shared indexed location lookup. The enum is an internal key, not
 * a GL location. All driver locations (including missing uniforms) are
 * obtained normally and cached for the lifetime of the linked program. */
typedef enum {RGU_CROSS_CFG,RGU_CROSS_ROWS,RGU_DIMS,RGU_E0_DIMS,RGU_FIXED_ATTR,RGU_GRID,RGU_N_DIMS,RGU_N_GRID,RGU_N_P,RGU_N_REPAIR,RGU_P,RGU_PB_COUNT,RGU_PB_TILE_BASE,RGU_PB_TILES,RGU_Q,RGU_REPAIR,RGU_TILE_COUNT,RGU_TILE_META,RGU_TILE_ROWS,RGU_Z_EPOCH,RGU_COUNT} RGUniformKey;
static const char *const rg_uniform_names[RGU_COUNT]={[RGU_CROSS_CFG]="cross_cfg[0]",[RGU_CROSS_ROWS]="cross_rows[0]",[RGU_DIMS]="dims[0]",[RGU_E0_DIMS]="e0_dims[0]",[RGU_FIXED_ATTR]="fixed_attr[0]",[RGU_GRID]="grid",[RGU_N_DIMS]="n_dims[0]",[RGU_N_GRID]="n_grid",[RGU_N_P]="n_p[0]",[RGU_N_REPAIR]="n_repair[0]",[RGU_P]="p[0]",[RGU_PB_COUNT]="pb_count",[RGU_PB_TILE_BASE]="pb_tile_base",[RGU_PB_TILES]="pb_tiles",[RGU_Q]="q[0]",[RGU_REPAIR]="repair[0]",[RGU_TILE_COUNT]="tile_count",[RGU_TILE_META]="tile_meta[0]",[RGU_TILE_ROWS]="tile_rows[0]",[RGU_Z_EPOCH]="z_epoch"};
static struct {unsigned p;RGUniformKey key;int loc,count;int data[49];} rg_uniforms[256];
static unsigned rg_uniform_count;
static uint16_t rg_uniform_index[512]; /* record index + 1, zero = empty */
#ifdef RG_UNIFORM_TEST
static uint64_t rg_uniform_probes;
#define RG_UNIFORM_PROBE() (++rg_uniform_probes)
#else
#define RG_UNIFORM_PROBE() ((void)0)
#endif
/* Diagnostic linear lookup uses the same records, including their values. */
static int rg_uniform_linear;
static unsigned rg_uniform_lookup(unsigned p,RGUniformKey key,int *loc){
 unsigned slot=(unsigned)(((uint32_t)p*UINT32_C(0x9e3779b1))^((uint32_t)key*UINT32_C(0x85ebca6b)));
 slot=(slot^(slot>>16))&511u;
 if(rg_uniform_linear){
  for(unsigned i=0;i<rg_uniform_count;i++){RG_UNIFORM_PROBE();if(rg_uniforms[i].p==p&&rg_uniforms[i].key==key){*loc=rg_uniforms[i].loc;return i;}}
 }
 unsigned free_slot=slot;
 for(;;){
  unsigned entry=rg_uniform_index[free_slot];RG_UNIFORM_PROBE();
  if(!entry)break;
  unsigned i=entry-1;
  if(rg_uniforms[i].p==p&&rg_uniforms[i].key==key){*loc=rg_uniforms[i].loc;return i;}
  free_slot=(free_slot+1)&511u;
 }
 *loc=glGetUniformLocation(p,rg_uniform_names[key]);
 unsigned i=rg_uniform_count;
 if(i<256){rg_uniforms[i].p=p;rg_uniforms[i].key=key;rg_uniforms[i].loc=*loc;rg_uniform_index[free_slot]=(uint16_t)(i+1);rg_uniform_count++;}
 return i;
}
/* Large tile tables are kept apart from small hot records. */
static struct {unsigned p;int loc,count;int data[GL_TILE_DENSE_ROWS];} rg_tile_uniforms[16];
static int rg_uniform_present(unsigned p,RGUniformKey key){int loc;rg_uniform_lookup(p,key,&loc);return loc>=0;}
/* R157: upload one changed interval of basic integer arrays. Query the
 * actual element location instead of assuming arithmetic on driver handles.
 * A small per-program cache avoids repeated element lookups. */
/* R173: index the existing 64-entry FIFO without changing eviction order.
 * Backward-shift deletion keeps probe chains reachable; no tombstones accumulate. */
static struct {unsigned p;int base,first,loc;} rg_delta_locations[64];
static uint8_t rg_delta_index[128]; /* record index + 1 */
static unsigned rg_delta_next,rg_delta_count;
static int rg_delta_linear;
#ifdef RG_UNIFORM_TEST
static uint64_t rg_delta_probes;
#define RG_DELTA_PROBE() (++rg_delta_probes)
#else
#define RG_DELTA_PROBE() ((void)0)
#endif
static unsigned rg_delta_hash(unsigned p,int base,int first){
 uint32_t h=(uint32_t)p*UINT32_C(0x9e3779b1)^(uint32_t)base*UINT32_C(0x85ebca6b)^(uint32_t)first*UINT32_C(0xc2b2ae35);
 h^=h>>16;return h&127u;
}
static int rg_delta_match(unsigned i,unsigned p,int base,int first){
 return rg_delta_locations[i].p==p&&rg_delta_locations[i].base==base&&rg_delta_locations[i].first==first;
}
static void rg_delta_remove(unsigned i){
 unsigned hole=rg_delta_hash(rg_delta_locations[i].p,rg_delta_locations[i].base,rg_delta_locations[i].first);
 while(rg_delta_index[hole]!=i+1)hole=(hole+1)&127u;
 for(unsigned scan=(hole+1)&127u;rg_delta_index[scan];scan=(scan+1)&127u){
  unsigned j=rg_delta_index[scan]-1;
  unsigned home=rg_delta_hash(rg_delta_locations[j].p,rg_delta_locations[j].base,rg_delta_locations[j].first);
  if(((hole-home)&127u)<((scan-home)&127u)){rg_delta_index[hole]=rg_delta_index[scan];hole=scan;}
 }
 rg_delta_index[hole]=0;
}
static int rg_delta_location(unsigned p,const char*n,int base,int first){
 if(!first)return base;
 if(rg_delta_linear){
  for(unsigned i=0;i<rg_delta_count;i++){RG_DELTA_PROBE();if(rg_delta_match(i,p,base,first))return rg_delta_locations[i].loc;}
 }else{
  unsigned slot=rg_delta_hash(p,base,first);
  for(;;){unsigned e=rg_delta_index[slot];RG_DELTA_PROBE();if(!e)break;
   if(rg_delta_match(e-1,p,base,first))return rg_delta_locations[e-1].loc;
   slot=(slot+1)&127u;
  }
 }
 char name[48];const char *br=strchr(n,'[');if(!br)return -1;
 snprintf(name,sizeof name,"%.*s[%d]",(int)(br-n),n,first);int loc=glGetUniformLocation(p,name);
 unsigned i=rg_delta_next;rg_delta_next=(i+1)&63u;
 if(rg_delta_count==64)rg_delta_remove(i);else rg_delta_count++;
 rg_delta_locations[i].p=p;rg_delta_locations[i].base=base;rg_delta_locations[i].first=first;rg_delta_locations[i].loc=loc;
 unsigned slot=rg_delta_hash(p,base,first);while(rg_delta_index[slot])slot=(slot+1)&127u;rg_delta_index[slot]=(uint8_t)(i+1);
 return loc;
}
static void rg_uniform(unsigned p,RGUniformKey key,int count,const int*v){
 int loc;unsigned i=rg_uniform_lookup(p,key,&loc);
 if(loc<0)return;
 int *data=NULL,*valid=NULL;
 if(rg.uniform_cache&&key==RGU_TILE_ROWS&&count<=GL_TILE_DENSE_ROWS){
  for(unsigned j=0;j<16;j++)if(!rg_tile_uniforms[j].p||(rg_tile_uniforms[j].p==p&&rg_tile_uniforms[j].loc==loc)){
   rg_tile_uniforms[j].p=p;rg_tile_uniforms[j].loc=loc;data=rg_tile_uniforms[j].data;valid=&rg_tile_uniforms[j].count;break;
  }
 }else if(rg.uniform_cache&&i<256&&count<=49){data=rg_uniforms[i].data;valid=&rg_uniforms[i].count;}
 int first=0,words=count,upload_loc=loc;
 if(data){
  if(*valid>=count&&!memcmp(data,v,(size_t)count*sizeof(int))){rg.uniform_saved++;return;}
  if(rg.partial_uniforms&&count>=8&&(key==RGU_TILE_ROWS||key==RGU_P||key==RGU_N_P)){
   GLUniformDelta d=gl_uniform_delta(data,*valid,v,count);
   if(count-d.count>=8){int at=rg_delta_location(p,rg_uniform_names[key],loc,d.first);if(at>=0){first=d.first;words=d.count;upload_loc=at;}}
  }
  memcpy(data,v,(size_t)count*sizeof(int));if(count>*valid)*valid=count;
 }
 glUniform1iv(upload_loc,words,v+first);rg.uniform_calls++;
}
/* R160: pack four dense coverage rows per vector, avoiding large scalar
 * constant arrays on drivers that allocate one register per element. */
static int rg_tile_upload(unsigned prog,int count,const int32_t*rows){
 int padded=(count+3)&~3, data[GL_TILE_DENSE_ROWS];
 if(count<=0||padded>GL_TILE_DENSE_ROWS)return 0;
 memcpy(data,rows,count*sizeof(int));memset(data+count,0,(padded-count)*sizeof(int));
 int loc;rg_uniform_lookup(prog,RGU_TILE_ROWS,&loc);
 /* Compact programs without a tile_rows uniform use the storage-buffer
  * variant. Binding 7 is private to this dispatch, shared with batch jobs
  * only after the existing scope/ordering boundaries. */
 if(loc<0){
  if(!rg.tile_ssbo)glGenBuffers(1,&rg.tile_ssbo);if(!rg.tile_ssbo)return 0;
  if(!rg.uniform_cache||rg.tile_ssbo_count!=count||memcmp(rg.tile_ssbo_rows,rows,count*sizeof(int32_t))){
   glBindBuffer(SSBO,rg.tile_ssbo);glBufferData(SSBO,count*sizeof(int32_t),rows,STREAM_DRAW);glBindBuffer(SSBO,0);
   if(!clean_errors()){rg.tile_ssbo_count=0;return 0;}memcpy(rg.tile_ssbo_rows,rows,count*sizeof(int32_t));rg.tile_ssbo_count=count;
  }
  glBindBufferBase(SSBO,7,rg.tile_ssbo);rg.tile_ssbo_bound=1;
  if(!clean_errors()){glBindBufferBase(SSBO,7,0);glBindBuffer(SSBO,0);rg.tile_ssbo_bound=0;return 0;}return 1;
 }
 int first=0,words=padded;
 if(rg.uniform_cache)for(unsigned j=0;j<16;j++)if(!rg_tile_uniforms[j].p||rg_tile_uniforms[j].p==prog){
  int *old=rg_tile_uniforms[j].data,*valid=&rg_tile_uniforms[j].count;
  rg_tile_uniforms[j].p=prog;rg_tile_uniforms[j].loc=loc;
  if(*valid>=padded&&!memcmp(old,data,padded*sizeof(int))){rg.uniform_saved++;return 1;}
  if(rg.partial_uniforms){GLUniformDelta d=gl_uniform_delta(old,*valid,data,padded);int start=d.first&~3,end=(d.first+d.count+3)&~3;
   if(padded-(end-start)>=8){int at=rg_delta_location(prog,"tile_rows[0]",loc,start/4);if(at>=0){loc=at;first=start;words=end-start;}}}
  memcpy(old,data,padded*sizeof(int));if(padded>*valid)*valid=padded;break;
 }
 glUniform4iv(loc,words/4,data+first);rg.uniform_calls++;return 1;
}
static void rg_tile_unbind(void){if(rg.tile_ssbo_bound){glBindBufferBase(SSBO,7,0);glBindBuffer(SSBO,0);rg.tile_ssbo_bound=0;}}

/* Keep the original SDL context usable when returning to menu/Software. */
typedef struct {int program,vao,draw,read,view[4],scissor[4];unsigned char enabled[7],mask[4];float clear[4];} RGState;
static const unsigned rg_caps[]={0x0be2,0x0b71,0x0b90,0x0b44,0x0c11,0x8c89,0x8db9};
static void rg_state_begin(RGState*s){glGetIntegerv(CURRENT_PROGRAM,&s->program);glGetIntegerv(0x85b5,&s->vao);glGetIntegerv(0x8ca6,&s->draw);glGetIntegerv(0x8caa,&s->read);glGetIntegerv(0x0ba2,s->view);glGetIntegerv(0x0c10,s->scissor);rgGetBooleanv(0x0c23,s->mask);rgGetFloatv(0x0c22,s->clear);for(unsigned i=0;i<7;i++){s->enabled[i]=rgIsEnabled(rg_caps[i]);rgDisable(rg_caps[i]);}rgColorMask(1,1,1,1);rgBindVertexArray(rg.vao);}
static void rg_state_end(const RGState*s){rgBindFramebuffer(0x8ca9,s->draw);rgBindFramebuffer(0x8ca8,s->read);rgViewport(s->view[0],s->view[1],s->view[2],s->view[3]);rgScissor(s->scissor[0],s->scissor[1],s->scissor[2],s->scissor[3]);for(unsigned i=0;i<7;i++){if(s->enabled[i])rgEnable(rg_caps[i]);else rgDisable(rg_caps[i]);}rgColorMask(s->mask[0],s->mask[1],s->mask[2],s->mask[3]);rgClearColor(s->clear[0],s->clear[1],s->clear[2],s->clear[3]);rgBindVertexArray(s->vao);glUseProgram(s->program);}
static unsigned rg_graphics(const char*vs,const char*fs){unsigned s[2]={glCreateShader(0x8b31),glCreateShader(0x8b30)},p=0;const char*srcs[]={vs,fs};int ok=0;for(int i=0;i<2;i++){if(!s[i])goto done;glShaderSource(s[i],1,&srcs[i],NULL);glCompileShader(s[i]);glGetShaderiv(s[i],COMPILE_STATUS,&ok);if(!ok){char msg[2048]={0};glGetShaderInfoLog(s[i],sizeof msg,NULL,msg);fprintf(stderr,"Resident GL shader: %s\n",msg);goto done;}}p=glCreateProgram();if(!p)goto done;glAttachShader(p,s[0]);glAttachShader(p,s[1]);glLinkProgram(p);glGetProgramiv(p,LINK_STATUS,&ok);if(!ok){char msg[2048]={0};glGetProgramInfoLog(p,sizeof msg,NULL,msg);fprintf(stderr,"Resident GL link: %s\n",msg);glDeleteProgram(p);p=0;}done:for(int i=0;i<2;i++)if(s[i])glDeleteShader(s[i]);return p;}
/* CPU interpolation's exact double expression is retained for near UV ties.
 * Unlike the old transactional path the GPU does not return an ambiguity
 * sentinel. Keep perspective as compute so coverage uses the exact grid. */
static int rg_replace(char **source,const char *old,const char *new){char*s=*source,*at=strstr(s,old);if(!at)return 0;size_t a=at-s,b=strlen(old),c=strlen(new),n=strlen(s);char*t=malloc(n-b+c+1);if(!t)return 0;memcpy(t,s,a);memcpy(t+a,new,c);memcpy(t+a+c,at+b,n-a-b+1);free(s);*source=t;return 1;}
static char *rg_draw_source(int perspective,int raster,int wide){
 const char *start=strstr(high_shader,"int edge(");const char *end=strstr(high_shader,"#if QUAD_BATCH\nvoid overlay_store");if(!start||!end)return NULL;
 const char*prefix="#version 430\n#define ROW_SCHEDULE 0\n#define QUAD_BATCH 0\n#define SUBPIXEL 1\nlayout(std430,binding=0) readonly buffer Input { uint src[]; };\nlayout(std430,binding=4) buffer Resident15 { uint native_px[]; };\nlayout(std430,binding=5) buffer ResidentRGB { uint rgb_px[]; };\nuniform int p[49]; uniform int grid; uniform int dims[2]; uniform int repair[8]; const int compact=0;\n";
 const char *body="void pixel(ivec2 q){if(any(lessThan(q,ivec2(0)))||q.x>=p[2]||q.y>=p[3])return;int i=(q.y+p[1])*dims[0]+q.x+p[0];uint old=0u,oldrgb=0u;uvec2 a=draw_pixel(q,p[2],old,oldrgb);if(a.x<65536u){native_px[i]=a.x;if((p[10]&32)!=0)rgb_px[i]=a.y;}}\n";
 const char *main=raster?"void main(){pixel(ivec2(gl_FragCoord.xy)-ivec2(p[0],p[1]));}\n":"layout(local_size_x=8,local_size_y=8) in;void main(){pixel(ivec2(gl_GlobalInvocationID.xy));}\n";
 const char*def=perspective?"#define PERSPECTIVE 1\n":"#define PERSPECTIVE 0\n";
 size_t len=strlen(prefix)+strlen(def)+(size_t)(end-start)+strlen(body)+strlen(main)+1;
 char*s=malloc(len);if(!s)return NULL;snprintf(s,len,"%s%s%.*s%s%s",prefix,def,(int)(end-start),start,body,main);
 /* Direct path resolves tie with the same precise FP64 computation rather
  * than leaving a hole. This may differ by a texel at exact ties on some GPUs. */
 const char*guard="if(f<1e-9lf||f>1.0lf-1e-9lf)return -1;";char*t=strstr(s,guard);if(t)memset(t,' ',strlen(guard));
 /* R148: defer resident destination reads until coverage is known. Mask
  * tests need only the 15-bit word; transparent and opaque texels never
  * read RGB (or any destination at all when mask testing is disabled).
  * Native, paired, tiled and depth variants derive from this same source. */
 if(!rg_replace(&s,"if((p[18]&2)!=0&&(old&32768u)!=0u)return uvec2(65536u,0u);", "")||
 !rg_replace(&s,"precise vec3 w=vec3(e)*uintBitsToFloat(uint(p[38]));", "int dest_index=pixel.y*dims[0]+pixel.x; if((p[18]&2)!=0){old=native_px[dest_index];if((old&32768u)!=0u)return uvec2(65536u,0u);} precise vec3 w=vec3(e)*uintBitsToFloat(uint(p[38]));")||
 !rg_replace(&s,"if(semi){native=blend", "if(semi){if((p[18]&2)==0)old=native_px[dest_index];if((p[10]&32)!=0)oldrgb=rgb_px[dest_index];native=blend")){free(s);return NULL;}
 /* R149: sample texture before shading. In a sustained additive effect a
  * destination already saturated in both surfaces cannot grow further.
  * Reject only when the source actually blends and the outgoing mask bit
  * equals the existing one. Opaque texels can still replace white pixels.
  * Retain exact shading and blending for every other sample. */
 if(!rg_replace(&s,"ivec3 col=ivec3(p[19],p[20],p[21]);if((p[10]&8)!=0)col=ivec3(attr(0,e,w),attr(1,e,w),attr(2,e,w));", "uint tex=0u;")||
 !rg_replace(&s,"int d=(p[10]&16)!=0?dither[((pixel.y/p[35])&3)*4+((pixel.x/p[34])&3)]:0;uint mask=0u;", "uint mask=0u;")||
 !rg_replace(&s,"semi=semi&&mask!=0u;ivec3 tr=rgb(t);", "semi=semi&&mask!=0u;tex=t;} if(semi){if((p[18]&2)==0)old=native_px[dest_index];if((p[10]&32)!=0)oldrgb=rgb_px[dest_index];uint outmask=mask|((p[18]&1)!=0?32768u:0u);if((p[14]==1||p[14]==3)&&old==(32767u|outmask)&&((p[10]&32)==0||oldrgb==16777215u))return uvec2(65536u,0u);} ivec3 col=ivec3(p[19],p[20],p[21]);if((p[10]&3)!=3&&(p[10]&8)!=0)col=ivec3(attr(0,e,w),attr(1,e,w),attr(2,e,w));int d=(p[10]&3)!=3&&(p[10]&16)!=0?dither[((pixel.y/p[35])&3)*4+((pixel.x/p[34])&3)]:0;if((p[10]&1)!=0){ivec3 tr=rgb(tex);")||
 !rg_replace(&s,"if(semi){if((p[18]&2)==0)old=native_px[dest_index];if((p[10]&32)!=0)oldrgb=rgb_px[dest_index];native=blend", "if(semi){native=blend")){free(s);return NULL;}
 if(wide){
 /* A bounded 1/256 grid needs up to 45 bits for integer edge products.
  * Binary64 represents every such integer exactly (unlike binary32).
  * Keep original CPU weights for the near-rounding path. */
 if(!rg_replace(&s,"int edge(ivec2 a,ivec2 b,ivec2 q){ivec2 d=b-a,z=q-a;return d.x*z.y-d.y*z.x;}","double edge(ivec2 a,ivec2 b,ivec2 q){dvec2 d=dvec2(b)-dvec2(a),z=dvec2(q)-dvec2(a);return d.x*z.y-d.y*z.x;}")||
 !rg_replace(&s,"int attr(int i,ivec3 e,vec3 w)","int attr(int i,dvec3 e,vec3 w)")||
 !rg_replace(&s,"ivec3 e=ivec3(edge(b,c,q),edge(c,a,q),edge(a,b,q));","dvec3 e=dvec3(edge(b,c,q),edge(c,a,q),edge(a,b,q));")||
 !rg_replace(&s,"lessThan(e+ivec3(bias(b,c),bias(c,a),bias(a,b)),ivec3(0))","lessThan(e+(repair[0]!=0?dvec3(packDouble2x32(uvec2(repair[2],repair[3])),packDouble2x32(uvec2(repair[4],repair[5])),packDouble2x32(uvec2(repair[6],repair[7]))):dvec3(bias(b,c),bias(c,a),bias(a,b))),dvec3(0))")||
 !rg_replace(&s,"int attr(int i,dvec3 e,vec3 w)","dvec3 weights(dvec3 e){precise dvec3 v=e*packDouble2x32(uvec2(uint(p[36]),uint(p[37])));if(repair[0]!=0&&any(lessThan(e,dvec3(0)))){v=max(v,dvec3(0));precise double sum=v.x+v.y+v.z;if(sum>0.0)v/=sum;}return v;}\nint attr(int i,dvec3 e,vec3 w)")||
 !rg_replace(&s,"precise dvec3 dw=dvec3(e)*inv;","precise dvec3 dw=weights(e);")||
 !rg_replace(&s,"precise vec3 w=vec3(e)*uintBitsToFloat(uint(p[38]));","precise vec3 w=repair[0]!=0?vec3(weights(e)):vec3(e)*uintBitsToFloat(uint(p[38]));")||
 !rg_replace(&s,"uint t=texel(u,v);if(t==0u)","uint t=texel(u,v);if((p[10]&4)!=0&&(t&32768u)!=0u&&(repair[1]!=0||(repair[0]!=0&&any(lessThan(e+dvec3(bias(b,c),bias(c,a),bias(a,b)),dvec3(0))))))return uvec2(65536u,0u);if(t==0u)")){free(s);return NULL;}
 if(perspective&&!rg_replace(&s,"precise dvec3 dw=dvec3(e)*inv;","precise dvec3 dw=weights(e);")){free(s);return NULL;}
 }
 return s;
}
/* R154: dense one-word tile rows, with no extra SSBO bindings. */
static const char rg_tile_shader[]="uniform ivec4 tile_rows[192];uniform int tile_meta[4];\n"
 "uint tile_word(int i){return uint(tile_rows[i>>2][i&3]);}\n"
 "ivec2 tile_xy(uint k,int first,int count){int lo=first,hi=first+count;while(lo<hi){int m=(lo+hi)/2;if(k>=(tile_word(m)&1048575u))lo=m+1;else hi=m;}uint prev=lo==first?0u:(tile_word(lo-1)&1048575u);uint packed_row=tile_word(lo);return ivec2(int(k-prev+(packed_row>>20)),lo-first)*8+ivec2(gl_LocalInvocationID.xy);}\n";
static char *rg_tile_source(char*s){
 if(!s)return NULL;
 const char*main="layout(local_size_x=8,local_size_y=8) in;void main(){pixel(ivec2(gl_GlobalInvocationID.xy));}";
 const char*body="layout(local_size_x=8,local_size_y=8) in;void main(){if(tile_meta[0]==0){pixel(ivec2(gl_GlobalInvocationID.xy));return;}uint k=gl_WorkGroupID.x+gl_WorkGroupID.y*gl_NumWorkGroups.x;if(k<uint(tile_meta[0]))pixel(tile_xy(k,0,tile_meta[1]));}";
 size_t len=strlen(rg_tile_shader)+strlen(body)+1;char*tail=malloc(len);if(!tail){free(s);return NULL;}snprintf(tail,len,"%s%s",rg_tile_shader,body);
 int ok=rg_replace(&s,main,tail);free(tail);if(!ok){free(s);return NULL;}return s;
}
/* A large indexed constant array can trigger a vendor-specific compiler
 * resource failure even when the advertised scalar uniform limit suffices.
 * NVIDIA uses the SSBO form first; all drivers can try the alternate form. */
static unsigned rg_compile_compact(const char*src,const char*label){
 unsigned prog=0;char name[160];
 for(int attempt=0;attempt<2&&!prog;attempt++){
  int storage=attempt?!rg.tile_storage:rg.tile_storage;
  snprintf(name,sizeof name,"%s (%s)",label,storage?"SSBO coverage":"packed uniform coverage");
  if(!storage){prog=compile_program_named(src,name);continue;}
  size_t n=strlen(src)+1;char*copy=malloc(n);if(!copy)continue;memcpy(copy,src,n);
  if(rg_replace(&copy,"uniform ivec4 tile_rows[192];","layout(std430,binding=7) readonly buffer TileRows{int tile_rows[];};")&&rg_replace(&copy,"uint(tile_rows[i>>2][i&3])","uint(tile_rows[i])"))prog=compile_program_named(copy,name);
  free(copy);
 }
 return prog;
}
static unsigned rg_compile_tile(char*s,const char*label){
 if(!s)return 0;unsigned prog=0;
 if(rg.tile_enabled){size_t n=strlen(s)+1;char*copy=malloc(n);if(copy){memcpy(copy,s,n);copy=rg_tile_source(copy);if(copy){prog=rg_compile_compact(copy,label);free(copy);}}}
 if(!prog){clean_errors();prog=compile_program_named(s,"resident rectangular fallback");}free(s);return prog;
}
/* Geometry-only cache: an unchanged bounding box, three positions, grid,
 * sampling mode and repair coefficients prove an identical plan. Never
 * cache shading, VRAM data or visibility across submissions. */
static int rg_tile_cached(const int32_t*p,const int64_t*bias,int seam,int native,int32_t*out,unsigned*groups){
 for(unsigned i=0;i<8;i++){const struct RGTileCache*c=&rg.tile_cache[i];
  if(c->valid&&c->grid==p[49]&&c->native==native&&c->seam==seam&&!memcmp(c->geom,p,10*sizeof(int32_t))&&(!seam||!memcmp(c->bias,bias,3*sizeof(int64_t)))){
   *groups=c->groups;if(c->n>0)memcpy(out,c->rows,c->n*sizeof(int32_t));rg.tile_hits++;return c->n;
  }
 }
 int n=gl_tile_plan_dense(p,bias,seam,native,out,GL_TILE_SURFACE_ROWS,groups);rg.tile_misses++;
 struct RGTileCache*c=&rg.tile_cache[rg.tile_next++%8];c->valid=1;c->grid=p[49];c->native=native;c->seam=seam;c->n=n;c->groups=*groups;memcpy(c->geom,p,10*sizeof(int32_t));if(seam)memcpy(c->bias,bias,3*sizeof(int64_t));if(n>0)memcpy(c->rows,out,n*sizeof(int32_t));return n;
}
void glr_tile_plan_stats(uint64_t*hits,uint64_t*misses){if(hits)*hits=rg.tile_hits;if(misses)*misses=rg.tile_misses;}
static void rg_triangle_dispatch(unsigned prog,const int32_t*p,const int64_t bias[3],int seam,int native){
 int32_t rows[GL_TILE_DENSE_ROWS],meta[4]={0};unsigned rect=gl_tile_rect_groups(p),groups=0;
 if(rg.tile_enabled&&rect>=256&&rg_uniform_present(prog,RGU_TILE_META)){int n=rg_tile_cached(p,bias,seam,native,rows,&groups);if(n>0&&groups<=rect-rect/4&&rg_tile_upload(prog,n,rows)){meta[0]=(int)groups;meta[1]=n;}}
 rg_uniform(prog,RGU_TILE_META,4,meta);
 if(meta[0]){unsigned gx,gy;gl_dispatch_grid(groups,1024,&gx,&gy);glDispatchCompute(gx,gy,1);}
 else glDispatchCompute((p[2]+7)/8,(p[3]+7)/8,1);
 rg_tile_unbind();
}
/* Native precise raster samples at integer coordinates, not the enhanced
 * pixel centers. Retain FP64 rounding near ties as in the existing shader. */
/* R135: depth is an enhanced-only, GPU-owned visibility buffer. Each
 * authenticated opaque run has its own epoch; unclassified draws split it.
 * No depth writes occur for transparent texels or rejected samples. */
static char*rg_depth_source(void){
 char*s=rg_draw_source(1,0,1);if(!s)return NULL;
 int ok=rg_replace(&s,"const int compact=0;","const int compact=0; layout(std430,binding=6) buffer TrueDepth{uvec2 zbuf[];}; uniform int z_epoch; float z_sample; bool z_blended; int z_index;")&&
 rg_replace(&s,"uint tex=0u;","precise dvec3 zw=weights(e); z_sample=float(zw.x*depth(0)+zw.y*depth(1)+zw.z*depth(2)); z_blended=false; if(!(z_sample>0.0))return uvec2(65536u,0u); uvec2 old_depth=zbuf[z_index]; if(old_depth.x==uint(z_epoch)&&floatBitsToUint(z_sample)<old_depth.y)return uvec2(65536u,0u); uint tex=0u;")&&
 rg_replace(&s,"if(semi){native=blend","z_blended=semi; if(semi){native=blend")&&
 rg_replace(&s,"uvec2 a=draw_pixel(q,p[2],old,oldrgb);","z_index=i;uvec2 a=draw_pixel(q,p[2],old,oldrgb);")&&
 rg_replace(&s,"if(a.x<65536u){native_px[i]=a.x;","if(a.x<65536u&&z_sample>0.0){if(!z_blended)zbuf[i]=uvec2(uint(z_epoch),floatBitsToUint(z_sample));native_px[i]=a.x;");
 if(!ok){free(s);return NULL;}return s;
}
static int rg_depth_init(void){
 if(rg.depth_failed)return 0;if(rg.depth_program&&rg.depth_buffer)return 1;
 rg_scope_close();int max=0;glGetIntegerv(0x90de,&max);size_t bytes=(size_t)rg.w*rg.h*8;
 if(max<=0||bytes>(size_t)max)goto fail;
 char*s=rg_depth_source();if(!s)goto fail;
 rg.depth_program=rg_compile_tile(s,"True 3D depth compact");if(!rg.depth_program)goto fail;
 void(*clear)(unsigned,unsigned,unsigned,unsigned,const void*)=NULL;void*fn=rg_resolve("glClearBufferData");memcpy(&clear,&fn,sizeof clear);if(!clear)goto fail;
 glGenBuffers(1,&rg.depth_buffer);if(!rg.depth_buffer)goto fail;glBindBuffer(SSBO,rg.depth_buffer);glBufferData(SSBO,bytes,NULL,STREAM_DRAW);uint32_t zero=0;clear(SSBO,0x8236,0x8d94,0x1405,&zero);glBindBuffer(SSBO,0);glMemoryBarrier(BUFFER_UPDATE_BARRIER|SHADER_STORAGE_BARRIER);if(!clean_errors())goto fail;
 rg.depth_epoch=1;return 1;
 fail:rg.depth_failed=1;if(rg.depth_buffer){glDeleteBuffers(1,&rg.depth_buffer);rg.depth_buffer=0;}if(rg.depth_program){glDeleteProgram(rg.depth_program);rg.depth_program=0;}clean_errors();return 0;
}
static char *ng_draw_source(int perspective){
  char *s=rg_draw_source(perspective,0,1);if(!s)return NULL;
  if(!rg_replace(&s,"binding=4) buffer Resident15","binding=2) buffer Resident15")||!rg_replace(&s,"binding=5) buffer ResidentRGB","binding=3) buffer ResidentRGB")||!rg_replace(&s,"q=scale*pixel+scale/2","q=scale*pixel")||
     !rg_replace(&s,"int attr(int i,dvec3 e,vec3 w){","uniform int fixed_attr[11];ivec2 native_sample;\nint attr(int i,dvec3 e,vec3 w){if(fixed_attr[0]!=0){ivec2 a=ivec2(p[4],p[5]),b=ivec2(p[6],p[7]),c=ivec2(p[8],p[9]);if(fixed_attr[0]==1||all(greaterThanEqual(e+dvec3(bias(b,c),bias(c,a),bias(a,b)),dvec3(0)))){ivec2 d=native_sample-a/256;precise double v=double(p[19+i])*65536.0lf+double(fixed_attr[1+i])*double(d.x)+double(fixed_attr[6+i])*double(d.y)+32768.0lf;return clamp(int(floor(v/65536.0lf)),0,255);}}")||
     !rg_replace(&s,"dvec3 e=dvec3(edge(b,c,q),edge(c,a,q),edge(a,b,q));","native_sample=pixel;dvec3 e=dvec3(edge(b,c,q),edge(c,a,q),edge(a,b,q));")){free(s);return NULL;}
 return s;
}
static int ng_init(void){
 if(ng.disabled)return 0;if(ng.program[0]&&ng.program[1])return 1;
 for(int i=0;i<2;i++){ng.program[i]=rg_compile_tile(ng_draw_source(i),i?"native perspective compact":"native affine compact");if(!ng.program[i])goto fail;}
 ng.stage[0]=malloc(1024u*512u*8u);if(!ng.stage[0])goto fail;
 ng.gather=compile_program("#version 430\nlayout(local_size_x=8,local_size_y=8)in;layout(std430,binding=4)readonly buffer N{uint n[];};layout(std430,binding=5)readonly buffer C{uint c[];};layout(std430,binding=6)writeonly buffer O{uvec2 outp[];};uniform int q[160];void main(){int r=int(gl_WorkGroupID.z)*5;ivec2 p=ivec2(gl_GlobalInvocationID.xy);if(p.x>=q[r+2]||p.y>=q[r+3])return;int i=(p.y+q[r+1])*1024+p.x+q[r];outp[q[r+4]+p.y*q[r+2]+p.x]=uvec2(n[i],c[i]);}");
 /* R164: two native 16-bit pixels share a word; each RGB value keeps
  * its own word (including a validation flag). Odd row tails use two words.
  * Separate optional program preserves the original path on compile failure. */
 const char*cache=getenv("HYBRID_GL_CACHE_NATIVE_COPY_SOURCE");ng.cache_source=!cache||strcmp(cache,"0");
 const char*overwrite=getenv("HYBRID_GL_SKIP_COPY_OVERWRITE");ng.skip_copy_overwrite=!overwrite||strcmp(overwrite,"0");
 const char*packed=getenv("HYBRID_GL_PACK_NATIVE_READBACK");
 if(!packed||strcmp(packed,"0")){
  ng.gather_packed=compile_program("#version 430\nlayout(local_size_x=8,local_size_y=8)in;layout(std430,binding=4)readonly buffer N{uint n[];};layout(std430,binding=5)readonly buffer C{uint c[];};layout(std430,binding=6)writeonly buffer O{uint outp[];};uniform int q[160];void main(){int r=int(gl_WorkGroupID.z)*5;ivec2 p=ivec2(gl_GlobalInvocationID.xy);int w=q[r+2],x=p.x*2;if(x>=w||p.y>=q[r+3])return;int i=(p.y+q[r+1])*1024+x+q[r],o=q[r+4]+p.y*(3*(w/2)+2*(w%2))+p.x*3;uint a=n[i],b=x+1<w?n[i+1]:0u;outp[o]=(a&65535u)|((b&65535u)<<16);outp[o+1]=c[i]|(a>65535u?0x80000000u:0u);if(x+1<w)outp[o+2]=c[i+1]|(b>65535u?0x80000000u:0u);}");
  if(!clean_errors()&&ng.gather_packed){glDeleteProgram(ng.gather_packed);ng.gather_packed=0;}
 }
 glGenBuffers(1,&ng.output);if(!ng.gather||!ng.output)goto fail;glBindBuffer(SSBO,ng.output);glBufferData(SSBO,1024u*512u*8u,NULL,STREAM_READ);
 glGenBuffers(2,ng.surface);if(!ng.surface[0]||!ng.surface[1])goto fail;
 for(int i=0;i<2;i++){glBindBuffer(SSBO,ng.surface[i]);glBufferData(SSBO,1024u*512u*4u,NULL,STREAM_DRAW);}
 glBindBuffer(SSBO,0);if(!clean_errors())goto fail;return 1;
 fail:ng.disabled=1;return 0;
}
/* R115: independent native and enhanced sample grids in one dispatch.
 * Both kernels retain their original arithmetic. Z selects the surface. */
static unsigned ng_pair_program(int perspective,int wide){
 unsigned k=perspective+2*wide;if(ng.pair[k]||(ng.pair_failed&(1u<<k)))return ng.pair[k];
 char*n=ng_draw_source(perspective),*e=rg_draw_source(perspective,0,wide),*src=NULL;
 const char*main="layout(local_size_x=8,local_size_y=8) in;void main(){pixel(ivec2(gl_GlobalInvocationID.xy));}";
 if(!n||!e||!rg_replace(&n,main,"")||!rg_replace(&e,main,"")||!rg_replace(&n,"#version 430\n","")||!rg_replace(&e,"#version 430\n","")||!rg_replace(&e,"layout(std430,binding=0) readonly buffer Input { uint src[]; };", ""))goto done;
 const char*names[]={"Resident15","ResidentRGB","native_px","rgb_px","p","grid","dims","repair","compact","edge","bias","readpx","texel","rgb","attr","depth","uv_fast","uv_attr","dither","blend","draw_pixel","pixel","weights"};
 char pre[2048]="#version 430\n",post[1024]="";
 for(unsigned i=0;i<sizeof names/sizeof *names;i++){size_t a=strlen(pre),b=strlen(post);snprintf(pre+a,sizeof pre-a,"#define %s n_%s\n",names[i],names[i]);snprintf(post+b,sizeof post-b,"#undef %s\n",names[i]);}
 const char*tail="layout(local_size_x=8,local_size_y=8) in;void main(){uint k=gl_WorkGroupID.x+gl_WorkGroupID.y*gl_NumWorkGroups.x;if(tile_meta[2]>0){uint ng=uint(tile_meta[0]);if(k<ng)n_pixel(tile_xy(k,0,tile_meta[1]));else if(k<uint(tile_meta[2]))pixel(tile_xy(k-ng,tile_meta[1],tile_meta[3]-tile_meta[1]));return;}uint nx=uint((n_p[2]+7)/8),ny=uint((n_p[3]+7)/8),ex=uint((p[2]+7)/8),ey=uint((p[3]+7)/8);ivec2 local=ivec2(gl_LocalInvocationID.xy);if(k<nx*ny)n_pixel(ivec2(k%nx,k/nx)*8+local);else{k-=nx*ny;if(k<ex*ey)pixel(ivec2(k%ex,k/ex)*8+local);}}\n";
 size_t len=strlen(pre)+strlen(n)+strlen(post)+strlen(e)+strlen(rg_tile_shader)+strlen(tail)+8;src=malloc(len);if(!src)goto done;snprintf(src,len,"%s%s\n%s%s\n%s%s",pre,n,post,e,rg_tile_shader,tail);if(rg.tile_enabled)ng.pair[k]=rg_compile_compact(src,"native/enhanced paired compact");
 const char*legacy="layout(local_size_x=8,local_size_y=8) in;void main(){uint k=gl_WorkGroupID.x+gl_WorkGroupID.y*gl_NumWorkGroups.x;uint nx=uint((n_p[2]+7)/8),ny=uint((n_p[3]+7)/8),ex=uint((p[2]+7)/8),ey=uint((p[3]+7)/8);ivec2 local=ivec2(gl_LocalInvocationID.xy);if(k<nx*ny)n_pixel(ivec2(k%nx,k/nx)*8+local);else{k-=nx*ny;if(k<ex*ey)pixel(ivec2(k%ex,k/ex)*8+local);}}\n";
 if(!ng.pair[k]){clean_errors();snprintf(src,len,"%s%s\n%s%s\n%s",pre,n,post,e,legacy);ng.pair[k]=compile_program_named(src,"native/enhanced paired rectangular fallback");}
 done:free(n);free(e);free(src);if(!ng.pair[k])ng.pair_failed|=1u<<k;return ng.pair[k];
}
/* Only contiguous missing row bands are uploaded. Preserve holes occupied
 * by uncommitted GPU writes and reduce driver calls for adjacent bands. */
static void ng_upload_bands(const uint16_t*vram,const uint32_t*rgb,uint32_t bands){
 const size_t band=1024u*16u;
 for(unsigned b=0;b<32;){if(!(bands&(1u<<b))){b++;continue;}unsigned first=b;while(b<32&&(bands&(1u<<b)))b++;
  size_t off=(size_t)first*band,n=(size_t)(b-first)*band;for(size_t j=0;j<n;j++)ng.stage[0][off+j]=vram[off+j];
  glBindBuffer(SSBO,ng.surface[0]);glBufferSubData(SSBO,off*4,n*4,ng.stage[0]+off);
  glBindBuffer(SSBO,ng.surface[1]);glBufferSubData(SSBO,off*4,n*4,rgb+off);ng.upload_calls+=2;ng.upload_bytes+=n*8;
 }
}
/* Source-only bands uploaded by a successful copy remain valid until the
 * native transaction ends. Dirty bands are independently authoritative.
 * Never retain CPU-backed copies across a transaction boundary. */
static uint32_t ng_fresh(uint32_t bits){return bits&~(ng.dirty|(ng.cache_source?ng.source_ready:0));}
static uint32_t ng_prepare(const uint16_t*vram,const uint32_t*rgb,const int32_t*p){
 uint32_t bits=band_mask(p[1],p[3]),fresh=ng_fresh(bits);
 if(fresh){rg_scope_barrier();ng_upload_bands(vram,rgb,fresh);glMemoryBarrier(BUFFER_UPDATE_BARRIER|SHADER_STORAGE_BARRIER);}
 return bits;
}
static void ng_mark(const int32_t*p,uint32_t bits){
 gl_native_mark(ng.bounds,ng.dirty,bits,p);ng.dirty|=bits;
}
int glr_native_run_draw(const uint16_t *vram,const uint32_t *rgb,const GLHighPrimitive *job,const int64_t bias[3],int seam,int rejected,const int32_t fixed_attr[11]){
 if(!rg.px||!rgb||!storage_ready||ng.disabled)return 0;
 const int32_t*p=job->p;
 if(p[0]<0||p[1]<0||p[2]<=0||p[3]<=0||p[0]+p[2]>1024||p[1]+p[3]>512||p[49]!=256||p[34]!=1||p[35]!=1)return 0;
 if(!ng.program[0]||!ng.program[1]){rg_scope_close();if(!ng_init())return 0;}
 uint32_t bits=ng_prepare(vram,rgb,p);
 int prev=0,scoped=rg.dma_scope,dims[]={1024,512},repair[8]={seam,rejected};unsigned prog=ng.program[!!p[39]];
 if(seam)for(int i=0;i<3;i++){double d=(double)bias[i];uint64_t u;memcpy(&u,&d,8);repair[2+2*i]=(uint32_t)u;repair[3+2*i]=(uint32_t)(u>>32);}
 if(scoped){rg_scope_use_kind(prog,1);if(ng.disabled)return 0;if(!rg.native_bound){glBindBufferBase(SSBO,2,ng.surface[0]);glBindBufferBase(SSBO,3,ng.surface[1]);rg.native_bound=1;}if(rg.defer_barriers)rg_scope_rect_kind(p,1);}
 else{rg_scope_close();if(ng.disabled)return 0;glGetIntegerv(CURRENT_PROGRAM,&prev);glUseProgram(prog);glBindBufferBase(SSBO,0,buffers[0]);glBindBufferBase(SSBO,2,ng.surface[0]);glBindBufferBase(SSBO,3,ng.surface[1]);}
 rg_uniform(prog,RGU_P,p[39]?49:39,p);rg_uniform(prog,RGU_DIMS,2,dims);rg_uniform(prog,RGU_GRID,1,p+49);rg_uniform(prog,RGU_REPAIR,8,repair);rg_uniform(prog,RGU_FIXED_ATTR,11,fixed_attr);
 rg_triangle_dispatch(prog,p,bias,seam,1);
 if(scoped&&rg.defer_barriers)rg.barriers_saved++;else{glMemoryBarrier(SHADER_STORAGE_BARRIER|BUFFER_UPDATE_BARRIER);rg.barriers++;}
 if(!scoped){glUseProgram(prev);glBindBufferBase(SSBO,0,0);glBindBufferBase(SSBO,2,0);glBindBufferBase(SSBO,3,0);glBindBuffer(SSBO,0);}
 if(!clean_errors()){ng.disabled=1;return 0;}ng_mark(p,bits);ng.triangles++;return 1;
}
int glr_native_run_finish(uint16_t *vram,uint32_t *rgb){
 if(!ng.dirty)return 0;if(ng.disabled||!live()||!rgb)return 0;
 rg_scope_close();
 /* Closing the scope publishes deferred writes; immediate native writers
  * already publish both barrier bits. Keep the gather output barrier. */
 if(ng.disabled)return 0;
 if(!rg.elide_barriers)glMemoryBarrier(SHADER_STORAGE_BARRIER|BUFFER_UPDATE_BARRIER);
 /* R158: independent destination bounds for each dirty band. Dispatch
  * one Z slice per band, compact directly into a single readback buffer. */
 GLNativeGatherRect plan[32];unsigned pixels,gx,gy;
 unsigned count=gl_native_gather_plan(ng.bounds,ng.dirty,plan,&pixels,&gx,&gy);
 int packed=ng.gather_packed!=0;unsigned prog=packed?ng.gather_packed:ng.gather;
 int q[160];size_t words=0;unsigned packed_gx=0;
 for(unsigned j=0;j<count;j++){
  const GLNativeGatherRect*r=&plan[j];q[j*5]=r->x;q[j*5+1]=r->y;q[j*5+2]=r->w;q[j*5+3]=r->h;
  q[j*5+4]=packed?(int)words:r->offset;
  if(packed){words+=(size_t)(3*(r->w/2)+2*(r->w%2))*r->h;unsigned x=(r->w+15)/16;if(x>packed_gx)packed_gx=x;}
 }
 if(!packed)words=(size_t)pixels*2;
 int prev=0;glGetIntegerv(CURRENT_PROGRAM,&prev);glUseProgram(prog);
 glBindBufferBase(SSBO,4,ng.surface[0]);glBindBufferBase(SSBO,5,ng.surface[1]);glBindBufferBase(SSBO,6,ng.output);rg_uniform(prog,RGU_Q,count*5,q);
 glDispatchCompute(packed?packed_gx:gx,gy,count);glMemoryBarrier(SHADER_STORAGE_BARRIER|BUFFER_UPDATE_BARRIER);
 glBindBuffer(SSBO,ng.output);glp_readback(SSBO,0,words*4,ng.stage[0]);ng.bytes+=words*4;
 glUseProgram(prev);glBindBufferBase(SSBO,6,0);rg_unbind();if(!clean_errors())return 0;
 /* Validate the complete transaction before making any CPU-visible writes.
  * The packed shader propagates invalid native high bits into RGB's high bit. */
 if(packed){
  for(unsigned j=0;j<count;j++){const GLNativeGatherRect*r=&plan[j];size_t i=q[j*5+4];for(int y=0;y<r->h;y++)for(int x=0;x<r->w;x+=2){if(ng.stage[0][i+1]>0xffffffu)return 0;if(x+1<r->w){if(ng.stage[0][i+2]>0xffffffu)return 0;i+=3;}else i+=2;}}
  for(unsigned j=0;j<count;j++){const GLNativeGatherRect*r=&plan[j];size_t i=q[j*5+4];for(int y=0;y<r->h;y++)for(int x=0;x<r->w;x+=2){size_t d=(size_t)(r->y+y)*1024+x+r->x;uint32_t a=ng.stage[0][i];vram[d]=(uint16_t)a;rgb[d]=ng.stage[0][i+1];if(x+1<r->w){vram[d+1]=(uint16_t)(a>>16);rgb[d+1]=ng.stage[0][i+2];i+=3;}else i+=2;}}
 }else{
  for(size_t i=0;i<pixels;i++)if(ng.stage[0][2*i]>65535u||ng.stage[0][2*i+1]>0xffffffu)return 0;
  for(unsigned j=0;j<count;j++){const GLNativeGatherRect*r=&plan[j];size_t i=r->offset;for(int y=0;y<r->h;y++)for(int x=0;x<r->w;x++,i++){size_t d=(size_t)(r->y+y)*1024+x+r->x;vram[d]=(uint16_t)ng.stage[0][2*i];rgb[d]=ng.stage[0][2*i+1];}}
 }
 ng.dirty=ng.source_ready=0;ng.runs++;return 1;
}
void glr_native_run_drop(void){rg_scope_close();ng.dirty=ng.source_ready=0;}
void glr_native_run_cancel(void){pb_reset();ng.dirty=ng.source_ready=0;ng.disabled=1;ng.replays++;}
void glr_native_run_stats(uint64_t*t,uint64_t*r,uint64_t*b,uint64_t*f){if(t)*t=ng.triangles;if(r)*r=ng.runs;if(b)*b=ng.bytes;if(f)*f=ng.replays;}
/* Ordered tiles share the existing shade function; each lane owns a pixel. */
static char *rg_batch_source(int variant){
 char *s=rg_draw_source(variant&1,0,variant>=2);if(!s)return NULL;
 const char *old="uniform int p[49]; uniform int grid; uniform int dims[2]; uniform int repair[8]; const int compact=0;";
 const char *decl="shared int p[49]; shared int grid; uniform int dims[2]; shared int repair[8]; const int compact=0;\nlayout(std430,binding=6)readonly buffer BJobs{int jobs[];};layout(std430,binding=7)readonly buffer BTiles{uvec2 tiles[];};uniform int tile_count;";
 const char *main="layout(local_size_x=8,local_size_y=8) in;void main(){pixel(ivec2(gl_GlobalInvocationID.xy));}";
 const char *body="layout(local_size_x=8,local_size_y=8) in;void main(){uint t=gl_WorkGroupID.x+gl_WorkGroupID.y*gl_NumWorkGroups.x;if(t>=uint(tile_count))return;uvec2 tile=tiles[t];uint tw=uint(dims[0]/8);ivec2 xy=ivec2(tile.x%tw,tile.x/tw)*8+ivec2(gl_LocalInvocationID.xy);uint mask=tile.y;int lane=int(gl_LocalInvocationIndex);while(mask!=0u){int j=findLSB(mask)*58;mask&=mask-1u;if(lane<49)p[lane]=jobs[j+lane];else if(lane==49)grid=jobs[j+49];else if(lane<58)repair[lane-50]=jobs[j+lane];barrier();pixel(xy-ivec2(p[0],p[1]));memoryBarrierBuffer();barrier();}}";
 if(!rg_replace(&s,old,decl)||!rg_replace(&s,main,body)){free(s);return NULL;}return s;
}
/* A disjoint batch uses the Z work-group index to select one triangle.
 * Each work group owns independent pixels; no tile masks or per-pixel
 * ordering loops are necessary. Same existing shading and exact edge grid. */
static char *rg_rect_source(int variant){
 char*s=rg_draw_source(variant&1,0,variant>=2);if(!s)return NULL;
 const char*old="uniform int p[49]; uniform int grid; uniform int dims[2]; uniform int repair[8]; const int compact=0;";
 const char*decl="shared int p[49]; shared int grid; uniform int dims[2]; shared int repair[8]; const int compact=0;\nlayout(std430,binding=6)readonly buffer RectJobs{int jobs[];};";
 const char*main="layout(local_size_x=8,local_size_y=8) in;void main(){pixel(ivec2(gl_GlobalInvocationID.xy));}";
 const char*body="layout(local_size_x=8,local_size_y=8) in;void main(){int j=int(gl_WorkGroupID.z)*58;int lane=int(gl_LocalInvocationIndex);if(lane<49)p[lane]=jobs[j+lane];else if(lane==49)grid=jobs[j+49];else if(lane<58)repair[lane-50]=jobs[j+lane];barrier();pixel(ivec2(gl_GlobalInvocationID.xy));}";
 if(!rg_replace(&s,old,decl)||!rg_replace(&s,main,body)){free(s);return NULL;}return s;
}
static const char rg_triangle_vs[]="#version 430\nuniform int p[49];uniform int dims[2];void main(){int i=4+gl_VertexID*2;vec2 v=vec2(p[i],p[i+1]);gl_Position=vec4(v/vec2(dims[0],dims[1])*2.0-1.0,0,1);}\n";
static const char rg_full_vs[]="#version 430\nvoid main(){vec2 v=vec2((gl_VertexID<<1)&2,gl_VertexID&2);gl_Position=vec4(v*2.0-1.0,0,1);}\n";
/* Separate full-color flag: avoid touching a dummy RGB buffer for 15-bit. */
static const char rg_display_source[]="#version 430\nlayout(std430,binding=4)readonly buffer N{uint native_px[];};layout(std430,binding=5)readonly buffer C{uint rgb_px[];};uniform int q[14];uniform int cross_cfg[8];uniform int cross_rows[24];out vec4 color;void main(){if(q[12]!=0){color=vec4(0,0,0,1);return;}int x=int(gl_FragCoord.x)-q[8],y=q[11]-1-(int(gl_FragCoord.y)-q[9]);int tx=((2*x+1)*q[6])/(2*q[10]),ty=((2*y+1)*q[7])/(2*q[11]);int ix=(q[0]+tx*q[2]/q[6])%q[4],iy=(q[1]+ty*q[3]/q[7])%q[5];uint p=native_px[iy*q[4]+ix];uvec3 c=uvec3(p&31u,(p>>5)&31u,(p>>10)&31u);c=(c<<3)|(c>>2);if(q[13]!=0){uint rgb=rgb_px[iy*q[4]+ix];c=uvec3((rgb>>16)&255u,(rgb>>8)&255u,rgb&255u);}if(cross_cfg[7]>0){int xx=tx-cross_cfg[0],yy=ty-cross_cfg[1];if(xx>=0&&yy>=0&&xx<cross_cfg[2]&&yy<cross_cfg[3]&&((uint(cross_rows[yy*24/cross_cfg[3]])>>(xx*32/cross_cfg[2]))&1u)!=0u){uint a=uint(cross_cfg[7]);c=(c*(100u-a)+uvec3(cross_cfg[4],cross_cfg[5],cross_cfg[6])*a+50u)/100u;}}color=vec4(vec3(c)/255.0,1);}\n";
static const char rg_blocks_src[]="#version 430\nlayout(local_size_x=64)in;layout(std430,binding=4)buffer N{uint n[];};layout(std430,binding=5)buffer C{uint c[];};layout(std430,binding=6)readonly buffer Q{uvec4 jobs[];};uniform int q[5];ivec3 unpack15(uint p){return ivec3(p&31u,(p>>5)&31u,(p>>10)&31u);}ivec3 unpack24(uint p){return ivec3((p>>16)&255u,(p>>8)&255u,p&255u);}ivec3 blend(ivec3 f,ivec3 b,uint m,int lim){return clamp(m==0u?(b+f)>>1:m==1u?b+f:m==2u?b-f:b+f/4,ivec3(0),ivec3(lim));}void main(){uint j=gl_GlobalInvocationID.x;if(j>=uint(q[0]))return;uvec4 a=jobs[j];int x=int(a.x&1023u)*q[1],y=int(a.x>>10)*q[2];for(int dy=0;dy<q[2];dy++)for(int dx=0;dx<q[1];dx++){int i=(y+dy)*q[3]+x+dx;if((a.w&2u)!=0u&&(n[i]&32768u)!=0u)continue;uint p=a.y,r=a.z;if((a.w&4u)!=0u){ivec3 v=blend(unpack15(p),unpack15(n[i]),(a.w>>3)&3u,31);p=(p&32768u)|uint(v.r|(v.g<<5)|(v.b<<10));if(q[4]!=0){v=blend(unpack24(r),unpack24(c[i]),(a.w>>3)&3u,255);r=uint((v.r<<16)|(v.g<<8)|v.b);}}n[i]=p;if(q[4]!=0)c[i]=r;}}\n";
static const char rg_fill_src[]="#version 430\nlayout(local_size_x=8,local_size_y=8)in;layout(std430,binding=4)buffer N{uint n[];};layout(std430,binding=5)buffer C{uint c[];};uniform int q[10];void main(){ivec2 t=ivec2(gl_GlobalInvocationID.xy);if(t.x>=q[2]||t.y>=q[3])return;int x=(q[0]+t.x)%q[4],y=(q[1]+t.y)%q[5],i=y*q[4]+x;n[i]=uint(q[6]);if(q[8]!=0)c[i]=uint(q[7]);}\n";
/* GPU VRAM copy: independent rectangles parallelize over pixels. Overlap
 * uses one workgroup, a staged row and a barrier between rows, preserving
 * the original ascending-row, snapshot-before-write semantics. */
static const char rg_copy_src[]=
 "layout(std430,binding=4)coherent buffer N{uint n[];};"
 "layout(std430,binding=5)coherent buffer C{uint c[];};"
 "layout(std430,binding=6)coherent buffer T{uvec2 row[];};uniform int q[10];\n"
 "int src(int x,int y){return ((q[1]+y)%q[7])*q[6]+(q[0]+x)%q[6];}\n"
 "int dst(int x,int y){return ((q[3]+y)%q[7])*q[6]+(q[2]+x)%q[6];}\n"
 "uvec2 loadp(int i){return uvec2(n[i],q[9]!=0?c[i]:0u);}\n"
 "void storep(int i,uvec2 v){if((q[8]&2)!=0&&(n[i]&32768u)!=0u)return;n[i]=v.x|((q[8]&1)!=0?32768u:0u);if(q[9]!=0)c[i]=v.y;}\n"
 "#if ORDERED\nlayout(local_size_x=128)in;void main(){for(int y=0;y<q[5];y++){for(int x=int(gl_LocalInvocationID.x);x<q[4];x+=128)row[x]=loadp(src(x,y));memoryBarrierBuffer();barrier();for(int x=int(gl_LocalInvocationID.x);x<q[4];x+=128)storep(dst(x,y),row[x]);memoryBarrierBuffer();barrier();}}\n"
 "#else\nlayout(local_size_x=8,local_size_y=8)in;void main(){ivec2 t=ivec2(gl_GlobalInvocationID.xy);if(t.x<q[4]&&t.y<q[5])storep(dst(t.x,t.y),loadp(src(t.x,t.y)));}\n#endif\n";
/* Shared bounded transfer planner for CPU/GPU enhanced surface bands.
 * Never bridge a clean band: its other copy may be authoritative. */
static unsigned rg_transfer_count(uint32_t bits,unsigned b,size_t band,int coalesce){
 unsigned count=1,limit=coalesce?8u:1u;
 while(count<limit&&b+count<32&&(bits&(UINT32_C(1)<<(b+count))))count++;
 if(count>rg.scratch_bands){uint32_t *grown=realloc(rg.scratch,band*count*sizeof *grown);if(grown){rg.scratch=grown;rg.scratch_bands=count;}else count=rg.scratch_bands;}
 return count;
}
static int rg_upload(uint32_t bits){
 if(!bits)return 1;glMemoryBarrier(BUFFER_UPDATE_BARRIER|SHADER_STORAGE_BARRIER);
 size_t band=(size_t)rg.w*16*rg.sy;
 for(unsigned b=0;b<32;){
  if(!(bits&(UINT32_C(1)<<b))){b++;continue;}
  unsigned count=rg_transfer_count(bits,b,band,rg.coalesce_upload);
  size_t off=b*band,n=count*band;
  for(size_t j=0;j<n;j++)rg.scratch[j]=rg.px[off+j];
  glBindBuffer(SSBO,rg.surface[0]);glBufferSubData(SSBO,off*4,n*4,rg.scratch);
  if(rg.rgb){glBindBuffer(SSBO,rg.surface[1]);glBufferSubData(SSBO,off*4,n*4,rg.rgb+off);}
  rg.uploads++;rg.upload_bytes+=n*4*(rg.rgb?2:1);b+=count;
 }
 glBindBuffer(SSBO,0);glMemoryBarrier(BUFFER_UPDATE_BARRIER|SHADER_STORAGE_BARRIER);if(!clean_errors())return 0;rg.cpu_dirty&=~bits;return 1;
}
/* Flush before a CPU-visible boundary or replacement of an older texture. */
/* A queued single triangle uses exactly the same compact coverage as a
 * direct draw. Decode its stored repair coefficients for the host planner. */
static void rg_dispatch_queued_single(unsigned prog,const int*p){
 int64_t bias[3]={0};if(p[50])for(int i=0;i<3;i++){uint64_t bits=(uint32_t)p[52+i*2]|((uint64_t)(uint32_t)p[53+i*2]<<32);double d;memcpy(&d,&bits,8);bias[i]=(d>=-35184372088832.0&&d<=35184372088832.0)?(int64_t)d:INT64_MAX;}
 rg_triangle_dispatch(prog,p,bias,p[50],0);
}
static int rg_flush_tri(void){
 if(!rg.batch_n)return 1;
 if(rg.rect_batch){
  unsigned n=rg.batch_n,variant=rg.batch_variant;int dims[]={rg.w,rg.h};
  unsigned prog=n==1?rg.compute[variant]:rg.batch_program[variant];
  int prev=0,scoped=rg.dma_scope;
  if(scoped){rg_scope_use(prog);if(rg.defer_barriers){if(rg.pending_n+n>64)rg_scope_barrier();
   int overlap=0;for(unsigned j=0;j<n;j++){const int*p=rg.batch_jobs[j];for(unsigned i=0;i<rg.pending_n;i++){const int*q=rg.pending_rect[i];if(q[4]==0&&p[0]<q[2]&&q[0]<p[0]+p[2]&&p[1]<q[3]&&q[1]<p[1]+p[3])overlap=1;}}
   if(overlap)rg_scope_barrier();for(unsigned j=0;j<n;j++)rg_scope_rect(rg.batch_jobs[j]);}}
  else{rg_scope_close();glGetIntegerv(CURRENT_PROGRAM,&prev);glBindBufferBase(SSBO,0,buffers[0]);rg_bind();glUseProgram(prog);}
  rg_uniform(prog,RGU_DIMS,2,dims);
  if(n==1){int*p=rg.batch_jobs[0];rg_uniform(prog,RGU_P,p[39]?49:39,p);rg_uniform(prog,RGU_GRID,1,p+49);if(variant>=2)rg_uniform(prog,RGU_REPAIR,8,p+50);rg_dispatch_queued_single(prog,p);}
  else{
   unsigned gx=0,gy=0;for(unsigned j=0;j<n;j++){const int*p=rg.batch_jobs[j];unsigned x=(p[2]+7)/8,y=(p[3]+7)/8;if(x>gx)gx=x;if(y>gy)gy=y;}
   glBindBuffer(SSBO,rg.batch_buffer[0]);glBufferData(SSBO,n*RG_JOB_WORDS*sizeof(int),rg.batch_jobs,STREAM_DRAW);glBindBufferBase(SSBO,6,rg.batch_buffer[0]);
   glDispatchCompute(gx,gy,n);glBindBufferBase(SSBO,6,0);rg.rect_dispatches++;rg.rect_triangles+=n;
  }
  if(scoped&&rg.defer_barriers)rg.barriers_saved++;else{glMemoryBarrier(SHADER_STORAGE_BARRIER|BUFFER_UPDATE_BARRIER);rg.barriers++;}
  if(!scoped){glUseProgram(prev);glBindBufferBase(SSBO,0,0);rg_unbind();}
  if(!clean_errors())return 0;
  rg.gpu_dirty|=rg.batch_bands;rg.batch_n=rg.batch_deps=rg.batch_bands=0;return 1;
 }
 int prev=0;glGetIntegerv(CURRENT_PROGRAM,&prev);glBindBufferBase(SSBO,0,buffers[0]);rg_bind();
 int dims[]={rg.w,rg.h};unsigned prog=rg.batch_program[rg.batch_variant];
 if(rg.batch_n==1){
  int *p=rg.batch_jobs[0];prog=rg.compute[rg.batch_variant];glUseProgram(prog);rg_uniform(prog,RGU_P,p[39]?49:39,p);rg_uniform(prog,RGU_DIMS,2,dims);rg_uniform(prog,RGU_GRID,1,p+49);if(rg.batch_variant>=2)rg_uniform(prog,RGU_REPAIR,8,p+50);rg_dispatch_queued_single(prog,p);
 }else{
  unsigned tw=rg.w/8;rg.tile_n=0;
  for(unsigned j=0;j<rg.batch_n;j++){const int*p=rg.batch_jobs[j];for(unsigned y=p[1]/8;y<=(unsigned)(p[1]+p[3]-1)/8;y++)for(unsigned x=p[0]/8;x<=(unsigned)(p[0]+p[2]-1)/8;x++){unsigned k=y*tw+x;if(!rg.tile_mask[k])rg.tile_list[2*rg.tile_n++]=k;rg.tile_mask[k]|=1u<<j;}}
  for(unsigned t=0;t<rg.tile_n;t++){unsigned k=rg.tile_list[2*t];rg.tile_list[2*t+1]=rg.tile_mask[k];rg.tile_mask[k]=0;}
  glBindBuffer(SSBO,rg.batch_buffer[0]);glBufferData(SSBO,rg.batch_n*RG_JOB_WORDS*sizeof(int),rg.batch_jobs,STREAM_DRAW);glBindBufferBase(SSBO,6,rg.batch_buffer[0]);
  glBindBuffer(SSBO,rg.batch_buffer[1]);glBufferData(SSBO,rg.tile_n*2*sizeof(uint32_t),rg.tile_list,STREAM_DRAW);glBindBufferBase(SSBO,7,rg.batch_buffer[1]);
  glUseProgram(prog);rg_uniform(prog,RGU_DIMS,2,dims);int count=rg.tile_n;rg_uniform(prog,RGU_TILE_COUNT,1,&count);unsigned gx,gy;gl_dispatch_grid(rg.tile_n,256,&gx,&gy);glDispatchCompute(gx,gy,1);
  rg.batch_dispatches++;rg.batch_triangles+=rg.batch_n;rg.batch_tiles+=rg.tile_n;
  glBindBufferBase(SSBO,6,0);glBindBufferBase(SSBO,7,0);
 }
 glMemoryBarrier(SHADER_STORAGE_BARRIER|BUFFER_UPDATE_BARRIER);glUseProgram(prev);glBindBufferBase(SSBO,0,0);rg_unbind();if(!clean_errors())return 0;rg.gpu_dirty|=rg.batch_bands;rg.batch_n=rg.batch_deps=rg.batch_bands=0;return 1;
}
static int rg_flush(void){
 rg_scope_close();
 if(!rg.px||!live()||ng.pair_fault)return 0;if(!rg_upload(rg.cpu_dirty)||!rg_flush_tri())return 0;rg_scope_close();if(!rg.n)return 1;
 int prev=0;glGetIntegerv(CURRENT_PROGRAM,&prev);glBindBuffer(SSBO,rg.commands);glBufferData(SSBO,(ptrdiff_t)rg.n*16,rg.queue,STREAM_DRAW);glBindBufferBase(SSBO,6,rg.commands);rg_bind();glUseProgram(rg.block);int q[5]={(int)rg.n,rg.sx,rg.sy,rg.w,!!rg.rgb};rg_uniform(rg.block,RGU_Q,5,q);glDispatchCompute((rg.n+63)/64,1,1);glMemoryBarrier(BUFFER_UPDATE_BARRIER|SHADER_STORAGE_BARRIER);glUseProgram(prev);glBindBufferBase(SSBO,6,0);rg_unbind();if(!clean_errors())return 0;rg.blocks+=rg.n;rg.gpu_dirty|=rg.queued_bands;for(unsigned j=0;j<rg.n;j++){unsigned i=rg.queue[j][0];rg.seen[i>>5]&=~(1u<<(i&31));}rg.n=rg.queued_bands=0;return 1;
}
static int rg_download(uint32_t bits){
 bits&=rg.gpu_dirty;if(!bits)return 1;glMemoryBarrier(BUFFER_UPDATE_BARRIER|SHADER_STORAGE_BARRIER);size_t band=(size_t)rg.w*16*rg.sy;
 /* R163: combine adjacent dirty bands into bounded transfers. Never cross
  * a clean band (its CPU copy may be newer). Grow the existing conversion
  * scratch lazily; allocation failure retains the previous capacity. */
 for(unsigned b=0;b<32;){
  if(!(bits&(UINT32_C(1)<<b))){b++;continue;}
  unsigned count=rg_transfer_count(bits,b,band,rg.coalesce_download);
  size_t off=b*band,n=count*band;
  glBindBuffer(SSBO,rg.surface[0]);glp_readback(SSBO,off*4,n*4,rg.scratch);
  for(size_t j=0;j<n;j++)rg.px[off+j]=(uint16_t)rg.scratch[j];
  rg.downloads++;rg.download_bytes+=n*4;
  if(rg.rgb){glBindBuffer(SSBO,rg.surface[1]);glp_readback(SSBO,off*4,n*4,rg.rgb+off);rg.downloads++;rg.download_bytes+=n*4;}
  b+=count;
 }
 glBindBuffer(SSBO,0);if(!clean_errors())return 0;rg.gpu_dirty&=~bits;return 1;
}
int glr_sync_cpu(void){return !ng.pair_fault&&(!rg.px||(rg_flush()&&rg_download(UINT32_MAX)));}
int glr_pair_faulted(void){return ng.pair_fault;}
void glr_discard(void){
 rg_scope_close();
 pb_release_tiles();ng.pair_fault=0;ng.source_ready=0;
 if(live()&&rg_resolve){if(rg.surface[0]||rg.surface[1])glDeleteBuffers(2,rg.surface);if(rg.commands)glDeleteBuffers(1,&rg.commands);if(rg.depth_buffer)glDeleteBuffers(1,&rg.depth_buffer);if(rg.tile_ssbo)glDeleteBuffers(1,&rg.tile_ssbo);if(rg.depth_program)glDeleteProgram(rg.depth_program);if(rg.batch_buffer[0]||rg.batch_buffer[1])glDeleteBuffers(2,rg.batch_buffer);for(int i=0;i<4;i++)if(rg.batch_program[i])glDeleteProgram(rg.batch_program[i]);unsigned p[]={rg.compute[0],rg.compute[1],rg.compute[2],rg.compute[3],rg.raster,rg.block,rg.fill,rg.copy[0],rg.copy[1],rg.display};for(unsigned i=0;i<10;i++)if(p[i])glDeleteProgram(p[i]);if(rg.vao&&rgDeleteVertexArrays)rgDeleteVertexArrays(1,&rg.vao);if(rg.fbo&&rgDeleteFramebuffers)rgDeleteFramebuffers(1,&rg.fbo);}
 free(rg.tile_mask);free(rg.tile_list);free(rg.scratch);memset(&rg,0,sizeof rg);rg_uniform_count=0;memset(rg_uniform_index,0,sizeof rg_uniform_index);rg_uniform_linear=0;memset(rg_uniforms,0,sizeof rg_uniforms);memset(rg_tile_uniforms,0,sizeof rg_tile_uniforms);memset(rg_delta_locations,0,sizeof rg_delta_locations);rg_delta_next=rg_delta_count=0;rg_delta_linear=0;memset(rg_delta_index,0,sizeof rg_delta_index);
}
void glr_snapshot_reset(void){glr_discard();ng.dirty=ng.source_ready=0;valid_bands=0;}
static void glr_shutdown(void){if(rg.px){uint64_t before=rg.downloads;if(!glr_sync_cpu())fprintf(stderr,"Resident GL: unable to recover enhanced surface on context shutdown; native VRAM retained.\n");const char*a=getenv("HYBRID_GL_AUDIT");if(a&&!strcmp(a,"1"))fprintf(stderr,"Resident GL: triangles=%llu raster=%llu native_blocks=%llu presents=%llu readbacks=%llu bytes=%llu uploads=%llu upload_bytes=%llu CPU_fallbacks=%llu copies=%llu shutdown_readbacks=%llu\n",(unsigned long long)rg.triangles,(unsigned long long)rg.rasterized,(unsigned long long)rg.blocks,(unsigned long long)rg.frames,(unsigned long long)rg.downloads,(unsigned long long)rg.download_bytes,(unsigned long long)rg.uploads,(unsigned long long)rg.upload_bytes,(unsigned long long)rg.fallbacks,(unsigned long long)rg.copies,(unsigned long long)(rg.downloads-before));}if(getenv("HYBRID_GL_AUDIT")&&rg.px)fprintf(stderr,"Resident tiles: batches=%llu triangles=%llu tiles=%llu texture_breaks=%llu\n",(unsigned long long)rg.batch_dispatches,(unsigned long long)rg.batch_triangles,(unsigned long long)rg.batch_tiles,(unsigned long long)rg.batch_texture_breaks);if(getenv("HYBRID_GL_AUDIT")&&(ng.triangles||ng.blits))fprintf(stderr,"Native GPU transactions: triangles=%llu blits=%llu runs=%llu download_bytes=%llu CPU_replays=%llu\n",(unsigned long long)ng.triangles,(unsigned long long)ng.blits,(unsigned long long)ng.runs,(unsigned long long)ng.bytes,(unsigned long long)ng.replays);glr_discard();ng_destroy();rg_requested=0;rg_resolve=NULL;}
static void rg_failed(void){fprintf(stderr,"Resident GL: runtime error, restoring legacy surface path.\n");if(!glr_sync_cpu())fprintf(stderr,"Resident GL: enhanced surface synchronization incomplete; native VRAM retained.\n");int fault=ng.pair_fault;glr_discard();ng.pair_fault=fault;rg_requested=0;}
void glr_cpu_write(int y,int ht){glr_depth_boundary();if(!rg.px)return;uint32_t bits=rg_bands(y,ht);if(!rg_flush()||!rg_download(bits)){rg_failed();return;}rg.cpu_dirty|=bits;rg.fallbacks++;}
int glr_begin(uint16_t *px,uint32_t *rgb,int sx,int sy){
 if(rg.px)return rg.px==px&&rg.rgb==rgb;if(!rg_requested||!glp_available()||!live()||!rg_resolve||!px)return 0;
 const char*opt=getenv("HYBRID_GL_SURFACE");if(opt&&!strcmp(opt,"0"))return 0;
 #define RLOAD(r,n,a) do{void*p=rg_resolve("gl" #n);if(!p)goto fail;memcpy(&rg##n,&p,sizeof p);}while(0);
 RAPI(RLOAD)
 #undef RLOAD
 const char*scopeopt=getenv("HYBRID_GL_DMA_SCOPE");rg.scoped_enabled=!scopeopt||strcmp(scopeopt,"0");
 const char*textureopt=getenv("HYBRID_GL_TEXTURE_NARROW");rg.narrow_texture=!textureopt||strcmp(textureopt,"0");
 const char*scope_texture=getenv("HYBRID_GL_TEXTURE_SCOPE");rg.texture_scope=!scope_texture||strcmp(scope_texture,"0");
 const char*clutopt=getenv("HYBRID_GL_CLUT_CACHE");rg.clut_cache=!clutopt||strcmp(clutopt,"0");
 const char*clutways=getenv("HYBRID_GL_CLUT_SINGLE"),*clutfour=getenv("HYBRID_GL_CLUT_FOUR");
 rg.clut_ways=clutways&&!strcmp(clutways,"1")?1:clutfour&&!strcmp(clutfour,"1")?4:0;
 const char*baropt=getenv("HYBRID_GL_DEFER_BARRIERS");rg.defer_barriers=!baropt||strcmp(baropt,"0");
 const char*elide=getenv("HYBRID_GL_ELIDE_REDUNDANT_BARRIERS");rg.elide_barriers=!elide||strcmp(elide,"0");
 const char*indexopt=getenv("HYBRID_GL_UNIFORM_INDEX");rg_uniform_linear=indexopt&&!strcmp(indexopt,"0");
 const char*deltaindex=getenv("HYBRID_GL_DELTA_INDEX");rg_delta_linear=deltaindex&&!strcmp(deltaindex,"0");
 const char*uniopt=getenv("HYBRID_GL_UNIFORM_CACHE");rg.uniform_cache=!uniopt||strcmp(uniopt,"0");
 const char*deltaopt=getenv("HYBRID_GL_PARTIAL_UNIFORMS");rg.partial_uniforms=!deltaopt||strcmp(deltaopt,"0");
 const char*pairopt=getenv("HYBRID_GL_NATIVE_PAIR");rg.pair_enabled=!pairopt||!*pairopt||!strcmp(pairopt,"1");
 const char*tileopt=getenv("HYBRID_GL_COMPACT_TILES");rg.tile_enabled=!tileopt||strcmp(tileopt,"0");
 const char*storageopt=getenv("HYBRID_GL_TILE_STORAGE");const unsigned char*vendor=glGetString(VENDOR);rg.tile_storage=storageopt?strcmp(storageopt,"0")!=0:vendor&&strstr((const char*)vendor,"NVIDIA")!=NULL;
 rg.sx=sx;rg.sy=sy;rg.w=1024*sx;rg.h=512*sy;rg.rgb=rgb;size_t n=(size_t)rg.w*rg.h;
 int max=0;glGetIntegerv(0x90de,&max);if(max<=0||n*4>(size_t)max)goto fail;
 rg.scratch=malloc((size_t)rg.w*16*sy*4);if(!rg.scratch)goto fail;rg.scratch_bands=1;
 const char*downloadopt=getenv("HYBRID_GL_COALESCE_DOWNLOAD");rg.coalesce_download=!downloadopt||strcmp(downloadopt,"0");
 const char*uploadopt=getenv("HYBRID_GL_COALESCE_UPLOAD");rg.coalesce_upload=!uploadopt||strcmp(uploadopt,"0");
 for(int i=0;i<4;i++){rg.compute[i]=rg_compile_tile(rg_draw_source(i&1,0,i>=2),i>=2?(i&1?"enhanced wide perspective compact":"enhanced wide affine compact"):(i&1?"enhanced perspective compact":"enhanced affine compact"));if(!rg.compute[i])goto fail;}
 for(int i=0;i<2;i++){char src[4096];snprintf(src,sizeof src,"#version 430\n#define ORDERED %d\n%s",i,rg_copy_src);rg.copy[i]=compile_program(src);if(!rg.copy[i])goto fail;}
 rg.block=compile_program(rg_blocks_src);rg.fill=compile_program(rg_fill_src);rg.display=rg_graphics(rg_full_vs,rg_display_source);if(!rg.block||!rg.fill||!rg.display)goto fail;
 rgGenVertexArrays(1,&rg.vao);rgGenFramebuffers(1,&rg.fbo);if(!rg.vao||!rg.fbo)goto fail;
 /* An attachment-less framebuffer is valid in GL 4.3 for SSBO-writing
  * fragments. No framebuffer readback or intermediate color attachment. */
 int df=0,rf=0;glGetIntegerv(0x8ca6,&df);glGetIntegerv(0x8caa,&rf);rgBindFramebuffer(0x8d40,rg.fbo);rgFramebufferParameteri(0x8d40,0x9310,rg.w);rgFramebufferParameteri(0x8d40,0x9311,rg.h);rgFramebufferParameteri(0x8d40,0x9312,1);rgFramebufferParameteri(0x8d40,0x9313,0);rgDrawBuffer(0);rgReadBuffer(0);unsigned status=rgCheckFramebufferStatus(0x8d40);rgBindFramebuffer(0x8ca9,df);rgBindFramebuffer(0x8ca8,rf);
 if(status==0x8cd5){char*s=rg_draw_source(0,1,0);if(s){rg.raster=rg_graphics(rg_triangle_vs,s);free(s);}}clean_errors();
 glGenBuffers(2,rg.surface);glGenBuffers(1,&rg.commands);if(!rg.surface[0]||!rg.surface[1]||!rg.commands)goto fail;glBindBuffer(SSBO,rg.surface[0]);glBufferData(SSBO,n*4,NULL,STREAM_DRAW);glBindBuffer(SSBO,rg.surface[1]);glBufferData(SSBO,rgb?n*4:4,NULL,STREAM_DRAW);if(!clean_errors())goto fail;
 /* Optional A/B switch; shader failure keeps R108 dispatch. */
 const char*batchopt=getenv("HYBRID_GL_TILE_BATCH");
 const char*rectopt=getenv("HYBRID_GL_RECT_BATCH");
 if(rectopt&&!strcmp(rectopt,"1")&&(!batchopt||strcmp(batchopt,"1"))){
  glGenBuffers(1,rg.batch_buffer);if(rg.batch_buffer[0]){int ok=1;for(int i=0;i<4;i++){char*src=rg_rect_source(i);if(src){rg.batch_program[i]=compile_program(src);free(src);}if(!rg.batch_program[i])ok=0;}if(ok)rg.rect_batch=1;else{for(int i=0;i<4;i++)if(rg.batch_program[i]){glDeleteProgram(rg.batch_program[i]);rg.batch_program[i]=0;}}}
  clean_errors();
 }
 if(batchopt&&!strcmp(batchopt,"1")){
  size_t nt=(size_t)(rg.w/8)*(rg.h/8);rg.tile_mask=calloc(nt,sizeof *rg.tile_mask);rg.tile_list=malloc(nt*2*sizeof *rg.tile_list);
  if(rg.tile_mask&&rg.tile_list){glGenBuffers(2,rg.batch_buffer);if(rg.batch_buffer[0]&&rg.batch_buffer[1])for(int i=0;i<4;i++){char*src=rg_batch_source(i);if(src){rg.batch_program[i]=compile_program(src);free(src);}}}
  clean_errors();
 }
 rg.px=px;rg.cpu_dirty=UINT32_MAX;if(!rg_upload(rg.cpu_dirty))goto fail;fprintf(stderr,"OpenGL resident enhanced surface: %dx%d, True Color=%d, raster=%d, direct display ready.\n",rg.w,rg.h,!!rgb,!!rg.raster);return 1;
 fail:fprintf(stderr,"OpenGL resident surface unavailable; retaining legacy renderer.\n");glr_discard();rg_requested=0;return 0;
}
int glr_pixel(unsigned i,uint16_t p,uint32_t rgb,int semi,unsigned mode,unsigned mask){glr_depth_boundary();
 if(!rg.px||i>=1024u*512||ng.pair_fault)return 0;rg_scope_close();if(ng.pair_fault)return 0;if(rg.batch_n&&!rg_flush()){rg_failed();return 0;}uint32_t bit=1u<<(i&31);if(rg.n==8192||(rg.seen[i>>5]&bit)){if(!rg_flush()){rg_failed();return 0;}}rg.seen[i>>5]|=bit;uint32_t*q=rg.queue[rg.n++];q[0]=i;q[1]=p;q[2]=rgb;q[3]=(mask&2)|(semi?4:0)|((mode&3)<<3);rg.queued_bands|=1u<<(i>>14);return 1;
}
int glr_fill(unsigned x,unsigned y,unsigned w,unsigned h,uint16_t p,uint32_t rgb){glr_depth_boundary();
 if(!rg.px)return 0;if(!w||!h)return 1;if(w>1024||h>512)return 0;if(!rg_flush()){rg_failed();return 0;}
 int prev=0;glGetIntegerv(CURRENT_PROGRAM,&prev);rg_bind();glUseProgram(rg.fill);int q[10]={(int)x*rg.sx,(int)y*rg.sy,(int)w*rg.sx,(int)h*rg.sy,rg.w,rg.h,p,(int)rgb,!!rg.rgb,0};rg_uniform(rg.fill,RGU_Q,10,q);glDispatchCompute((q[2]+7)/8,(q[3]+7)/8,1);glMemoryBarrier(SHADER_STORAGE_BARRIER|BUFFER_UPDATE_BARRIER);glUseProgram(prev);rg_unbind();if(!clean_errors()){rg_failed();return 0;}for(unsigned j=0;j<h;j++)rg.gpu_dirty|=1u<<(((y+j)&511)>>4);return 1;
}
static int rg_overlap(unsigned a,unsigned b,unsigned n,unsigned mod){return (a+mod-b)%mod<n||(b+mod-a)%mod<n;}
int glr_copy(unsigned sx,unsigned sy,unsigned dx,unsigned dy,unsigned w,unsigned h,unsigned mask){glr_depth_boundary();
 if(!rg.px||!w||!h||w>1024||h>512)return 0;
 if(!rg_flush()){rg_failed();return 0;}
 int ordered=rg_overlap(sx,dx,w,1024)&&rg_overlap(sy,dy,h,512),prev=0;
 glGetIntegerv(CURRENT_PROGRAM,&prev);rg_bind();
 if(ordered){glBindBuffer(SSBO,rg.commands);glBufferData(SSBO,(ptrdiff_t)w*rg.sx*8,NULL,STREAM_DRAW);glBindBufferBase(SSBO,6,rg.commands);}
 unsigned prog=rg.copy[ordered];glUseProgram(prog);int q[10]={sx*rg.sx,sy*rg.sy,dx*rg.sx,dy*rg.sy,w*rg.sx,h*rg.sy,rg.w,rg.h,mask,!!rg.rgb};rg_uniform(prog,RGU_Q,10,q);
 if(ordered)glDispatchCompute(1,1,1);else glDispatchCompute((q[4]+7)/8,(q[5]+7)/8,1);
 glMemoryBarrier(SHADER_STORAGE_BARRIER|BUFFER_UPDATE_BARRIER);glUseProgram(prev);glBindBufferBase(SSBO,6,0);rg_unbind();
 if(!clean_errors()){rg_failed();return 0;}for(unsigned j=0;j<h;j++)rg.gpu_dirty|=1u<<(((dy+j)&511)>>4);rg.copies++;return 1;
}
/* Only compare words that the shader can sample. The shared cache still
 * uploads and owns entire dirty bands, so the legacy backend's validity
 * bookkeeping remains unchanged. Handle texture/CLUT X wrap explicitly. */
static int rg_row_diff(const uint16_t*vram,unsigned x,unsigned y,unsigned n){
 unsigned first=n<1024-x?n:1024-x;size_t off=(size_t)y*1024;
 rg.texture_compared_bytes+=(uint64_t)n*sizeof *shadow;
 return memcmp(vram+off+x,shadow+off+x,first*sizeof *shadow)||
  (n>first&&memcmp(vram+off,shadow+off,(n-first)*sizeof *shadow));
}
/* R171: GP0 CLUT X is a multiple of 16, giving exactly 64 possible
 * starts per row, independently for the 16- and 256-word palettes.
 * A band-level generation bit invalidates all its proofs in O(1); clear
 * the band's 256-byte map only when the next equality proof is inserted.
 * Unaligned low-level parameters still use the conservative row comparison.
 * Optional bounded diagnostics evict a bit from this same map. */
static int rg_clut_diff(const uint16_t*vram,unsigned x,unsigned y,unsigned width){
 if(!rg.texture_active||!rg.clut_cache||(x&15u)||x>=1024||y>=512||(width!=16&&width!=256))return rg_row_diff(vram,x,y,width);
 unsigned band=y/16,row=y&15u,kind=width==256,col=x/16;
 uint32_t bit=UINT32_C(1)<<band;uint64_t mask=UINT64_C(1)<<col;
 uint64_t *proof=&rg.clut_bits[band][row][kind];
 if((rg.clut_valid&bit)&&(*proof&mask)){rg.texture_skipped_bytes+=(uint64_t)width*sizeof *shadow;return 0;}
 int differs=rg_row_diff(vram,x,y,width);
 if(!differs){
  if(!(rg.clut_valid&bit)){memset(rg.clut_bits[band],0,sizeof rg.clut_bits[band]);if(rg.clut_ways)memset(rg.clut_key[band],0,sizeof rg.clut_key[band]);rg.clut_next[band]=0;rg.clut_valid|=bit;}
  if(rg.clut_ways){
   unsigned slot=rg.clut_next[band],old=rg.clut_key[band][slot];
   if(old){--old;rg.clut_bits[band][old>>7][(old>>6)&1u]&=~(UINT64_C(1)<<(old&63u));}
   rg.clut_key[band][slot]=(uint16_t)(1+(row<<7)+(kind<<6)+col);
   rg.clut_next[band]=(slot+1)%rg.clut_ways;
  }
  *proof|=mask;
 }
 return differs;
}
static uint32_t rg_texture_dirty(const uint16_t*vram,const int32_t*p,uint32_t needed){
 if(!rg.narrow_texture)return input_dirty(vram,needed);
 uint32_t dirty=needed&~valid_bands;
 unsigned width=p[13]==0?64:p[13]==1?128:256;
 unsigned clutwidth=p[13]==0?16:p[13]==1?256:0;
 for(unsigned b=0;b<32;b++)if((needed&valid_bands)&(1u<<b)){
  unsigned y0=b*16,y1=y0+16;
  if(clutwidth&&((unsigned)p[16]>>4)==b&&rg_clut_diff(vram,p[15],p[16],clutwidth)){dirty|=1u<<b;continue;}
  if(y0<(unsigned)p[12])y0=p[12];if(y1>(unsigned)p[12]+256)y1=p[12]+256;
  if(rg.texture_active&&y0<y1&&!(p[11]&63)&&y1-y0==16){
   for(unsigned k=0;k<width/64;k++){
    unsigned tile=((unsigned)p[11]/64+k)&15;uint16_t bit=(uint16_t)(1u<<tile);
    if(rg.texture_clean[b]&bit){rg.texture_skipped_bytes+=64u*16u*sizeof *shadow;continue;}
    int differs=0;for(unsigned y=y0;y<y1;y++)if(rg_row_diff(vram,tile*64,y,64)){differs=1;break;}
    if(differs){dirty|=1u<<b;break;}rg.texture_clean[b]|=bit;
   }
  }else for(unsigned y=y0;y<y1;y++)if(rg_row_diff(vram,p[11],y,width)){dirty|=1u<<b;break;}
  if(!(dirty&(1u<<b)))cache_hits++;
 }
 return dirty;
}
/* Bound padding work: Z batches are used only for disjoint rectangles
 * with a comparable group count. Keep large/tiny combinations separate. */
static int rg_rect_compatible(const int*p){
 unsigned gx=(p[2]+7)/8,gy=(p[3]+7)/8;uint64_t sum=(uint64_t)gx*gy;
 for(unsigned j=0;j<rg.batch_n;j++){const int*q=rg.batch_jobs[j];if(p[0]<q[0]+q[2]&&q[0]<p[0]+p[2]&&p[1]<q[1]+q[3]&&q[1]<p[1]+p[3])return 0;unsigned x=(q[2]+7)/8,y=(q[3]+7)/8;sum+=(uint64_t)x*y;if(x>gx)gx=x;if(y>gy)gy=y;}
 return (uint64_t)gx*gy*(rg.batch_n+1)<=sum*2;
}
void glr_rect_stats(uint64_t*d,uint64_t*t){if(d)*d=rg.rect_dispatches;if(t)*t=rg.rect_triangles;}
int glr_pair_candidate(const GLHighPrimitive *job,int seam,int rejected){
 if(!rg.pair_enabled||!rg.px||!rg.rgb||ng.disabled||rg.rect_batch||rg.batch_program[0])return 0;
 const int32_t*p=job->p;int wide=seam||rejected||!high_eligible_limit(p,rg.w,rg.rgb,1);
 if(wide&&!high_eligible_grid(p,rg.w,rg.rgb,1,1))return 0;
 if(rg.raster&&!wide&&!p[49]&&!p[39]&&!high_dependent(p))return 0;
 return !(ng.pair_failed&(1u<<(p[39]+2*wide)));
}
static void ng_repair(int out[8],const int64_t bias[3],int seam,int rejected){
 memset(out,0,8*sizeof(int));out[0]=seam;out[1]=rejected;
 if(seam)for(int i=0;i<3;i++){double d=(double)bias[i];uint64_t u;memcpy(&u,&d,8);out[2+2*i]=(uint32_t)u;out[3+2*i]=(uint32_t)(u>>32);}
}
static int pb_admit(const int32_t*n,const int32_t*p,int wide,uint32_t dirty,uint32_t needed);
static int pb_queue(const int32_t*n,const int32_t*p,const int rn[8],const int r[8],const int32_t fixed[11],int wide,const int64_t nb[3],int ns,const int64_t eb[3],int es);
int glr_native_pair_draw(const uint16_t*vram,const uint32_t*rgb,const GLHighPrimitive*native,const int64_t nb[3],int ns,int nr,const int32_t fixed[11],const GLHighPrimitive*enhanced,const int64_t eb[3],int es,int er){
 const int32_t*n=native->p,*p=enhanced->p;
 if(!glr_pair_candidate(enhanced,es,er)||!rgb||n[39]!=p[39]||n[0]<0||n[1]<0||n[2]<=0||n[3]<=0||n[0]+n[2]>1024||n[1]+n[3]>512||n[49]!=256||n[34]!=1||n[35]!=1)return 0;
 int wide=es||er||!high_eligible_limit(p,rg.w,rg.rgb,1);
 if(!ng.program[0]||!ng.program[1]){rg_scope_close();if(!ng_init())return 0;}
 unsigned prog=ng_pair_program(p[39],wide);if(!prog)return 0;
 if((rg.n||rg.cpu_dirty||rg.batch_n)&&!rg_flush())return 0;
 if(!storage_ready){rg_scope_close();glBindBuffer(SSBO,buffers[0]);glBufferData(SSBO,VRAM_WORDS*sizeof *input,NULL,STREAM_DRAW);glBindBuffer(SSBO,buffers[1]);glBufferData(SSBO,GLP_BATCH_WORDS*sizeof *output,NULL,STREAM_READ);glBindBuffer(SSBO,0);storage_ready=1;}
 uint32_t ne=(p[10]&GLP_TEXTURED)?glh_texture_bands(p,1):0,nn=(n[10]&GLP_TEXTURED)?glh_texture_bands(n,!fixed[0]):0;
 uint32_t dirty;if(ne&&nn&&!memcmp(p+11,n+11,7*sizeof(int32_t)))dirty=rg_texture_dirty(vram,p,ne|nn);else dirty=(ne?rg_texture_dirty(vram,p,ne):0)|(nn?rg_texture_dirty(vram,n,nn):0);
 int batch=pb_admit(n,p,wide,dirty,ne|nn);
 if(ng.disabled)return 0;
 if(dirty){rg_scope_close();if(ng.pair_fault)return 0;glBindBuffer(SSBO,buffers[0]);sync_dirty_input(vram,dirty);if(rg.texture_active)for(unsigned b=0;b<32;b++)if(dirty&(1u<<b))rg.texture_clean[b]=UINT16_MAX;glBindBuffer(SSBO,0);}
 uint32_t bits=ng_prepare(vram,rgb,n);if(!clean_errors())return 0;
 int prev=0,scoped=rg.dma_scope,dims[]={rg.w,rg.h},ndims[]={1024,512},r[8],rn[8];ng_repair(r,eb,es,er);ng_repair(rn,nb,ns,nr);
 if(batch){if(!wide)memset(r,0,sizeof r);if(!pb_queue(n,p,rn,r,fixed,wide,nb,ns,eb,es))return 0;ng_mark(n,bits);ng.triangles++;ng.paired++;rg.gpu_dirty|=rg_bands(p[1],p[3]);rg.triangles++;high_draws++;return 1;}
 if(scoped){rg_scope_use(prog);if(ng.disabled)return 0;if(!rg.native_bound){glBindBufferBase(SSBO,2,ng.surface[0]);glBindBufferBase(SSBO,3,ng.surface[1]);rg.native_bound=1;}if(rg.defer_barriers){rg_scope_rect(p);rg_scope_rect_kind(n,1);}}
 else{rg_scope_close();if(ng.disabled)return 0;glGetIntegerv(CURRENT_PROGRAM,&prev);glUseProgram(prog);glBindBufferBase(SSBO,0,buffers[0]);glBindBufferBase(SSBO,2,ng.surface[0]);glBindBufferBase(SSBO,3,ng.surface[1]);rg_bind();}
 rg_uniform(prog,RGU_P,p[39]?49:39,p);rg_uniform(prog,RGU_GRID,1,p+49);rg_uniform(prog,RGU_DIMS,2,dims);if(wide)rg_uniform(prog,RGU_REPAIR,8,r);
 rg_uniform(prog,RGU_N_P,n[39]?49:39,n);rg_uniform(prog,RGU_N_GRID,1,n+49);rg_uniform(prog,RGU_N_DIMS,2,ndims);rg_uniform(prog,RGU_N_REPAIR,8,rn);rg_uniform(prog,RGU_FIXED_ATTR,11,fixed);
 int ok=clean_errors();if(ok){unsigned groups=gl_tile_rect_groups(p)+gl_tile_rect_groups(n),gx,gy;int32_t rows[GL_TILE_DENSE_ROWS],meta[4]={0};
 if(rg.tile_enabled&&groups>=256&&rg_uniform_present(prog,RGU_TILE_META)){unsigned ngroups=0,egroups=0;int a=rg_tile_cached(n,nb,ns,1,rows,&ngroups);if(a>=0){int b=rg_tile_cached(p,eb,es,0,rows+a,&egroups);if(b>=0&&ngroups+egroups>0&&ngroups+egroups<=groups-groups/4&&rg_tile_upload(prog,a+b,rows)){groups=ngroups+egroups;meta[0]=(int)ngroups;meta[1]=a;meta[2]=(int)groups;meta[3]=a+b;}}}rg_uniform(prog,RGU_TILE_META,4,meta);gl_dispatch_grid(groups,1024,&gx,&gy);glDispatchCompute(gx,gy,1);rg_tile_unbind();if(scoped&&rg.defer_barriers)rg.barriers_saved++;else{glMemoryBarrier(SHADER_STORAGE_BARRIER|BUFFER_UPDATE_BARRIER);rg.barriers++;}}
 if(!scoped){glUseProgram(prev);glBindBufferBase(SSBO,0,0);glBindBufferBase(SSBO,2,0);glBindBufferBase(SSBO,3,0);rg_unbind();}
 if(!ok||!clean_errors()){rg_scope_close();ng.disabled=1;return 0;}
 ng_mark(n,bits);ng.triangles++;ng.paired++;rg.gpu_dirty|=rg_bands(p[1],p[3]);rg.triangles++;high_draws++;return 1;
}
uint64_t glr_native_paired(void){return ng.paired;}
/* R158-Claude-GL01: ordered paired batches.
 * Consecutive paired native+enhanced triangles of one DMA run (up to 32) are
 * queued and issued as ONE dispatch over a CPU list of the 8x8 tiles their
 * conservative coverage plans touch, each tile carrying a mask of the jobs
 * that meet it. Each invocation owns exactly one destination pixel and
 * applies the queued triangles to it in submission order, with the original
 * per-triangle kernels (n_pixel/pixel) unchanged: per-pixel read-modify-write
 * order, blending, mask test/set, dither and coverage are therefore identical
 * to the one-dispatch-per-triangle path. The batch is flushed before any
 * other surface operation (rg_scope_close is the common entry), before any
 * texture/native upload, at DMA end and at run finish/readback.
 * Default ON; HYBRID_GL_PAIR_BATCH=0 restores the per-triangle dispatch. */
enum { PB_MAX=32, PB_WORDS=128 };
static struct {
 unsigned prog[3],failed,n,k,pending_k,policy_read,enabled,depth_epoch;
 int depth_cached,pair_cached[2];
 int jobs[PB_MAX][PB_WORDS];
 uint32_t ebands;unsigned buffer;
 uint32_t *mask[2];int32_t *upload,*list;unsigned tiles,tw[2],th[2];uint64_t tile_total;
 uint64_t batches,triangles,flush_reasons[4],depth_batches,depth_triangles,depth_tiles,cached_depth_batches,cached_pair_batches;
} pb;
void glr_depth_batch_stats(uint64_t*b,uint64_t*t){if(b)*b=pb.depth_batches;if(t)*t=pb.depth_triangles;}
void glr_depth_cache_stats(uint64_t*b,uint64_t*t){if(b)*b=pb.cached_depth_batches;if(t)*t=pb.depth_tiles;}
uint64_t glr_pair_cached_batches(void){return pb.cached_pair_batches;}
void glr_pair_batch_stats(uint64_t*b,uint64_t*t){if(b)*b=pb.batches;if(t)*t=pb.triangles;}
uint64_t glr_pair_batch_tiles(void){return pb.tile_total;}
/* Test/diagnostic override of the default-on policy (no saved setting). */
void glr_pair_batch_enable(int on){pb_flush();pb.enabled=!!on;pb.policy_read=1;}
static void pb_replace_all(char**src,const char*old,const char*new){while(strstr(*src,old))if(!rg_replace(src,old,new))break;}
/* Rewrite one kernel so its per-triangle parameters are read straight from
 * the job record at index variable `base`: p[i] -> pj[base+i], grid ->
 * pj[base+49], repair[i] -> pj[base+50+i], fixed_attr[i] -> pj[base+58+i].
 * Only whole identifiers are rewritten; the kernel arithmetic is untouched. */
static char*pb_rewrite(char*src,const char*base){
 static const char*decl[]={"uniform int p[49];","uniform int p[39];","uniform int grid;","uniform int repair[8];","uniform int fixed_attr[11];"};
 for(unsigned i=0;i<sizeof decl/sizeof *decl;i++)while(strstr(src,decl[i]))if(!rg_replace(&src,decl[i],""))return src;
 size_t n=strlen(src),cap=n*3+1024,o=0;char*out=malloc(cap);if(!out){free(src);return NULL;}
 for(size_t i=0;i<n;){
  int boundary=i==0||!(isalnum((unsigned char)src[i-1])||src[i-1]=='_');const char*rep=NULL;size_t len=0;char tmp[96];
  if(boundary){
   if(!strncmp(src+i,"p[",2)){snprintf(tmp,sizeof tmp,"pj[%s+",base);rep=tmp;len=2;}
   else if(!strncmp(src+i,"repair[",7)){snprintf(tmp,sizeof tmp,"pj[%s+50+",base);rep=tmp;len=7;}
   else if(!strncmp(src+i,"fixed_attr[",11)){snprintf(tmp,sizeof tmp,"pj[%s+58+",base);rep=tmp;len=11;}
   else if(!strncmp(src+i,"grid",4)&&!(isalnum((unsigned char)src[i+4])||src[i+4]=='_')){snprintf(tmp,sizeof tmp,"pj[%s+49]",base);rep=tmp;len=4;}
  }
  if(rep){size_t r=strlen(rep);if(o+r+1>=cap)break;memcpy(out+o,rep,r);o+=r;i+=len;}
  else{if(o+2>=cap)break;out[o++]=src[i++];}
 }
 out[o]=0;free(src);return out;
}
/* Per-lane color state is shared by the affine and wide enhanced kernels:
 * both address the same pixel. Native and enhanced tiles are disjoint. */
static int pb_cache_color_source(char **s){
 const char *helpers="const int compact=0;\n"
 "uint pb_read15(int i){if(!pb_have15){pb_c15=native_px[i];pb_have15=true;}return pb_c15;}\n"
 "uint pb_readrgb(int i){if(!pb_havergb){pb_crgb=rgb_px[i];pb_havergb=true;}return pb_crgb;}\n";
 if(!rg_replace(s,"const int compact=0;",helpers))return 0;
 while(strstr(*s,"old=native_px[dest_index]"))if(!rg_replace(s,"old=native_px[dest_index]","old=pb_read15(dest_index)"))return 0;
 while(strstr(*s,"oldrgb=rgb_px[dest_index]"))if(!rg_replace(s,"oldrgb=rgb_px[dest_index]","oldrgb=pb_readrgb(dest_index)"))return 0;
 return rg_replace(s,"native_px[i]=a.x;if((p[10]&32)!=0)rgb_px[i]=a.y;",
 "pb_c15=a.x;pb_have15=true;pb_write15=true;if((p[10]&32)!=0){pb_crgb=a.y;pb_havergb=true;pb_writergb=true;}");
}
static unsigned pb_program_variant(int perspective,int cached){
 unsigned k=perspective;
 char*n=ng_draw_source(perspective),*e0=rg_draw_source(perspective,0,0),*e1=rg_draw_source(perspective,0,1),*src=NULL;
 const char*main="layout(local_size_x=8,local_size_y=8) in;void main(){pixel(ivec2(gl_GlobalInvocationID.xy));}";
 const char*input="layout(std430,binding=0) readonly buffer Input { uint src[]; };";
 if(!n||!e0||!e1||!rg_replace(&n,main,"")||!rg_replace(&e0,main,"")||!rg_replace(&e1,main,"")||!rg_replace(&n,"#version 430\n","")||!rg_replace(&e0,"#version 430\n","")||!rg_replace(&e1,"#version 430\n","")||!rg_replace(&e0,input,"")||!rg_replace(&e1,input,""))goto done;
 if(cached&&(!pb_cache_color_source(&n)||!pb_cache_color_source(&e0)||!pb_cache_color_source(&e1)))goto done;
 if(!(n=pb_rewrite(n,"pb_nb"))||!(e0=pb_rewrite(e0,"pb_eb"))||!(e1=pb_rewrite(e1,"pb_eb")))goto done;
 const char*names[]={"Resident15","ResidentRGB","native_px","rgb_px","p","grid","dims","repair","compact","edge","bias","readpx","texel","rgb","attr","depth","uv_fast","uv_attr","dither","blend","draw_pixel","pixel","weights","pb_read15","pb_readrgb"};
 char npre[2304]="#version 430\nlayout(std430,binding=7) readonly buffer PairJobs{int pj[];};int pb_nb;int pb_eb;\n",epre[2048]="",post[1024]="";
 if(cached)strcat(npre,"uint pb_c15,pb_crgb;bool pb_have15,pb_havergb,pb_write15,pb_writergb;\n");
 for(unsigned i=0;i<sizeof names/sizeof *names;i++){size_t a=strlen(npre),b=strlen(post),c=strlen(epre);snprintf(npre+a,sizeof npre-a,"#define %s n_%s\n",names[i],names[i]);snprintf(epre+c,sizeof epre-c,"#define %s e0_%s\n",names[i],names[i]);snprintf(post+b,sizeof post-b,"#undef %s\n",names[i]);}
 /* One workgroup = one 8x8 destination tile (absolute 8-aligned grid) of
  * one surface, from a CPU tile list carrying a 32-bit mask of the queued
  * jobs whose conservative coverage meets it. Each lane applies, in job
  * order, the unchanged per-triangle kernel to its own pixel. Job record
  * (128 ints): native p[49],grid,repair[8],fixed_attr[11] at 0; enhanced
  * p[49],grid,repair[8] at 69; enhanced wide flag at 127. */
 const char*tail_head=
 "uniform int pb_count;uniform int pb_tiles;uniform int pb_tile_base;\n"
 "layout(local_size_x=8,local_size_y=8) in;void main(){int k=int(gl_WorkGroupID.x+gl_WorkGroupID.y*gl_NumWorkGroups.x);if(k>=pb_tiles)return;"
 "ivec2 local=ivec2(gl_LocalInvocationID.xy);uint e=uint(pj[pb_tile_base+2*k]),m=uint(pj[pb_tile_base+2*k+1]);"
 "bool nat=(e>>31)!=0u;ivec2 g=ivec2(int(e&65535u),int((e>>16)&32767u))*8+local;";
 const char*tail_loop=
 "while(m!=0u){int j=findLSB(m);m&=m-1u;if(j>=pb_count)break;int b=j*128+(nat?0:69);"
 "if(g.x<pj[b]||g.y<pj[b+1]||g.x>=pj[b]+pj[b+2]||g.y>=pj[b+1]+pj[b+3])continue;ivec2 q=g-ivec2(pj[b],pj[b+1]);"
 "if(nat){pb_nb=b;n_pixel(q);}else{pb_eb=b;if(pj[j*128+127]!=0)pixel(q);else e0_pixel(q);}}";
 char tail[3000];snprintf(tail,sizeof tail,"%s%s%s%s}\n",tail_head,cached?"pb_have15=false;pb_havergb=false;pb_write15=false;pb_writergb=false;":"",tail_loop,cached?"if(nat){int idx=g.y*n_dims[0]+g.x;if(pb_write15)n_native_px[idx]=pb_c15;if(pb_writergb)n_rgb_px[idx]=pb_crgb;}else{int idx=g.y*dims[0]+g.x;if(pb_write15)native_px[idx]=pb_c15;if(pb_writergb)rgb_px[idx]=pb_crgb;}":"");
 size_t len=strlen(npre)+strlen(n)+strlen(epre)+strlen(e0)+2*strlen(post)+strlen(e1)+strlen(tail)+16;src=malloc(len);if(!src)goto done;
 snprintf(src,len,"%s%s\n%s%s%s\n%s%s\n%s",npre,n,post,epre,e0,post,e1,tail);
 if(getenv("HYBRID_GL_DUMP_PAIR_BATCH")){FILE*f=fopen(getenv("HYBRID_GL_DUMP_PAIR_BATCH"),"w");if(f){fputs(src,f);fclose(f);}}
 pb.prog[k]=compile_program_named(src,cached?(perspective?"ordered paired perspective cached destination":"ordered paired affine cached destination"):(perspective?"ordered paired perspective":"ordered paired affine"));clean_errors();
 if(pb.prog[k])pb.pair_cached[k]=cached;
 done:free(n);free(e0);free(e1);free(src);return pb.prog[k];
}
static unsigned pb_program(int perspective){
 unsigned k=perspective;if(pb.prog[k]||(pb.failed&(1u<<k)))return pb.prog[k];
 const char *opt=getenv("HYBRID_GL_PAIR_CACHE");
 if(!(opt&&!strcmp(opt,"0"))&&pb_program_variant(perspective,1))return pb.prog[k];
 if(!pb_program_variant(perspective,0))pb.failed|=1u<<k;
 return pb.prog[k];
}
/* R160: enhanced-only ordered depth batch. Reuse the exact resident
 * depth kernel. Each invocation owns one pixel for the complete job loop;
 * the native transaction still uses its own independent surface. */
/* R161: one tile lane owns one enhanced pixel throughout the batch.
 * Lazily load each destination plane on first use and commit each modified
 * plane once. Texture input is a separate immutable snapshot. Retain the
 * R160 variant if a driver rejects the private-state shader. */
static int pb_cache_depth_source(char **s){
 const char *helpers="uint pb_c15,pb_crgb;uvec2 pb_cdepth;bool pb_have15,pb_havergb,pb_havez,pb_write15,pb_writergb,pb_writez;\n"
 "uint pb_read15(int i){if(!pb_have15){pb_c15=native_px[i];pb_have15=true;}return pb_c15;}\n"
 "uint pb_readrgb(int i){if(!pb_havergb){pb_crgb=rgb_px[i];pb_havergb=true;}return pb_crgb;}\n"
 "uvec2 pb_readz(int i){if(!pb_havez){pb_cdepth=zbuf[i];pb_havez=true;}return pb_cdepth;}\n";
 const char *anchor="float z_sample; bool z_blended; int z_index;";
 char insert[1400];snprintf(insert,sizeof insert,"%s\n%s",anchor,helpers);
 if(!rg_replace(s,anchor,insert))return 0;
 while(strstr(*s,"old=native_px[dest_index]"))if(!rg_replace(s,"old=native_px[dest_index]","old=pb_read15(dest_index)"))return 0;
 while(strstr(*s,"oldrgb=rgb_px[dest_index]"))if(!rg_replace(s,"oldrgb=rgb_px[dest_index]","oldrgb=pb_readrgb(dest_index)"))return 0;
 if(!rg_replace(s,"uvec2 old_depth=zbuf[z_index]","uvec2 old_depth=pb_readz(z_index)"))return 0;
 return rg_replace(s,"if(!z_blended)zbuf[i]=uvec2(uint(z_epoch),floatBitsToUint(z_sample));native_px[i]=a.x;if((p[10]&32)!=0)rgb_px[i]=a.y;",
 "if(!z_blended){pb_cdepth=uvec2(uint(z_epoch),floatBitsToUint(z_sample));pb_havez=true;pb_writez=true;}pb_c15=a.x;pb_have15=true;pb_write15=true;if((p[10]&32)!=0){pb_crgb=a.y;pb_havergb=true;pb_writergb=true;}");
}
static unsigned pb_depth_program(void){
 if(pb.prog[2]||(pb.failed&4u))return pb.prog[2];
 const char *opt=getenv("HYBRID_GL_DEPTH_CACHE");int prefer=!(opt&&!strcmp(opt,"0"));
 for(int cached=prefer;cached>=0;cached--){
  char*s=rg_depth_source();if(!s)continue;
  const char*main="layout(local_size_x=8,local_size_y=8) in;void main(){pixel(ivec2(gl_GlobalInvocationID.xy));}";
  const char*head="uniform int pb_count;uniform int pb_tiles;uniform int pb_tile_base;\n"
  "layout(local_size_x=8,local_size_y=8) in;void main(){int k=int(gl_WorkGroupID.x+gl_WorkGroupID.y*gl_NumWorkGroups.x);if(k>=pb_tiles)return;uint e=uint(pj[pb_tile_base+2*k]),m=uint(pj[pb_tile_base+2*k+1]);ivec2 g=ivec2(int(e&65535u),int((e>>16)&32767u))*8+ivec2(gl_LocalInvocationID.xy);";
  const char*loop="while(m!=0u){int j=findLSB(m);m&=m-1u;if(j>=pb_count)break;pb_eb=j*128+69;ivec2 q=g-ivec2(pj[pb_eb],pj[pb_eb+1]);pixel(q);}";
  char tail[2200];snprintf(tail,sizeof tail,"%s%s%s%s}\n",head,cached?"pb_have15=false;pb_havergb=false;pb_havez=false;pb_write15=false;pb_writergb=false;pb_writez=false;":"",loop,cached?"int idx=g.y*dims[0]+g.x;if(pb_write15)native_px[idx]=pb_c15;if(pb_writergb)rgb_px[idx]=pb_crgb;if(pb_writez)zbuf[idx]=pb_cdepth;":"");
  if((cached&&!pb_cache_depth_source(&s))||!rg_replace(&s,"#version 430\n","#version 430\nlayout(std430,binding=7) readonly buffer DepthJobs{int pj[];};int pb_eb;\n")||!rg_replace(&s,main,tail)){free(s);continue;}
  s=pb_rewrite(s,"pb_eb");if(!s)continue;
  pb.prog[2]=compile_program_named(s,cached?"ordered True 3D depth cached destination":"ordered True 3D depth");free(s);clean_errors();
  if(pb.prog[2]){pb.depth_cached=cached;return pb.prog[2];}
 }
 pb.failed|=4u;return 0;
}
static int pb_policy(void){
 if(!pb.policy_read){const char*v=getenv("HYBRID_GL_PAIR_BATCH");pb.enabled=!(v&&!strcmp(v,"0"));pb.policy_read=1;}
 return pb.enabled;
}
static void pb_reset(void){for(unsigned i=0;i<pb.tiles;i++){uint32_t e=(uint32_t)pb.list[2*i];unsigned s=e>>31;pb.mask[s][((e>>16)&32767u)*pb.tw[s]+(e&65535u)]=0;}pb.tiles=0;pb.n=0;pb.ebands=0;}
/* Context teardown: programs and buffer belong to the context. */
static void pb_release_tiles(void){
 pb_reset();free(pb.mask[0]);free(pb.mask[1]);free(pb.upload);
 pb.mask[0]=pb.mask[1]=NULL;pb.upload=pb.list=NULL;
 memset(pb.tw,0,sizeof pb.tw);memset(pb.th,0,sizeof pb.th);
}
static void pb_destroy(void){
 if(live()){for(int i=0;i<3;i++)if(pb.prog[i])glDeleteProgram(pb.prog[i]);if(pb.buffer)glDeleteBuffers(1,&pb.buffer);}
 pb_release_tiles();
 unsigned policy=pb.policy_read,enabled=pb.enabled;uint64_t b=pb.batches,t=pb.triangles;memset(&pb,0,sizeof pb);pb.policy_read=policy;pb.enabled=enabled;pb.batches=b;pb.triangles=t;
}
static void pb_flush(void){
 if(!pb.n)return;
 unsigned n=pb.n,tiles=pb.tiles;pb.n=0;pb.tiles=0;
 for(unsigned i=0;i<tiles;i++){uint32_t e=(uint32_t)pb.list[2*i];unsigned s=e>>31,x=e&65535u,y=(e>>16)&32767u;pb.list[2*i+1]=(int32_t)pb.mask[s][y*pb.tw[s]+x];pb.mask[s][y*pb.tw[s]+x]=0;}
 if(!live()||ng.disabled){ng.disabled=ng.pair_fault=1;pb.ebands=0;return;}
 int depth=pb.k==2;unsigned prog=pb.prog[pb.k];int prev=0;
 int count=(int)n,ntiles=(int)tiles,base=(int)(n*PB_WORDS),dims[]={rg.w,rg.h},ndims[]={1024,512};
 if(!pb.buffer)glGenBuffers(1,&pb.buffer);
 /* Immediate writers publish both bits, including previous batches.
  * Deferred scope writes still require their full barrier. */
 if(rg.pending_n)rg_scope_barrier();else if(!rg.elide_barriers){glMemoryBarrier(SHADER_STORAGE_BARRIER|BUFFER_UPDATE_BARRIER);rg.barriers++;}
 glGetIntegerv(CURRENT_PROGRAM,&prev);glUseProgram(prog);
 glBindBufferBase(SSBO,0,buffers[0]);if(depth)glBindBufferBase(SSBO,6,rg.depth_buffer);else{glBindBufferBase(SSBO,2,ng.surface[0]);glBindBufferBase(SSBO,3,ng.surface[1]);}rg_bind();
 size_t jb=(size_t)n*PB_WORDS*sizeof(int),tb=(size_t)tiles*2*sizeof(int32_t);
 glBindBuffer(SSBO,pb.buffer);
 /* R162: reserve the maximum job prefix immediately before the tile list.
  * Start the upload at the live job prefix, not at the allocation base.
  * No tile copying or unused job bytes; the shader's offsets stay identical.
  * A single data-bearing store replaces orphan + two subdata calls. */
 const char*legacy=getenv("HYBRID_GL_BATCH_UPLOAD");
 if(legacy&&!strcmp(legacy,"0")){
  glBufferData(SSBO,(ptrdiff_t)(jb+tb),NULL,STREAM_DRAW);
  glBufferSubData(SSBO,0,(ptrdiff_t)jb,pb.jobs);
  if(tb)glBufferSubData(SSBO,(ptrdiff_t)jb,(ptrdiff_t)tb,pb.list);
 }else{
  int32_t*start=pb.list-(size_t)n*PB_WORDS;
  memcpy(start,pb.jobs,jb);
  glBufferData(SSBO,(ptrdiff_t)(jb+tb),start,STREAM_DRAW);
 }
 glBindBufferBase(SSBO,7,pb.buffer);
 rg_uniform(prog,RGU_DIMS,2,dims);if(depth){int epoch=(int)pb.depth_epoch;rg_uniform(prog,RGU_Z_EPOCH,1,&epoch);}else{rg_uniform(prog,RGU_E0_DIMS,2,dims);rg_uniform(prog,RGU_N_DIMS,2,ndims);}rg_uniform(prog,RGU_PB_COUNT,1,&count);rg_uniform(prog,RGU_PB_TILES,1,&ntiles);rg_uniform(prog,RGU_PB_TILE_BASE,1,&base);
 if(tiles){unsigned gx,gy;gl_dispatch_grid(tiles,1024,&gx,&gy);glDispatchCompute(gx,gy,1);}
 glMemoryBarrier(SHADER_STORAGE_BARRIER|BUFFER_UPDATE_BARRIER);rg.barriers++;
 glBindBufferBase(SSBO,7,0);if(depth&&!rg.depth_bound)glBindBufferBase(SSBO,6,0);glUseProgram((unsigned)prev);
 if(!rg.scoped_bound){glBindBufferBase(SSBO,0,0);glBindBufferBase(SSBO,2,0);glBindBufferBase(SSBO,3,0);rg_unbind();}
 else if(!rg.native_bound){glBindBufferBase(SSBO,2,0);glBindBufferBase(SSBO,3,0);}
 glBindBuffer(SSBO,0);
 if(!clean_errors()){ng.disabled=ng.pair_fault=1;pb.ebands=0;return;} /* finish then fails and the CPU replays the run */
 if(depth){pb.depth_batches++;pb.depth_triangles+=n;pb.depth_tiles+=tiles;if(pb.depth_cached)pb.cached_depth_batches++;}else{pb.batches++;pb.triangles+=n;pb.tile_total+=tiles;if(pb.pair_cached[pb.k])pb.cached_pair_batches++;}pb.ebands=0;
}
static void pb_depth_flush(void){if(pb.n&&pb.k==2)pb_flush();}
static void pb_flush_for_native(void){if(pb.n&&pb.k!=2)pb_flush();}
/* Mark the absolute 8x8 tiles a job may touch: the planner's conservative
 * rows (the same coverage the single-triangle path dispatches) or, when the
 * planner declines, the whole box. */
static int pb_mark(const int32_t*p,const int64_t bias[3],int seam,int native,unsigned bit){
 unsigned s=native?1:0,tw=pb.tw[s],th=pb.th[s];uint32_t*m=pb.mask[s];
 /* Shares the single-triangle path's plan cache (dense rows: low 20 bits
  * cumulative tile end, bits 20..29 first tile X; empty rows repeat). */
 int32_t rows[GL_TILE_DENSE_ROWS];unsigned groups=0;int n=rg.tile_enabled?rg_tile_cached(p,bias,seam,native,rows,&groups):-1;
 int spans=n<=0?1:n; /* no plan or empty plan: whole box, like the single path */
 for(int r=0;r<spans;r++){int x0,x1,y0,y1;
  if(n<=0){x0=p[0];x1=p[0]+p[2]-1;y0=p[1];y1=p[1]+p[3]-1;}
  else{unsigned end=(uint32_t)rows[r]&GL_TILE_ENDPOINT_MASK,prevend=r?((uint32_t)rows[r-1]&GL_TILE_ENDPOINT_MASK):0;if(end==prevend)continue;
   int begin=(int)((uint32_t)rows[r]>>20);x0=p[0]+begin*8;x1=p[0]+(begin+(int)(end-prevend))*8-1;y0=p[1]+r*8;y1=y0+7;
   if(x1>p[0]+p[2]-1)x1=p[0]+p[2]-1;if(y1>p[1]+p[3]-1)y1=p[1]+p[3]-1;}
  if(x0<0||y0<0||x1<x0||y1<y0)return 0;
  for(unsigned ty=(unsigned)y0/8;ty<=(unsigned)y1/8;ty++)for(unsigned tx=(unsigned)x0/8;tx<=(unsigned)x1/8;tx++){
   if(tx>=tw||ty>=th)return 0;uint32_t*w=&m[ty*tw+tx];
   if(!*w)pb.list[2*pb.tiles++]=(int32_t)((s<<31)|(ty<<16)|tx);*w|=bit;
  }
 }
 return 1;
}
static int pb_alloc_tiles(void){
 if(!pb.mask[0]){pb.tw[0]=(unsigned)(rg.w+7)/8;pb.th[0]=(unsigned)(rg.h+7)/8;pb.tw[1]=128;pb.th[1]=64;
  pb.mask[0]=calloc((size_t)pb.tw[0]*pb.th[0],sizeof(uint32_t));pb.mask[1]=calloc(128*64,sizeof(uint32_t));pb.upload=malloc((PB_MAX*PB_WORDS+((size_t)pb.tw[0]*pb.th[0]+128*64)*2)*sizeof(int32_t));
  if(!pb.mask[0]||!pb.mask[1]||!pb.upload){free(pb.mask[0]);free(pb.mask[1]);free(pb.upload);pb.mask[0]=pb.mask[1]=NULL;pb.upload=pb.list=NULL;pb.enabled=0;return 0;}
  pb.list=pb.upload+PB_MAX*PB_WORDS;}
 return 1;
}
/* Decide before any upload. Uploads (texture snapshot or fresh native bands)
 * must precede every queued triangle that could observe them, so a pending
 * batch is flushed first; the triangle itself may still start a new batch.
 * Textures are sampled from the uploaded snapshot (binding 0), never from
 * the surfaces the queued triangles write. */
static int pb_admit(const int32_t*n,const int32_t*p,int wide,uint32_t dirty,uint32_t needed){
 (void)wide;(void)needed;
 if(!pb_policy()||!rg.dma_scope||!storage_ready||ng.disabled||!rg.w||!rg.h)return 0;
 if(p[0]<0||p[1]<0||p[2]<=0||p[3]<=0||p[0]+p[2]>rg.w||p[1]+p[3]>rg.h)return 0;
 if(!pb_alloc_tiles())return 0;
 unsigned k=p[39];uint32_t fresh=ng_fresh(band_mask(n[1],n[3]));
 if(pb.n&&(pb.k!=k||pb.n==PB_MAX)){pb.flush_reasons[0]++;pb_flush();}
 if(pb.n&&(dirty||fresh)){pb.flush_reasons[1]++;pb_flush();}
 if(ng.disabled||!pb_program(p[39]))return 0;
 pb.pending_k=k;return 1;
}
static int pb_queue(const int32_t*n,const int32_t*p,const int rn[8],const int r[8],const int32_t fixed[11],int wide,const int64_t nb[3],int ns,const int64_t eb[3],int es){
 if(!pb.n)pb.k=pb.pending_k;
 int*q=pb.jobs[pb.n];memset(q,0,PB_WORDS*sizeof(int));
 memcpy(q,n,49*sizeof(int));q[49]=n[49];memcpy(q+50,rn,8*sizeof(int));memcpy(q+58,fixed,11*sizeof(int));
 memcpy(q+69,p,49*sizeof(int));q[118]=p[49];memcpy(q+119,r,8*sizeof(int));q[127]=wide;
 unsigned bit=UINT32_C(1)<<pb.n;
 if(!pb_mark(n,nb,ns,1,bit)||!pb_mark(p,eb,es,0,bit)){
  /* Roll back only the rejected job; preceding jobs remain replayable. */
  unsigned out=0;
  for(unsigned i=0;i<pb.tiles;i++){uint32_t e=(uint32_t)pb.list[2*i];unsigned s=e>>31;uint32_t*m=&pb.mask[s][((e>>16)&32767u)*pb.tw[s]+(e&65535u)];*m&=~bit;if(*m)pb.list[2*out++]=(int32_t)e;}
  pb.tiles=out;pb_flush();return 0;
 }
 pb.n++;return 1;
}
static int pb_depth_queue(const int32_t*p,const int64_t bias[3],int seam,int rejected){
 const char*opt=getenv("HYBRID_GL_DEPTH_BATCH");
 if(!pb_policy()||(opt&&!strcmp(opt,"0"))||!rg.dma_scope||!rg.depth_buffer||ng.disabled||rg.rect_batch||rg.batch_program[0])return 0;
 if(p[0]<0||p[1]<0||p[2]<=0||p[3]<=0||p[0]+p[2]>rg.w||p[1]+p[3]>rg.h)return 0;
 if(!pb_alloc_tiles()||!pb_depth_program())return 0;
 if(pb.n&&(pb.k!=2||pb.n==PB_MAX||pb.depth_epoch!=rg.depth_epoch))pb_flush();
 if(ng.pair_fault)return 0;
 if(!pb.n){pb.k=2;pb.depth_epoch=rg.depth_epoch;}
 int*q=pb.jobs[pb.n];memset(q,0,PB_WORDS*sizeof(int));memcpy(q+69,p,50*sizeof(int));ng_repair(q+119,bias,seam,rejected);
 unsigned bit=UINT32_C(1)<<pb.n;
 if(!pb_mark(p,bias,seam,0,bit)){
  unsigned out=0;for(unsigned i=0;i<pb.tiles;i++){uint32_t e=(uint32_t)pb.list[2*i];unsigned surf=e>>31;uint32_t*m=&pb.mask[surf][((e>>16)&32767u)*pb.tw[surf]+(e&65535u)];*m&=~bit;if(*m)pb.list[2*out++]=(int32_t)e;}pb.tiles=out;pb_flush();return 0;
 }
 pb.n++;return 1;
}
void glr_native_upload_stats(uint64_t*c,uint64_t*b){if(c)*c=ng.upload_calls;if(b)*b=ng.upload_bytes;}
int glr_depth_draw(const uint16_t*vram,const GLHighPrimitive*job,const int64_t bias[3],int seam,int rejected){
 const int32_t*p=job->p;if(!rg.px||((p[10]&GLP_SEMI)&&!(p[10]&GLP_TEXTURED))||p[18]||!high_eligible_grid(p,rg.w,rg.rgb,1,1))return 0;
 for(int i=0;i<3;i++){uint64_t bits=(uint32_t)p[40+2*i]|((uint64_t)(uint32_t)p[41+2*i]<<32);double z;memcpy(&z,&bits,8);if(!(z>=1.0/65536.0&&z<=4096.0))return 0;}
 if(!rg_depth_init())return 0;rg.depth_request=1;int ok=glr_draw(vram,job,bias,seam,rejected);rg.depth_request=0;
 if(ok){rg.depth_active=1;rg.depth_draws++;}else glr_depth_boundary();return ok;
}
int glr_draw(const uint16_t*vram,const GLHighPrimitive*job,const int64_t bias[3],int seam,int rejected){
 if(!rg.px||ng.pair_fault)return 0;int depth=rg.depth_request;if(!depth)glr_depth_boundary();const int32_t*p=job->p;int wide=depth||seam||rejected||!high_eligible_limit(p,rg.w,rg.rgb,1);if(wide&&!high_eligible_grid(p,rg.w,rg.rgb,1,1))return 0;
 unsigned variant=p[39]+2*wide;int raster=rg.raster&&!wide&&!p[49]&&!p[39]&&!high_dependent(p);
 uint32_t needed=(p[10]&GLP_TEXTURED)?glh_texture_bands(p,1):0;
 int queue=!depth&&rg.batch_program[variant]&&!raster&&(!rg.rect_batch||rg.dma_scope);
 uint32_t dirty=needed?rg_texture_dirty(vram,p,needed):0;
 if(rg.batch_n){int changed=!!(dirty&rg.batch_deps);
  if(changed)rg.batch_texture_breaks++;
  if(!queue||rg.batch_variant!=variant||rg.batch_n==RG_BATCH_MAX||changed||(rg.rect_batch&&!rg_rect_compatible(p))){if(!(rg.rect_batch?rg_flush_tri():rg_flush())){rg_failed();return 0;}}
 }
 if((rg.n||rg.cpu_dirty)&&!rg_flush()){rg_failed();return 0;}
 if(!storage_ready){glBindBuffer(SSBO,buffers[0]);glBufferData(SSBO,VRAM_WORDS*sizeof *input,NULL,STREAM_DRAW);glBindBuffer(SSBO,buffers[1]);glBufferData(SSBO,GLP_BATCH_WORDS*sizeof *output,NULL,STREAM_READ);glBindBuffer(SSBO,0);storage_ready=1;}if(dirty){rg_scope_close();if(ng.pair_fault)return 0;glBindBuffer(SSBO,buffers[0]);sync_dirty_input(vram,dirty);if(rg.texture_active)for(unsigned b=0;b<32;b++)if(dirty&(1u<<b))rg.texture_clean[b]=UINT16_MAX;glBindBuffer(SSBO,0);}
 if(depth&&pb_depth_queue(p,bias,seam,rejected)){rg.gpu_dirty|=rg_bands(p[1],p[3]);rg.triangles++;high_draws++;return 1;}
 if(ng.pair_fault)return 0;
 if(queue){if(!rg.rect_batch)rg_scope_close();int*q=rg.batch_jobs[rg.batch_n];memcpy(q,p,50*sizeof(int));memset(q+50,0,8*sizeof(int));q[50]=seam;q[51]=rejected;if(seam)for(int i=0;i<3;i++){double d=(double)bias[i];uint64_t u;memcpy(&u,&d,8);uint32_t lo=(uint32_t)u,hi=(uint32_t)(u>>32);memcpy(q+52+i*2,&lo,4);memcpy(q+53+i*2,&hi,4);}glBindBuffer(SSBO,0);if(!clean_errors()){rg_failed();return 0;}rg.batch_variant=variant;rg.batch_n++;rg.batch_deps|=needed;rg.batch_bands|=rg_bands(p[1],p[3]);rg.triangles++;high_draws++;return 1;}
 int prev=0;int scoped=rg.dma_scope&&!raster;int dims[]={rg.w,rg.h};unsigned prog=depth?rg.depth_program:raster?rg.raster:rg.compute[p[39]+2*wide];
 if(scoped){rg_scope_use(prog);if(ng.pair_fault)return 0;if(rg.defer_barriers)rg_scope_rect(p);}else{rg_scope_close();if(ng.pair_fault)return 0;glGetIntegerv(CURRENT_PROGRAM,&prev);glBindBufferBase(SSBO,0,buffers[0]);rg_bind();}
 if(raster){RGState s;rg_state_begin(&s);rgBindFramebuffer(0x8d40,rg.fbo);rgViewport(0,0,rg.w,rg.h);rgEnable(0x0c11);rgScissor(p[0],p[1],p[2],p[3]);glUseProgram(prog);rg_uniform(prog,RGU_P,39,p);rg_uniform(prog,RGU_DIMS,2,dims);rg_uniform(prog,RGU_GRID,1,p+49);rgDrawArrays(4,0,3);glMemoryBarrier(SHADER_STORAGE_BARRIER|BUFFER_UPDATE_BARRIER);rg_state_end(&s);}
 else{if(!scoped)glUseProgram(prog);if(depth){int epoch=(int)rg.depth_epoch;if(!scoped||!rg.depth_bound){glBindBufferBase(SSBO,6,rg.depth_buffer);if(scoped)rg.depth_bound=1;}rg_uniform(prog,RGU_Z_EPOCH,1,&epoch);}rg_uniform(prog,RGU_P,(depth||p[39])?49:39,p);rg_uniform(prog,RGU_DIMS,2,dims);rg_uniform(prog,RGU_GRID,1,p+49);if(wide){int repair[8]={seam,rejected};if(seam)for(int i=0;i<3;i++){double d=(double)bias[i];uint64_t u;memcpy(&u,&d,8);uint32_t lo=(uint32_t)u,hi=(uint32_t)(u>>32);memcpy(repair+2+i*2,&lo,4);memcpy(repair+3+i*2,&hi,4);}rg_uniform(prog,RGU_REPAIR,8,repair);}rg_triangle_dispatch(prog,p,bias,seam,0);if(scoped&&rg.defer_barriers)rg.barriers_saved++;else{glMemoryBarrier(SHADER_STORAGE_BARRIER|BUFFER_UPDATE_BARRIER);rg.barriers++;}if(!scoped)glUseProgram(prev);}
 if(!scoped){if(depth)glBindBufferBase(SSBO,6,0);glBindBufferBase(SSBO,0,0);rg_unbind();}if(!clean_errors()){rg_failed();return 0;}rg.gpu_dirty|=rg_bands(p[1],p[3]);rg.triangles++;rg.rasterized+=raster;high_draws++;return 1;
}
/* R114: integer-grid sprites and line samples, shared foreground math.
 * Source texture snapshot must not overlap any pending native writes or this
 * operation's destination. Each lane owns one native pixel and its enhanced
 * block, so there is no destination race. */
static unsigned ng_blit_program(void){
 const char *a=strstr(high_shader,"uint readpx("),*b=strstr(high_shader,"int attr(");
 const char *c=strstr(high_shader,"const int dither[16]"),*d=strstr(high_shader,"uvec2 draw_pixel(");
 if(!a||!b||!c||!d)return 0;
 const char *head="#version 430\nlayout(local_size_x=8,local_size_y=8)in;layout(std430,binding=0)readonly buffer Input{uint src[];};layout(std430,binding=2)buffer Native{uint np[];};layout(std430,binding=3)buffer NativeRGB{uint nr[];};layout(std430,binding=4)buffer High{uint hp[];};layout(std430,binding=5)buffer HighRGB{uint hr[];};uniform int p[39];uniform int dims[3];\n";
 const char *body=
 "void store_pixel(uint fg,ivec3 wide,bool semi,inout uint dst,inout uint dest_rgb){if((p[18]&2)!=0&&(dst&32768u)!=0u)return;if(semi){ivec3 f=blend(rgb(dst),rgb(fg),31);fg=(fg&32768u)|uint(f.r|(f.g<<5)|(f.b<<10));wide=blend(ivec3(int((dest_rgb>>16)&255u),int((dest_rgb>>8)&255u),int(dest_rgb&255u)),wide,255);}dst=fg;dest_rgb=uint((wide.r<<16)|(wide.g<<8)|wide.b);}\n"
 "void main(){ivec2 q=ivec2(gl_GlobalInvocationID.xy),pixel;ivec3 col=ivec3(p[19],p[20],p[21]);int u=0,v=0;"
 "if(p[4]==1){if(q.y!=0||q.x>p[9])return;int i=q.x,n=p[9];pixel=ivec2(p[5],p[6]);if(n!=0){ivec2 delta=ivec2(p[7],p[8]);pixel+=(delta*i*2+ivec2(delta.x>=0?n:-n,delta.y>=0?n:-n))/(2*n);if((p[10]&8)!=0)col+=(ivec3(p[24],p[25],p[26])-col)*i/n;}if(pixel.x<p[0]||pixel.y<p[1]||pixel.x>=p[0]+p[2]||pixel.y>=p[1]+p[3])return;}"
 "else{if(q.x>=p[2]||q.y>=p[3])return;pixel=q+ivec2(p[0],p[1]);ivec2 delta=pixel-ivec2(p[5],p[6]);u=p[22]+delta.x*p[7];v=p[23]+delta.y*p[8];}"
 "if(p[27]==2){ivec2 srcpix=(q+ivec2(p[5],p[6]))%ivec2(1024,512);pixel%=ivec2(1024,512);uint force=(p[18]&1)!=0?32768u:0u;int i=pixel.y*1024+pixel.x,k=srcpix.y*1024+srcpix.x;if((p[18]&2)==0||(np[i]&32768u)==0u){np[i]=np[k]|force;nr[i]=nr[k];}for(int y=0;y<dims[1];y++)for(int x=0;x<dims[0];x++){int j=(pixel.y*dims[1]+y)*dims[2]+pixel.x*dims[0]+x,l=(srcpix.y*dims[1]+y)*dims[2]+srcpix.x*dims[0]+x;if((p[18]&2)==0||(hp[j]&32768u)==0u){hp[j]=hp[l]|force;hr[j]=hr[l];}}return;}"
 "if(p[27]==1){uint fg=uint((col.r>>3)|((col.g>>3)<<5)|((col.b>>3)<<10)),wide=uint((col.r<<16)|(col.g<<8)|col.b);int i=pixel.y*1024+pixel.x;np[i]=fg;nr[i]=wide;for(int y=0;y<dims[1];y++)for(int x=0;x<dims[0];x++){int j=(pixel.y*dims[1]+y)*dims[2]+pixel.x*dims[0]+x;hp[j]=fg;hr[j]=wide;}return;}"
 "int dd=(p[10]&16)!=0?dither[(pixel.y&3)*4+(pixel.x&3)]:0;uint mask=0u;ivec3 native,wide;bool semi=(p[10]&4)!=0;"
 "if((p[10]&1)!=0){uint t=texel(u,v);if(t==0u)return;mask=t&32768u;semi=semi&&mask!=0u;ivec3 tr=rgb(t);if((p[10]&2)!=0){native=tr;wide=(tr<<3)|(tr>>2);}else{ivec3 shaded=(tr*col)>>4;native=clamp(shaded+ivec3(dd),ivec3(0),ivec3(255))>>3;wide=clamp(shaded,ivec3(0),ivec3(255));}}else{native=clamp(col+ivec3(dd),ivec3(0),ivec3(255))>>3;wide=col;}"
 "if((p[18]&1)!=0)mask=32768u;uint fg=uint(native.r|(native.g<<5)|(native.b<<10))|mask;int i=pixel.y*1024+pixel.x;store_pixel(fg,wide,semi,np[i],nr[i]);"
 "for(int y=0;y<dims[1];y++)for(int x=0;x<dims[0];x++){int j=(pixel.y*dims[1]+y)*dims[2]+pixel.x*dims[0]+x;store_pixel(fg,wide,semi,hp[j],hr[j]);}}\n";
 size_t n=strlen(head)+(size_t)(b-a)+(size_t)(d-c)+strlen(body)+1;char *src=malloc(n);if(!src)return 0;
 snprintf(src,n,"%s%.*s%.*s%s",head,(int)(b-a),a,(int)(d-c),c,body);unsigned prog=compile_program(src);free(src);return prog;
}
/* R134: two independent workgroups, native and enhanced. Stage each
 * row before writing, then make the writes visible before the next row.
 * This deliberately is not a rectangle snapshot or reverse-order memmove.
 * Scratch intervals are disjoint; their size is bounded by 9,216 pixels. */
static const char ng_copy_ordered_src[]=
 "#version 430\nlayout(local_size_x=128)in;"
 "layout(std430,binding=2)coherent buffer N{uint np[];};layout(std430,binding=3)coherent buffer R{uint nr[];};"
 "layout(std430,binding=4)coherent buffer H{uint hp[];};layout(std430,binding=5)coherent buffer C{uint hr[];};"
 "layout(std430,binding=6)coherent buffer T{uvec2 row[];};uniform int p[19];uniform int dims[3];\n"
 "void main(){bool high=gl_WorkGroupID.x!=0u;int sx=high?dims[0]:1,sy=high?dims[1]:1,w=high?dims[2]:1024,h=512*sy,n=p[2]*sx,base=high?p[2]:0;uint force=(p[18]&1)!=0?32768u:0u;int lane=int(gl_LocalInvocationID.x);"
 "for(int y=0;y<p[3]*sy;y++){for(int x=lane;x<n;x+=128){int i=((p[6]*sy+y)%h)*w+(p[5]*sx+x)%w;row[base+x]=high?uvec2(hp[i],hr[i]):uvec2(np[i],nr[i]);}memoryBarrierBuffer();barrier();"
 "for(int x=lane;x<n;x+=128){int i=((p[1]*sy+y)%h)*w+(p[0]*sx+x)%w;uvec2 v=row[base+x];if(high){if((p[18]&2)==0||(hp[i]&32768u)==0u){hp[i]=v.x|force;hr[i]=v.y;}}else if((p[18]&2)==0||(np[i]&32768u)==0u){np[i]=v.x|force;nr[i]=v.y;}}memoryBarrierBuffer();barrier();}}\n";
static uint32_t ng_wrap_bands(int y,int h){int a=h<512-y?h:512-y;return band_mask(y,a)|(h>a?band_mask(0,h-a):0);}
/* Only complete destination bands may omit initialization. A wrapped
 * span consists of two disjoint row intervals; 512 rows cover all bands. */
static uint32_t ng_full_bands(int y,int h){
 if(h==512)return UINT32_MAX;
 int a=h<512-y?h:512-y;uint32_t bits=0;
 for(int b=(y+15)/16;b<(y+a)/16;b++)bits|=UINT32_C(1)<<b;
 for(int b=0;b<(h-a)/16;b++)bits|=UINT32_C(1)<<b;
 return bits;
}
int glr_native_run_blit(const uint16_t*vram,const uint32_t*rgb,const int32_t*p){glr_depth_boundary();
 if(!rg.px||!rg.rgb||!rgb||ng.disabled||p[0]<0||p[1]<0||p[2]<=0||p[3]<=0||p[0]>=1024||p[1]>=512||p[2]>1024||p[3]>512||
    (p[27]!=2&&(p[0]+p[2]>1024||p[1]+p[3]>512)))return 0;
 if(p[27]==2&&(p[5]<0||p[5]>=1024||p[6]<0||p[6]>=512))return 0;
 /* R148: simple lines and rectangles can share the existing DMA scope
  * with triangles. Copies can read from arbitrary pending destinations;
  * retain their full barrier and original submission path. */
 int scoped=rg.dma_scope&&p[27]!=2;
 if((!scoped||rg.n||rg.cpu_dirty||rg.batch_n)&&!rg_flush())return 0;
 if(!ng.program[0]||!ng.program[1]){rg_scope_close();if(!ng_init())return 0;}
 int ordered=p[27]==2&&rg_overlap(p[0],p[5],p[2],1024)&&rg_overlap(p[1],p[6],p[3],512);
 if(ordered){if(!ng.copy_ordered)ng.copy_ordered=compile_program(ng_copy_ordered_src);if(!ng.copy_ordered)return 0;}
 else if(!ng.blit){rg_scope_close();ng.blit=ng_blit_program();if(!ng.blit)return 0;}
 if(!storage_ready){rg_scope_close();glBindBuffer(SSBO,buffers[0]);glBufferData(SSBO,VRAM_WORDS*sizeof *input,NULL,STREAM_DRAW);glBindBuffer(SSBO,buffers[1]);glBufferData(SSBO,GLP_BATCH_WORDS*sizeof *output,NULL,STREAM_READ);glBindBuffer(SSBO,0);storage_ready=1;}
 /* Sprite UVs wrap and are not triangle attributes: use the full page. */
 uint32_t needed=(p[10]&GLP_TEXTURED)?glh_texture_bands(p,0):0,dirty=needed?rg_texture_dirty(vram,p,needed):0;
 if(dirty){rg_scope_close();if(ng.pair_fault)return 0;glBindBuffer(SSBO,buffers[0]);sync_dirty_input(vram,dirty);if(rg.texture_active)for(unsigned b=0;b<32;b++)if(dirty&(1u<<b))rg.texture_clean[b]=UINT16_MAX;glBindBuffer(SSBO,0);}
 uint32_t bits,source=0;
 if(p[27]==1&&p[0]==0&&p[2]==1024){bits=band_mask(p[1],p[3]);uint32_t overwrite=ng_full_bands(p[1],p[3]);
  uint32_t fresh=ng_fresh(bits)&~overwrite;if(fresh){rg_scope_barrier();ng_upload_bands(vram,rgb,fresh);glMemoryBarrier(BUFFER_UPDATE_BARRIER|SHADER_STORAGE_BARRIER);}}
 else if(p[27]==2){bits=ng_wrap_bands(p[1],p[3]);source=ng_wrap_bands(p[6],p[3]);
  /* A full-width unconditional copy never reads its old destination.
   * Retain every source band, even for ordered overlapping copies. */
  uint32_t overwrite=ng.skip_copy_overwrite&&p[2]==1024&&!(p[18]&2)?ng_full_bands(p[1],p[3]):0;
  uint32_t fresh=ng_fresh((bits&~overwrite)|source);
  if(fresh){rg_scope_barrier();ng_upload_bands(vram,rgb,fresh);glMemoryBarrier(BUFFER_UPDATE_BARRIER|SHADER_STORAGE_BARRIER);}}
 else bits=ng_prepare(vram,rgb,p);
 if(!clean_errors())return 0;
 /* Reuse the 4 MiB native gather buffer as ordered-row scratch. At most
  * 9,216 uvec2 entries (72 KiB) are needed. The dispatch barrier completes
  * scratch use before any later gather; no per-copy allocation or upload. */
 unsigned prog=ordered?ng.copy_ordered:ng.blit;
 int prev=0,dims[]={rg.sx,rg.sy,rg.w};
 if(scoped){rg_scope_use(prog);if(ng.disabled)return 0;if(!rg.native_bound){glBindBufferBase(SSBO,2,ng.surface[0]);glBindBufferBase(SSBO,3,ng.surface[1]);rg.native_bound=1;}if(rg.defer_barriers){int enhanced[]={p[0]*rg.sx,p[1]*rg.sy,p[2]*rg.sx,p[3]*rg.sy};rg_scope_rect(enhanced);rg_scope_rect_kind(p,1);}}
 else{rg_scope_close();if(ng.disabled)return 0;glGetIntegerv(CURRENT_PROGRAM,&prev);glUseProgram(prog);glBindBufferBase(SSBO,0,buffers[0]);glBindBufferBase(SSBO,2,ng.surface[0]);glBindBufferBase(SSBO,3,ng.surface[1]);rg_bind();}
 rg_uniform(prog,RGU_P,ordered?19:39,p);rg_uniform(prog,RGU_DIMS,3,dims);
 if(ordered){glBindBufferBase(SSBO,6,ng.output);glDispatchCompute(2,1,1);}else glDispatchCompute(p[4]?(p[9]+8)/8:(p[2]+7)/8,p[4]?1:(p[3]+7)/8,1);
 if(scoped&&rg.defer_barriers)rg.barriers_saved++;else{glMemoryBarrier(SHADER_STORAGE_BARRIER|BUFFER_UPDATE_BARRIER);rg.barriers++;}if(ordered)glBindBufferBase(SSBO,6,0);
 if(!scoped){glUseProgram(prev);glBindBufferBase(SSBO,0,0);glBindBufferBase(SSBO,2,0);glBindBufferBase(SSBO,3,0);rg_unbind();}if(!clean_errors()){rg_scope_close();ng.disabled=1;return 0;}
 int bounds[4]={p[0],p[1],p[2],p[3]};if(p[27]==2&&p[0]+p[2]>1024){bounds[0]=0;bounds[2]=1024;}
 if(p[27]==2&&p[1]+p[3]>512){bounds[3]=512-p[1];ng_mark(bounds,band_mask(bounds[1],bounds[3]));bounds[1]=0;bounds[3]=p[3]-(512-p[1]);ng_mark(bounds,band_mask(0,bounds[3]));}else ng_mark(bounds,bits);if(ng.cache_source)ng.source_ready|=source;ng.blits++;rg.gpu_dirty|=bits;return 1;
}
uint64_t glr_native_run_blits(void){return ng.blits;}
/* The custom reticle uses the same original sprite mask and integer tint
 * arithmetic as the CPU compositor. Overlay directly in the display shader. */
void glr_crosshair(const CrosshairSettings*c,const CrosshairSprite*s,int live){
 rg.cross_on=live&&c&&s&&s->ready&&c->enabled&&c->value[CROSS_TRANSPARENCY]<100;
 if(!rg.cross_on)return;
 for(int i=0;i<5;i++)rg.cross_values[i]=cross_clamp(i,c->value[i]);
 for(int y=0;y<24;y++){uint32_t m=0;for(int x=0;x<32;x++)if(s->mask[y*32+x])m|=UINT32_C(1)<<x;memcpy(rg.cross_rows+y,&m,4);}
}
int glr_present(int sx,int sy,int nw,int nh,int tw,int th,int disabled,int dw,int dh){glr_depth_boundary();
 if(!rg.px||tw<=0||th<=0||dw<=0||dh<=0)return 0;if(!rg_flush()){rg_failed();return 0;}
 int w=dw,h=dh;if((int64_t)w*3>(int64_t)h*4)w=h*4/3;else h=w*3/4;if(w<=0||h<=0)return 0;
 RGState s;rg_state_begin(&s);rgBindFramebuffer(0x8d40,0);rgViewport(0,0,dw,dh);rgClearColor(0,0,0,1);rgClear(0x4000);int x=(dw-w)/2,y=(dh-h)/2;rgViewport(x,y,w,h);rg_bind();glUseProgram(rg.display);int q[14]={sx*rg.sx,sy*rg.sy,nw*rg.sx,nh*rg.sy,rg.w,rg.h,tw,th,x,y,w,h,disabled,!!rg.rgb};rg_uniform(rg.display,RGU_Q,14,q);
 int cross[8]={0};if(rg.cross_on){int size=rg.cross_values[4],rw=(int)(((int64_t)32*th*size+12000)/24000),rh=(int)(((int64_t)24*th*size+12000)/24000);if(rw<1)rw=1;if(rh<1)rh=1;cross[0]=tw/2-(15*rw+31)/32;cross[1]=th/2-(12*rh+23)/24;cross[2]=rw;cross[3]=rh;for(int i=0;i<3;i++)cross[4+i]=rg.cross_values[i];cross[7]=100-rg.cross_values[3];rg_uniform(rg.display,RGU_CROSS_ROWS,24,rg.cross_rows);}rg_uniform(rg.display,RGU_CROSS_CFG,8,cross);rgDrawArrays(4,0,3);rg_unbind();rg_state_end(&s);if(!clean_errors())return 0;rg.frames++;return 1;
}

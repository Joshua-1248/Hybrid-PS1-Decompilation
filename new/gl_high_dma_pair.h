#ifndef HYBRID_GL_HIGH_DMA_PAIR_H
#define HYBRID_GL_HIGH_DMA_PAIR_H
/* R56: pair consecutive standalone GP0 triangles inside synchronous DMA2.
 * No native or enhanced writes are deferred beyond a DMA call. A complete
 * original environment is retained for ordered fallback and oracle draws.
 * Destination-dependent and seam-recovery geometry remain excluded. */
static struct {
 int pending;
 H *owner;
 Mode mode;
 Vtx v[3];
 HighJob job;
 GLHighPrimitive gl;
 uint32_t env[6];
} high_dma_pair;
static void high_dma_pair_flush_legacy(H*h){
 if(!high_dma_pair.pending||high_dma_pair.owner!=h)return;
 uint32_t env[6];memcpy(env,h->gpu_env,sizeof env);
 memcpy(h->gpu_env,high_dma_pair.env,sizeof env);
 high_dma_pair.pending=0;
 triangle(h,&high_dma_pair.mode,high_dma_pair.v[0],high_dma_pair.v[1],high_dma_pair.v[2]);
 memcpy(h->gpu_env,env,sizeof env);
}
static int high_dma_pair_queue_legacy(H*h,const Mode*m,Vtx*v){
 if(gl_dma.owner!=h||!high_active(h)||!glh_pair_enabled())return 0;
 if(!(glh_policy_active()&GLH_POLICY_DMA_PAIR))return 0;
 if(m->semi||(h->gpu_env[5]&2))return 0;
 for(int i=0;i<3;i++)for(int j=i+1;j<3;j++)
  if(abs(v[i].x-v[j].x)>=1024||abs(v[i].y-v[j].y)>=512)return 0;
 HighJob job;GLHighPrimitive g;int warp;
 if(!high_triangle_job(h,m,v[0],v[1],v[2],&job,&warp)||job.seam||!high_gl_prepare(&job,warp,&g))return 0;
 if(!high_dma_pair.pending){
  high_dma_pair.pending=1;high_dma_pair.owner=h;high_dma_pair.mode=*m;
  memcpy(high_dma_pair.v,v,sizeof high_dma_pair.v);high_dma_pair.job=job;high_dma_pair.gl=g;
  memcpy(high_dma_pair.env,h->gpu_env,sizeof high_dma_pair.env);return 1;
 }
 GLHighPrimitive pair[2]={high_dma_pair.gl,g};
 int result=glh_try_pair(h->vram,pair,high.px,high.rgb,high.w);
 if(!result){high_dma_pair_flush_legacy(h);return 0;}
 glh_note_dma_pair(result);
 uint32_t env[6];memcpy(env,h->gpu_env,sizeof env);
 if(result==2){
  memcpy(h->gpu_env,high_dma_pair.env,sizeof env);high_dispatch(&high_dma_pair.job);
  memcpy(h->gpu_env,env,sizeof env);high_dispatch(&job);
  glh_verify_pair(high.px,high.rgb,high.w);
 }
 high_dma_pair.pending=0;high.suppress=1;
 memcpy(h->gpu_env,high_dma_pair.env,sizeof env);
 native_triangle(h,&high_dma_pair.mode,high_dma_pair.v[0],high_dma_pair.v[1],high_dma_pair.v[2],NULL);
 memcpy(h->gpu_env,env,sizeof env);native_triangle(h,m,v[0],v[1],v[2],NULL);
 high.suppress=0;return 1;
}
/* R58: gather verified opaque GP0 jobs across an entire DMA run. Native
 * drawing is delayed only within the existing synchronous DMA scope. Every
 * read/write dependency is checked conservatively before admission. */
static struct {
 H*owner;unsigned count;GLHighRunAdmission admission;
 GLHighPrimitive jobs[GLH_RUN_MAX];
 struct {Mode mode;Vtx v[3];HighJob job;uint32_t env[6];} cpu[GLH_RUN_MAX];
} high_run;
/* Experimental R107: after enhanced pixels have been committed, reuse the
 * existing native GL backend to update the guest-visible 15-bit mirror.
 * Never use enhanced pixels as native samples: the two sample grids differ.
 * Only affine, non-recovered, non-True-Color runs qualify. CPU replay remains
 * ordered and suppresses writes to the already completed enhanced surface. */
static int high_run_native_gpu(H*h,unsigned n){
 const char*opt=getenv("HYBRID_GL_NATIVE_MIRROR");
 if(!opt||strcmp(opt,"1")||n<2||full_active(h)||!glp_available())return 0;
 GLPrimitive jobs[GLH_RUN_MAX]={0};uint32_t env[6];memcpy(env,h->gpu_env,sizeof env);
 int valid=1;gl_mirror_probe=1;
 for(unsigned i=0;i<n;i++){
  Vtx*v=high_run.cpu[i].v;Mode*m=&high_run.cpu[i].mode;int seam,warp,persp;
  crack_policy(m,crack_tag_count(v[0],v[1],v[2]),&seam,&warp,&persp);
  if(seam||warp||persp||m->near_recovered){valid=0;break;}
  memcpy(h->gpu_env,high_run.cpu[i].env,sizeof env);
  native_triangle(h,m,v[0],v[1],v[2],jobs+i);
  if(!glp_eligible(jobs+i)){valid=0;break;}
 }
 gl_mirror_probe=0;memcpy(h->gpu_env,env,sizeof env);
 if(!valid)return 0;
 /* First-use native shader keys must be compared against the CPU path.
  * Process every unverified key in original order. Once all remaining keys
  * are warm, submit the remainder as one transaction, or replay on failure. */
 unsigned i=0;high.suppress=1;
 while(i<n){
  unsigned count=n-i;
  if(count>=2&&glp_batch_ready(jobs+i,count)){
   int result=glp_try_batch(h->vram,jobs+i,count);
   if(result==1){if(raster_audit_enabled){raster_audit.native_mirror_gpu_batches++;raster_audit.native_mirror_gpu_triangles+=count;}break;}
   for(;i<n;i++){
    memcpy(h->gpu_env,high_run.cpu[i].env,sizeof env);Vtx*v=high_run.cpu[i].v;
    native_triangle(h,&high_run.cpu[i].mode,v[0],v[1],v[2],NULL);
   }
   if(result==2)glp_verify_batch(h->vram);
   break;
  }
  /* Only unverified jobs need a single first-use dispatch. If an already
   * verified job precedes a new key, use the CPU until a full suffix fits. */
  int result=0;
  if(!glp_batch_ready(jobs+i,1)&&glp_available())result=glp_try(h->vram,jobs+i);
  if(result==1){if(raster_audit_enabled)raster_audit.native_mirror_gpu_triangles++;}
  else{
   memcpy(h->gpu_env,high_run.cpu[i].env,sizeof env);Vtx*v=high_run.cpu[i].v;
   native_triangle(h,&high_run.cpu[i].mode,v[0],v[1],v[2],NULL);
   if(result==2)glp_verify(h->vram,jobs+i);
  }
  i++;
 }
 high.suppress=0;memcpy(h->gpu_env,env,sizeof env);return 1;
}
static void high_run_flush(H*h){
 if(high_run.owner!=h||!high_run.count)return;
 unsigned n=high_run.count;high_run.count=0;memset(&high_run.admission,0,sizeof high_run.admission);
 int result=n>=2?glh_try_run(h->vram,high_run.jobs,n,high.px,high.rgb,high.w):0;
 if(n==2&&result)glh_note_dma_pair(result);
 uint32_t env[6];memcpy(env,h->gpu_env,sizeof env);
 if(result==2){
  for(unsigned i=0;i<n;i++){memcpy(h->gpu_env,high_run.cpu[i].env,sizeof env);high_dispatch(&high_run.cpu[i].job);}
  glh_verify_pair(high.px,high.rgb,high.w);
 }
 if(result&&high_run_native_gpu(h,n))return;
 for(unsigned i=0;i<n;i++){
  memcpy(h->gpu_env,high_run.cpu[i].env,sizeof env);
  Vtx*v=high_run.cpu[i].v;Mode*m=&high_run.cpu[i].mode;
  if(result){high.suppress=1;native_triangle(h,m,v[0],v[1],v[2],NULL);high.suppress=0;}
  else triangle(h,m,v[0],v[1],v[2]);
 }
 memcpy(h->gpu_env,env,sizeof env);
}
static void high_dma_pair_flush(H*h){high_run_flush(h);high_dma_pair_flush_legacy(h);}
static int high_dma_pair_queue(H*h,const Mode*m,Vtx*v,int quad){
 if(glh_run_limit()==2)return !quad&&high_dma_pair_queue_legacy(h,m,v);
 if(gl_dma.owner!=h||!high_active(h)||!glh_pair_enabled()||!(glh_policy_active()&GLH_POLICY_DMA_PAIR)||m->semi||(h->gpu_env[5]&2))return 0;
 unsigned n=quad?2:1;HighJob job[2];GLHighPrimitive g[2];int warp;
 for(unsigned k=0;k<n;k++){
  for(int i=0;i<3;i++)for(int j=i+1;j<3;j++)if(abs(v[k+i].x-v[k+j].x)>=1024||abs(v[k+i].y-v[k+j].y)>=512)return 0;
  if(!high_triangle_job(h,m,v[k],v[k+1],v[k+2],job+k,&warp)||job[k].seam||!high_gl_prepare(job+k,warp,g+k))return 0;
 }
 if(high_run.count+n>glh_run_limit())high_run_flush(h);
 unsigned first=high_run.count;
 if(!glh_run_append(&high_run.admission,g,n,high.w,!!high.rgb)){
  high_run_flush(h);first=0;
  if(!glh_run_append(&high_run.admission,g,n,high.w,!!high.rgb))return 0;
 }
 memcpy(high_run.jobs+first,g,n*sizeof *g);
 high_run.owner=h;
 for(unsigned k=0;k<n;k++){
  unsigned i=first+k;high_run.cpu[i].mode=*m;high_run.cpu[i].job=job[k];memcpy(high_run.cpu[i].v,v+k,3*sizeof *v);memcpy(high_run.cpu[i].env,h->gpu_env,sizeof h->gpu_env);
 }
 high_run.count=first+n;return 1;
}
#endif

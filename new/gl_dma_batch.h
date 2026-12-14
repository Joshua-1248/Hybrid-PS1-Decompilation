#ifndef HYBRID_GL_DMA_BATCH_H
#define HYBRID_GL_DMA_BATCH_H
/* R36 host-only scope: synchronous RAM->GPU DMA2. The original guest cannot
 * observe VRAM between these GP0 packets. All CPU drawing/transfer commands,
 * first-use or unsupported polygons, and every DMA exit drain this queue.
 * Keep exact decoded CPU draw inputs for transactional failure replay. */
static struct {
 H *owner;
 GLPrimitive jobs[GLP_DMA_RUN_MAX];
 struct { Mode mode; Vtx a,b,c; uint32_t env[6]; } replay[GLP_DMA_RUN_MAX];
 unsigned count;
 size_t words;
} gl_dma;
static void gl_dma_flush(H*h){
 if(gl_dma.owner!=h||!gl_dma.count)return;
 unsigned count=gl_dma.count;
 int result=glp_try_dma_run(h->vram,gl_dma.jobs,count);
 if(result!=1){
  uint32_t env[6];memcpy(env,h->gpu_env,sizeof env);
  gl_dma_replay=1;
  for(unsigned i=0;i<count;i++){
   memcpy(h->gpu_env,gl_dma.replay[i].env,sizeof env);
   native_triangle(h,&gl_dma.replay[i].mode,gl_dma.replay[i].a,gl_dma.replay[i].b,gl_dma.replay[i].c,NULL);
  }
  gl_dma_replay=0;memcpy(h->gpu_env,env,sizeof env);
  if(result==2)glp_verify_batch(h->vram);
 }
 gl_dma.count=0;gl_dma.words=0;
}
static int gl_dma_queue(H*h,const Mode*m,const Vtx v[4],int quad,const GLPrimitive *jobs){
 unsigned count=quad?2:1;
 if(gl_dma.owner!=h||!glp_batch_ready(jobs,count))return 0;
 size_t words=0;for(unsigned i=0;i<count;i++)words+=(size_t)jobs[i].p[2]*jobs[i].p[3];
 unsigned limit=glp_dma_limit();
 /* Retain a bounded amount of queued work; long runs gather only final
  * regions so their intermediate pixel counts need not fit the output. */
 size_t budget=limit>GLP_BATCH_MAX?8u*(size_t)GLP_BATCH_WORDS:GLP_BATCH_WORDS;
 if(gl_dma.count+count>limit||gl_dma.words+words>budget)gl_dma_flush(h);
 /* Preserve small-run capacity: a few unusually large draws must use the
  * existing bounded submit path rather than forcing fallback at DMA exit. */
 if(gl_dma.count+count<=GLP_BATCH_MAX&&gl_dma.words+words>GLP_BATCH_WORDS)gl_dma_flush(h);
 if(!glp_batch_ready(jobs,count))return 0;
 for(unsigned i=0;i<count;i++){
  unsigned j=gl_dma.count++;
  gl_dma.jobs[j]=jobs[i];gl_dma.replay[j].mode=*m;
  gl_dma.replay[j].a=v[i?1:0];gl_dma.replay[j].b=v[i?2:1];gl_dma.replay[j].c=v[i?3:2];
  memcpy(gl_dma.replay[j].env,h->gpu_env,sizeof h->gpu_env);
 }
 gl_dma.words+=words;return 1;
}
#endif

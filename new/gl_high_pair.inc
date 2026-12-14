/* R106: bounded runs of independent enhanced triangles, one ordered readback.
 * CPU enhanced surface is authoritative after each DMA transfer. The two-job
 * public wrapper preserves the original standalone quad transaction. */
static uint64_t pair_batches,pair_checks,pair_reads, pair_dma_batches,pair_dma_checks;
void glh_dma_pair_stats(uint64_t*b,uint64_t*c){if(b)*b=pair_dma_batches;if(c)*c=pair_dma_checks;}
void glh_note_dma_pair(int result){if(result==1)pair_dma_batches++;else if(result==2)pair_dma_checks++;}
static unsigned pair_verified;
static unsigned run_limit=2;
static unsigned char run_verified[GLH_RUN_MAX+1][2][8];
static unsigned run_pending_count,run_pending_layout,run_pending_color,run_pending_classes;
/* Separate first-use gate for mixed corrected batches. The old affine
 * gate never authorizes a corrected shader or a mixed-grid layout. */
static unsigned char corrected_verified[GLH_RUN_MAX+1][2][8][16];
static int corrected_enabled,resident_enabled,run_pending_resident;
static unsigned char overlay_verified[GLH_RUN_MAX+1][2][8][16];
static uint64_t overlay_batches,overlay_triangles,overlay_saved,overlay_checks;
void glh_overlay_stats(uint64_t*b,uint64_t*t,uint64_t*s,uint64_t*c){if(b)*b=overlay_batches;if(t)*t=overlay_triangles;if(s)*s=overlay_saved;if(c)*c=overlay_checks;}
/* Validate the entire downloaded overlay before committing any pixel. */
static int overlay_valid(const uint32_t*o,size_t pixels,int color){
 for(size_t i=0;i<pixels;i++,o+=color?2:1){if(o[0]&&(o[0]<65536u||o[0]>131071u))return 0;if(color&&o[1]>0xffffffu)return 0;}
 return 1;
}
static void overlay_commit(const uint32_t*o,const int*r,uint16_t*surface,uint32_t*rgb,int stride){
 for(int y=0;y<r[3];y++){size_t pos=(size_t)(r[1]+y)*stride+r[0];
  for(int x=0;x<r[2];x++,o+=rgb?2:1)if(o[0]){surface[pos+x]=(uint16_t)o[0];if(rgb)rgb[pos+x]=o[1];}
 }
}
static uint64_t corrected_batches,corrected_triangles,corrected_checks,corrected_ambiguous;
void glh_corrected_stats(uint64_t*b,uint64_t*t,uint64_t*c,uint64_t*a){if(b)*b=corrected_batches;if(t)*t=corrected_triangles;if(c)*c=corrected_checks;if(a)*a=corrected_ambiguous;}
static int high_run_correction_ok(const int32_t*p){
 if(!p[39]&&!p[49])return 1;
 if(!corrected_enabled)return 0;
 if(p[39]&&(!high_persp_program||high_persp_base_location<0||high_persp_plan_base_location<0))return 0;
 if(p[49]&&(p[39]?high_persp_grid_location:high_grid_location)<0)return 0;
 return 1;
}
static uint64_t run_batches,run_triangles,run_checks,run_reads,run_admission_checks,run_admission_avoided;
void glh_run_admission_stats(uint64_t*c,uint64_t*a){if(c)*c=run_admission_checks;if(a)*a=run_admission_avoided;}
unsigned glh_run_limit(void){return run_limit;}
void glh_run_stats(uint64_t*b,uint64_t*t,uint64_t*c,uint64_t*r){if(b)*b=run_batches;if(t)*t=run_triangles;if(c)*c=run_checks;if(r)*r=run_reads;}
enum { PAIR_PLAN_WORDS=3*4096+HIGH_SCHEDULE_MAX };
static int32_t pair_plans[GLH_RUN_MAX][PAIR_PLAN_WORDS],pair_combined[GLH_RUN_MAX*PAIR_PLAN_WORDS];
static uint64_t pair_scheduled,pair_groups_saved;
void glh_pair_schedule_stats(uint64_t*d,uint64_t*s){if(d)*d=pair_scheduled;if(s)*s=pair_groups_saved;}
static uint16_t*pair_expected;
static uint32_t*pair_expected_rgb;
static int pair_x,pair_y,pair_w,pair_h;
static unsigned pair_bit;
static void high_pair_stop(void){
 free(pair_expected);free(pair_expected_rgb);pair_expected=NULL;pair_expected_rgb=NULL;
 pair_verified=0;memset(run_verified,0,sizeof run_verified);run_pending_count=0;memset(corrected_verified,0,sizeof corrected_verified);corrected_batches=corrected_triangles=corrected_checks=corrected_ambiguous=0;corrected_enabled=0;memset(overlay_verified,0,sizeof overlay_verified);resident_enabled=run_pending_resident=0;overlay_batches=overlay_triangles=overlay_saved=overlay_checks=0;
 run_batches=run_triangles=run_checks=run_reads=run_admission_checks=run_admission_avoided=0;run_limit=2;pair_dma_batches=pair_dma_checks=0;pair_batches=pair_checks=pair_reads=pair_scheduled=pair_groups_saved=0;
}
/* Read once after context setup, 2 restores R57, 16 is the new default. */
static void high_run_policy_start(void){
 const char*s=getenv("HYBRID_GL_HIGH_RUN");run_limit=s&&!strcmp(s,"2")?2:GLH_RUN_MAX;corrected_enabled=glh_policy_value("HYBRID_GL_CORRECTED_BATCH",1);resident_enabled=glh_policy_value("HYBRID_GL_HIGH_RESIDENT",1);
}
int glh_pair_enabled(void){return (high_policy&GLH_POLICY_QUAD)&&glp_available()&&!high_disabled;}
void glh_pair_stats(uint64_t*b,uint64_t*c,uint64_t*r){if(b)*b=pair_batches;if(c)*c=pair_checks;if(r)*r=pair_reads;}
/* R59: incrementally admit new jobs. The accumulated union is valid only
 * for this synchronous DMA run. The final submission still independently
 * validates every primitive and full texture/destination dependency. */
int glh_run_append(GLHighRunAdmission *state,const GLHighPrimitive *jobs,unsigned count,int stride,int color){
 if(!count||state->count>GLH_RUN_MAX||count>GLH_RUN_MAX-state->count||!glh_pair_enabled())return 0;
 GLHighRunAdmission next=*state;int group=color?2:3,lanes=color?3:2;
 run_admission_avoided+=state->count;
 for(unsigned k=0;k<count;k++){
  run_admission_checks++;
  const int32_t*p=jobs[k].p;
  if(!high_eligible(p,stride,color?(const uint32_t*)jobs:NULL)||!high_run_correction_ok(p)||high_dependent(p)||!high_verified[high_key(p)])return 0;
  if(p[10]&GLP_TEXTURED)next.deps|=glh_texture_bands(p,0);
  next.dest|=band_mask(p[1]/p[35],(p[1]+p[3]-1)/p[35]-p[1]/p[35]+1);
  next.words+=(size_t)((p[2]+group-1)/group)*p[3]*lanes;
  if(next.words>4u*GLH_MAX_PIXELS)return 0;
 }
 if(next.deps&next.dest)return 0;
 next.count+=count;*state=next;return 1;
}
int glh_try_run(const uint16_t*vram,const GLHighPrimitive *jobs,unsigned count,uint16_t*surface,uint32_t*rgb,int stride){
 if(count<2||count>GLH_RUN_MAX)return 0;
 /* R55: eligible pairs take precedence over single-triangle replay.
  * Replay remains available on the ordinary path when a pair is rejected. */
 if(!glh_pair_enabled()||!live()||!high_program||high_base_location<0||high_plan_base_location<0||pending||high_pending||pair_expected||!storage_ready||!clean_errors())return 0;
 const int group=rgb?2:3,words=rgb?3:2;
 int groups[GLH_RUN_MAX],dispatch[GLH_RUN_MAX],compact[GLH_RUN_MAX]={0};size_t counts[GLH_RUN_MAX],full[GLH_RUN_MAX],scheduled[GLH_RUN_MAX]={0},rect[GLH_RUN_MAX],offsets[GLH_RUN_MAX];uint32_t needed=0,full_deps=0,dest=0;unsigned classes=0;
 for(unsigned k=0;k<count;k++){
  const int32_t*p=jobs[k].p;
  if(!high_eligible(p,stride,rgb)||!high_run_correction_ok(p)||high_dependent(p)||!high_verified[high_key(p)])return 0;
  classes|=1u<<(p[39]+2*!!p[49]);
  if(p[10]&GLP_TEXTURED){full_deps|=glh_texture_bands(p,0);needed|=glh_texture_bands(p,high_narrow_dependencies);}
  dest|=band_mask(p[1]/p[35],(p[1]+p[3]-1)/p[35]-p[1]/p[35]+1);
  groups[k]=dispatch[k]=(p[2]+group-1)/group;counts[k]=full[k]=(size_t)groups[k]*p[3]*words;
  if(high_compact_enabled&&(high_compact_verified&high_compact_bit(p,rgb))){
   int widest=0;size_t n=glh_plan_spans_grid(p,group,words,pair_plans[k],&widest,p[49]);
   if(n&&n+(size_t)p[3]*3<counts[k]*9/10){compact[k]=1;counts[k]=n;dispatch[k]=widest;}
  }
  rect[k]=((size_t)dispatch[k]+7)/8*((p[3]+7)/8);
  if(compact[k]&&high_schedule_enabled){
   size_t candidate=glh_schedule_rows(pair_plans[k],p[3],group,pair_plans[k]+3*p[3],HIGH_SCHEDULE_MAX);
   if(candidate&&candidate<=65535&&candidate*5<=rect[k]*4){scheduled[k]=candidate;compact[k]=2;}
  }
 }
 if(full_deps&dest)return 0; /* native draw one must not alter either texture */
 size_t n=0;unsigned layout=0;for(unsigned k=0;k<count;k++){offsets[k]=n;n+=counts[k];layout|=1u<<compact[k];}if(n>4u*GLH_MAX_PIXELS)return 0;
 /* Independent whole-rectangle gate for all 18 color/layout combinations. */
 unsigned bit=1u<<((rgb?1:0)+2*compact[0]+6*compact[1]);
 int corrected=classes!=1;
 const int32_t*a=jobs[0].p;int region[4]={a[0],a[1],0,0},right=a[0]+a[2],bottom=a[1]+a[3];
 for(unsigned k=1;k<count;k++){const int32_t*b=jobs[k].p;if(b[0]<region[0])region[0]=b[0];if(b[1]<region[1])region[1]=b[1];if(b[0]+b[2]>right)right=b[0]+b[2];if(b[1]+b[3]>bottom)bottom=b[1]+b[3];}
 region[2]=right-region[0];region[3]=bottom-region[1];
 size_t pixels=(size_t)region[2]*region[3],overlay_words=pixels*(rgb?2:1)+1,packed_words=n;
 /* Use the overlay only when the final region is substantially smaller than
  * all intermediate packed outputs. Preserve the disjoint-output path. */
 int resident=resident_enabled&&glClearBufferSubData&&count>=4&&pixels<=GLH_MAX_PIXELS&&overlay_words*5<n*3&&high_resident_location>=0&&(!(classes&10u)||high_persp_resident_location>=0);
 if(resident)n=overlay_words;
 int verify=resident?!overlay_verified[count][!!rgb][layout][classes]:corrected?!corrected_verified[count][!!rgb][layout][classes]:(count==2?!(pair_verified&bit):!run_verified[count][!!rgb][layout]);
 if(verify){
  pair_x=region[0];pair_y=region[1];pair_w=region[2];pair_h=region[3];
  if((size_t)pair_w*pair_h>2u*GLH_MAX_PIXELS)return 0;
  pair_expected=malloc((size_t)pair_w*pair_h*sizeof *pair_expected);
  if(rgb)pair_expected_rgb=malloc((size_t)pair_w*pair_h*sizeof *pair_expected_rgb);
  if(!pair_expected||(rgb&&!pair_expected_rgb))goto fail_alloc;
  for(int y=0;y<pair_h;y++){size_t pos=(size_t)(y+pair_y)*stride+pair_x;memcpy(pair_expected+(size_t)y*pair_w,surface+pos,(size_t)pair_w*2);if(rgb)memcpy(pair_expected_rgb+(size_t)y*pair_w,rgb+pos,(size_t)pair_w*4);}
 }
 int prev=0,bind=0,slots[4]={0};glGetIntegerv(CURRENT_PROGRAM,&prev);glGetIntegerv(SSBO_BINDING,&bind);
 for(unsigned i=0;i<4;i++)glGetIntegeri_v(SSBO_BINDING,i,&slots[i]);
 if(slots[0]||slots[1]||slots[2]||slots[3]||!clean_errors())goto fail_alloc;
 if(n>high_capacity){uint32_t*t=realloc(high_output,n*sizeof *t);if(!t)goto fail_alloc;high_output=t;high_capacity=n;glBindBuffer(SSBO,high_buffer);glBufferData(SSBO,n*sizeof *t,NULL,STREAM_READ);}
 if(resident){uint32_t clear=0;glBindBuffer(SSBO,high_buffer);glClearBufferSubData(SSBO,0x8236,0,n*sizeof *high_output,0x8d94,0x1405,&clear);glMemoryBarrier(BUFFER_UPDATE_BARRIER|SHADER_STORAGE_BARRIER);}
 glBindBuffer(SSBO,buffers[0]);if(needed)sync_input(vram,needed);
 /* Both row plans occupy disjoint ranges in a single immutable buffer.
  * No intermediate upload or barrier is required: input is read-only and
  * packed dispatches write disjoint output word ranges. The overlay
  * path instead orders writes to the same final pixel region. */
 int plan_offsets[GLH_RUN_MAX]={0},plan_count=0;
 for(unsigned k=0;k<count;k++)if(compact[k]){int size=jobs[k].p[3]*3+(int)scheduled[k];plan_offsets[k]=plan_count;memcpy(pair_combined+plan_count,pair_plans[k],(size_t)size*sizeof(int32_t));plan_count+=size;}
 if(plan_count){glBindBuffer(SSBO,high_plan_buffer);high_upload(&high_plan_cache,pair_combined,(size_t)plan_count*sizeof(int32_t),1);}
 glBindBufferBase(SSBO,0,buffers[0]);glBindBufferBase(SSBO,1,high_buffer);glBindBufferBase(SSBO,2,high_plan_buffer);glBindBufferBase(SSBO,3,high_dest_buffer);
 int zero=0,off_region[4]={0};
 for(unsigned k=0;k<count;k++){
  const int32_t*p=jobs[k].p;int base=(int)offsets[k];
  glUseProgram(p[39]?high_persp_program:high_program);
  glUniform1iv(p[39]?high_persp_base_location:high_base_location,1,&base);
  int region_location=p[39]?high_persp_resident_location:high_resident_location;
  if(region_location>=0)glUniform1iv(region_location,4,resident?region:off_region);
  glUniform1iv(p[39]?high_persp_plan_base_location:high_plan_base_location,1,plan_offsets+k);
  glUniform1iv(p[39]?high_persp_location:high_location,p[39]?49:39,p);
  glUniform1iv(p[39]?high_persp_compact_location:high_compact_location,1,compact+k);
  int grid_location=p[39]?high_persp_grid_location:high_grid_location;
  if(grid_location>=0)glUniform1iv(grid_location,1,p+49);
  if(scheduled[k]){glDispatchCompute((unsigned)scheduled[k],1,1);pair_scheduled++;pair_groups_saved+=rect[k]-scheduled[k];high_schedule_draws++;high_schedule_saved+=rect[k]-scheduled[k];}
  else glDispatchCompute(((unsigned)dispatch[k]+7)/8,((unsigned)p[3]+7)/8,1);
  high_schedule_total+=rect[k];
  if(resident)glMemoryBarrier(SHADER_STORAGE_BARRIER);
 }
 glMemoryBarrier(BUFFER_UPDATE_BARRIER|SHADER_STORAGE_BARRIER);
 glBindBuffer(SSBO,high_buffer);glp_readback(SSBO,0,n*sizeof *high_output,high_output);high_bytes+=n*sizeof *high_output;if(count==2)pair_reads++;else run_reads++;
 /* Restore both programs' offsets for the standalone draw path. */
 glUseProgram(high_program);glUniform1iv(high_base_location,1,&zero);glUniform1iv(high_plan_base_location,1,&zero);if(high_resident_location>=0)glUniform1iv(high_resident_location,4,off_region);
 if(classes&10u){glUseProgram(high_persp_program);glUniform1iv(high_persp_base_location,1,&zero);glUniform1iv(high_persp_plan_base_location,1,&zero);if(high_persp_resident_location>=0)glUniform1iv(high_persp_resident_location,4,off_region);}
 glUseProgram((unsigned)prev);for(unsigned i=0;i<4;i++)glBindBufferBase(SSBO,i,0);glBindBuffer(SSBO,(unsigned)bind);
 if(!clean_errors()){high_disabled=disabled=1;high_failures++;goto fail_alloc;}
 unsigned ambiguous=0;
 if(resident){unsigned flags=high_output[n-1];if(flags>1||((flags&1)&&!(classes&10u))||!overlay_valid(high_output,pixels,!!rgb)){high_disabled=1;high_failures++;goto fail_alloc;}ambiguous=flags;}
 else for(unsigned k=0;k<count;k++){unsigned flags=glh_validate_words(high_output+offsets[k],counts[k],!!rgb);
  if((flags&2)||((flags&1)&&!jobs[k].p[39])){high_disabled=1;high_failures++;goto fail_alloc;}
  ambiguous|=flags&1;
 }
 /* An ambiguous perspective lane invalidates the whole transaction, not
  * the driver. No partial writes; caller replays the original order. */
 if(ambiguous){corrected_ambiguous++;high_persp_ambiguous++;goto fail_alloc;}
 if(resident){
  if(verify){int local[4]={0,0,region[2],region[3]};overlay_commit(high_output,local,pair_expected,pair_expected_rgb,pair_w);}
  else{overlay_commit(high_output,region,surface,rgb,stride);overlay_batches++;overlay_triangles+=count;overlay_saved+=(packed_words-n)*sizeof *high_output;high_draws+=count;for(unsigned k=0;k<count;k++)if(jobs[k].p[39])high_persp_draws++;}
 }else for(unsigned k=0;k<count;k++){
  int32_t p[50];memcpy(p,jobs[k].p,sizeof p);
  const int32_t*plan=compact[k]?pair_plans[k]:NULL;
  const uint32_t*o=high_output+offsets[k];
  if(verify){p[0]-=pair_x;p[1]-=pair_y;high_commit(p,pair_expected,pair_expected_rgb,pair_w,plan,groups[k],o);}
  else{high_commit(p,surface,rgb,stride,plan,groups[k],o);if(compact[k]){high_compact_draws++;high_saved_bytes+=(full[k]-counts[k])*sizeof *o;}high_draws++;if(p[39])high_persp_draws++;}
 }
 if(verify){pair_bit=bit;run_pending_count=count;run_pending_layout=layout;run_pending_color=!!rgb;run_pending_classes=classes;run_pending_resident=resident;return 2;}
 if(corrected){corrected_batches++;corrected_triangles+=count;}
 if(count==2)pair_batches++;else{run_batches++;run_triangles+=count;}return 1;
fail_alloc:
 free(pair_expected);free(pair_expected_rgb);pair_expected=NULL;pair_expected_rgb=NULL;return 0;
}
int glh_try_pair(const uint16_t*vram,const GLHighPrimitive jobs[2],uint16_t*surface,uint32_t*rgb,int stride){return glh_try_run(vram,jobs,2,surface,rgb,stride);}
void glh_verify_pair(const uint16_t*surface,const uint32_t*rgb,int stride){
 if(!pair_expected)return;
 int ok=1;for(int y=0;y<pair_h&&ok;y++){size_t pos=(size_t)(pair_y+y)*stride+pair_x,src=(size_t)y*pair_w;
  if(memcmp(surface+pos,pair_expected+src,(size_t)pair_w*2)||(rgb&&memcmp(rgb+pos,pair_expected_rgb+src,(size_t)pair_w*4)))ok=0;}
 if(run_pending_count==2)pair_checks++;else run_checks++;
 if(run_pending_resident){overlay_checks++;if(ok)overlay_verified[run_pending_count][run_pending_color][run_pending_layout][run_pending_classes]=1;}
 if(run_pending_classes!=1){corrected_checks++;if(ok&&!run_pending_resident)corrected_verified[run_pending_count][run_pending_color][run_pending_layout][run_pending_classes]=1;}
 else if(ok&&!run_pending_resident){if(run_pending_count==2)pair_verified|=pair_bit;else run_verified[run_pending_count][run_pending_color][run_pending_layout]=1;}
 run_pending_count=0;if(!ok){high_disabled=1;high_failures++;fprintf(stderr,"OpenGL enhanced quad parity mismatch; CPU result retained.\n");}
 free(pair_expected);free(pair_expected_rgb);pair_expected=NULL;pair_expected_rgb=NULL;
}

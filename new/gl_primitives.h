#ifndef HYBRID_GL_PRIMITIVES_H
#define HYBRID_GL_PRIMITIVES_H
#include <stdint.h>
#include <stddef.h>
#include "gl_high_policy.h"
/* Requested compute options for the current context, not proof of commits. */
unsigned glh_policy_active(void);
enum { GLP_TEXTURED=1,GLP_RAW=2,GLP_SEMI=4,GLP_GOURAUD=8,GLP_DITHER=16 };
typedef struct { int32_t p[34]; } GLPrimitive;
typedef void *(*GLPResolve)(const char *);
typedef void *(*GLPContext)(void);
int glp_start(GLPResolve resolve, GLPContext current);
void glp_stop(void);
int glp_available(void);
/* 0 CPU fallback, 1 committed, 2 CPU oracle required. */
int glp_try(uint16_t *vram,const GLPrimitive *p);
#define GLP_BATCH_MAX 16
#define GLP_DMA_RUN_MAX 128
/* Native DMA only: final-region gather instead of intermediate readbacks. */
unsigned glp_dma_limit(void);
int glp_try_dma_run(uint16_t *vram,const GLPrimitive *jobs,unsigned count);
void glp_resident_stats(uint64_t *runs,uint64_t *triangles,uint64_t *bytes);
#define GLP_PLAN_INTS 80
enum { GLP_BATCH_WORDS=2*1024*512 };
/* Verified-only transaction; all dependencies synchronized before dispatch. */
int glp_batch_ready(const GLPrimitive *jobs,unsigned count);
int glp_try_batch(uint16_t *vram,const GLPrimitive *jobs,unsigned count);
int glp_try_pair(uint16_t *vram,const GLPrimitive jobs[2]);
void glp_gather_stats(uint64_t *batches,uint64_t *bytes,uint64_t *checks);
void glp_verify_batch(const uint16_t *vram);
void glp_batch_stats(uint64_t *batches,uint64_t *reads);
void glp_verify(const uint16_t *vram,const GLPrimitive *p);
int glp_eligible(const GLPrimitive *p);
void glp_stats(uint64_t *gpu,uint64_t *checks,uint64_t *failures);
/* Byte counts include attempted transfers; hits count unchanged required bands. */
void glp_transfer_stats(uint64_t *uploaded,uint64_t *calls,uint64_t *readback,uint64_t *hits);
/* R42 bounded affine or tagged perspective enhanced compute. Native VRAM is read-only. */
typedef struct { int32_t p[50]; } GLHighPrimitive;
enum { GLH_COLOR=32, GLH_FRACTIONAL_UV=64, GLH_MAX_PIXELS=2*1024*1024 };
int glh_try(const uint16_t *vram,const GLHighPrimitive *job,uint16_t *surface,uint32_t *rgb,int stride);
int glh_pair_enabled(void);
#define GLH_RUN_MAX 16
/* Bounded ordered enhanced DMA transaction. */
unsigned glh_run_limit(void);
typedef struct {uint32_t deps,dest;size_t words;unsigned count;} GLHighRunAdmission;
int glh_run_append(GLHighRunAdmission *state,const GLHighPrimitive *jobs,unsigned count,int stride,int color);
void glh_run_admission_stats(uint64_t*checks,uint64_t*avoided);
int glh_try_run(const uint16_t*vram,const GLHighPrimitive *jobs,unsigned count,uint16_t*surface,uint32_t*rgb,int stride);
void glh_overlay_stats(uint64_t*b,uint64_t*t,uint64_t*s,uint64_t*c);
void glh_corrected_stats(uint64_t*b,uint64_t*t,uint64_t*c,uint64_t*a);
void glh_run_stats(uint64_t*batches,uint64_t*triangles,uint64_t*checks,uint64_t*reads);
/* Host-observed blocking readback time; includes GPU work queued ahead of it. */
void glp_timing_enable(int enabled);
void glp_readback_timing(uint64_t*calls,double*seconds);
int glh_try_pair(const uint16_t*vram,const GLHighPrimitive jobs[2],uint16_t*surface,uint32_t*rgb,int stride);
void glh_verify_pair(const uint16_t*surface,const uint32_t*rgb,int stride);
void glh_pair_schedule_stats(uint64_t*draws,uint64_t*saved);
void glh_dma_pair_stats(uint64_t*b,uint64_t*c);
void glh_note_dma_pair(int result);
void glh_pair_stats(uint64_t*batches,uint64_t*checks,uint64_t*reads);
void glh_verify(const GLHighPrimitive *job,const uint16_t *surface,const uint32_t *rgb,int stride);
void glh_span_stats(uint64_t *draws,uint64_t *saved_bytes,uint64_t *checks);
void glh_upload_stats(uint64_t *dest_saved,uint64_t *plan_saved,uint64_t *dest_hits,uint64_t *plan_hits);
void glh_dest_stats(uint64_t *draws,uint64_t *upload_bytes,uint64_t *checks);
void glh_persp_stats(uint64_t *draws,uint64_t *checks,uint64_t *ambiguous);
void glh_schedule_stats(uint64_t*draws,uint64_t*saved,uint64_t*baseline);
void glh_replay_stats(uint64_t *hits,uint64_t *bytes,uint64_t *stores,uint64_t *misses);
void glh_dependency_stats(uint64_t *bands_omitted,uint64_t *draws);
void glh_stats(uint64_t *draws,uint64_t *checks,uint64_t *failures,uint64_t *bytes);
#endif

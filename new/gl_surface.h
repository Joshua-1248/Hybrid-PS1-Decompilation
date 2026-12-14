#ifndef HYBRID_GL_SURFACE_H
#define HYBRID_GL_SURFACE_H
#include "gl_primitives.h"
#include "crosshair.h"
/* GPU-authoritative enhanced surface. The native guest VRAM is still CPU
 * authoritative. Explicit CPU access synchronizes only dirty row bands. */
void glr_enable(int on);
int glr_begin(uint16_t *px,uint32_t *rgb,int sx,int sy);
int glr_active(void);
void glr_dma_begin(void);
void glr_dma_end(void);
void glr_native_write(int x0,int y0,int x1,int y1);
void glr_native_invalidate(void);
void glr_texture_scope_stats(uint64_t *compared,uint64_t *skipped,uint64_t *invalidations);
void glr_rect_stats(uint64_t *dispatches,uint64_t *triangles);
void glr_submission_stats(uint64_t *barriers,uint64_t *saved,uint64_t *uniforms,uint64_t *uniforms_saved);
void glr_tile_plan_stats(uint64_t *hits,uint64_t *misses);
void glr_scope_stats(uint64_t *draws,uint64_t *runs,uint64_t *switches);
void glr_discard(void);
void glr_snapshot_reset(void);
int glr_sync_cpu(void);
void glr_cpu_write(int y,int height);
void glr_depth_boundary(void);
int glr_depth_draw(const uint16_t*,const GLHighPrimitive*,const int64_t[3],int,int);
uint64_t glr_depth_draws(void);
void glr_depth_batch_stats(uint64_t*,uint64_t*);
void glr_depth_cache_stats(uint64_t*,uint64_t*);
int glr_draw(const uint16_t *vram,const GLHighPrimitive *job,const int64_t bias[3],int seam,int rejected);
int glr_pixel(unsigned index,uint16_t p,uint32_t rgb,int semi,unsigned mode,unsigned mask);
int glr_fill(unsigned x,unsigned y,unsigned w,unsigned h,uint16_t p,uint32_t rgb);
int glr_copy(unsigned sx,unsigned sy,unsigned dx,unsigned dy,unsigned w,unsigned h,unsigned mask);
/* R113 experimental native DMA mirror. CPU buffers remain unchanged until
 * a complete run has been downloaded and validated. */
int glr_pair_candidate(const GLHighPrimitive*,int,int);
int glr_native_pair_draw(const uint16_t*,const uint32_t*,const GLHighPrimitive*,const int64_t[3],int,int,const int32_t[11],const GLHighPrimitive*,const int64_t[3],int,int);
uint64_t glr_native_paired(void);
void glr_pair_batch_stats(uint64_t*batches,uint64_t*triangles);
uint64_t glr_pair_batch_tiles(void);
uint64_t glr_pair_cached_batches(void);
void glr_pair_batch_enable(int on);
int glr_pair_faulted(void);
void glr_native_upload_stats(uint64_t*,uint64_t*);
int glr_native_run_draw(const uint16_t *vram,const uint32_t *rgb,const GLHighPrimitive *job,const int64_t bias[3],int seam,int rejected,const int32_t fixed_attr[11]);
int glr_native_run_blit(const uint16_t *vram,const uint32_t *rgb,const int32_t *p);
uint64_t glr_native_run_blits(void);
int glr_native_run_finish(uint16_t *vram,uint32_t *rgb);
void glr_native_run_cancel(void);
void glr_native_run_drop(void);
void glr_native_run_stats(uint64_t *triangles,uint64_t *runs,uint64_t *bytes,uint64_t *replays);
void glr_crosshair(const CrosshairSettings *settings,const CrosshairSprite *sprite,int live);
int glr_present(int sx,int sy,int nw,int nh,int tw,int th,int disabled,int dw,int dh);
void glr_batch_stats(uint64_t *batches,uint64_t *triangles,uint64_t *tiles,uint64_t *texture_breaks);
void glr_stats(uint64_t *triangles,uint64_t *raster,uint64_t *blocks,uint64_t *downloads,uint64_t *bytes,uint64_t *frames);
#endif

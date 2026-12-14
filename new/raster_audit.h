#ifndef HYBRID_RASTER_AUDIT_H
#define HYBRID_RASTER_AUDIT_H
#include <stdint.h>
/* Optional host-only counts, no changes to H or saved-state layout.
 * Bounding-box pixels count candidate work, not pixels actually written. */
typedef struct {
 uint64_t native_loops,native_box_pixels,precise_loops,precise_box_pixels;
 uint64_t enhanced_loops,enhanced_box_pixels,enhanced_mirror_loops;
 uint64_t native_mirror_gpu_batches,native_mirror_gpu_triangles;
} RasterAudit;
void gpu_raster_audit_start(int enable);
RasterAudit gpu_raster_audit_get(void);
#endif

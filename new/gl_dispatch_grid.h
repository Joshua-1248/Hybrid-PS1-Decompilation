#ifndef HYBRID_GL_DISPATCH_GRID_H
#define HYBRID_GL_DISPATCH_GRID_H
/* R150: compact a linear compute workload into a rectangular launch.
 * Keep the existing maximum row width and the same row-major group IDs.
 * With the minimum necessary row count, there are fewer than rows unused
 * groups. Division avoids overflow even when count is UINT_MAX. Callers
 * provide nonzero count and width; GL limits are respected by their bounds. */
static inline void gl_dispatch_grid(unsigned count,unsigned max_x,unsigned *x,unsigned *y){
    unsigned rows=1+(count-1)/max_x;
    *x=1+(count-1)/rows;
    *y=rows;
}
#endif

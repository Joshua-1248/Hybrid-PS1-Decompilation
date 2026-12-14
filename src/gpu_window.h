#ifndef HYBRID_GPU_WINDOW_H
#define HYBRID_GPU_WINDOW_H
#include "runtime.h"
void gpu_native_sync(H*); /* explicit CPU VRAM access boundary */
void gpu_native_crosshair_sync(H*,const uint8_t*);
void gpu_color_prepare(H*h);
void gpu_color_release(H*h);
void gpu_window_prepare(H*h,int w,int ht);
int gpu_window_present(H*h,int dw,int dh);
int gpu_window_frame(H*h,uint32_t*out,int*w,int*ht);
void gpu_snapshot_reset(H*);
void gpu_window_release(H*h);
#endif

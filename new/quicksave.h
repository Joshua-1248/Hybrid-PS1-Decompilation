#ifndef HYBRID_QUICKSAVE_H
#define HYBRID_QUICKSAVE_H
#include "runtime.h"
/* A revision-specific, local snapshot. No live host pointers are serialized. */
typedef struct {
 unsigned mode; /* 0 write, 1 preflight, 2 commit */
 unsigned char *data; size_t size,pos,cap;
 int ok, reuse_cd;
 void *cd_stage,*high_stage,*rgb_stage,*color_stage;
} QS;
const void *qs_block(QS *,const void *,size_t);
int qs_field(QS *,void *,size_t);
int qs_audio(QS *,H *); int qs_bios(QS *,H *); int qs_libc(QS *,H *);
int qs_pad(QS *,H *); int qs_runtime(QS *,H *); int qs_gpu(QS *,H *);
int qs_cd(QS *,H *); void qs_cd_cleanup(QS *);
int quicksave_write(H *,const char *,char *,size_t);
int quicksave_load(H *,const char *,char *,size_t);
#endif

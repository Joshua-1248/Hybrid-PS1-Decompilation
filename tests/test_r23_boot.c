#include "runtime.h"
#include "pc_options.h"
#include "gpu_window.h"
#include <assert.h>
#include <inttypes.h>
#include <stdlib.h>
extern void bios_set_root(const char*);
int main(int argc,char **argv){if(argc!=3)return 2;H*h=calloc(1,sizeof *h);assert(h);cdrom_set_root(argv[2]);bios_set_root(argv[2]);assert(load_exe(h,argv[1]));h->timing_active=1;h->limit=UINT64_MAX;pc_options=PC_WINDOW_3D|PC_NO_WARP|PC_NO_AFFINE|PC_MODERN|PC_NO_TARGET_LOCK;gpu_window_prepare(h,640,480);h->yield_at=100000000;execute(h,1);printf("Enhanced startup: work=%"PRIu64" VBlanks=%"PRIu64" perspective triangles=%"PRIu64" precision triangles=%"PRIu64" PC=%08x stop=%s\n",h->steps,h->vblanks,h->pc_affine_triangles,h->pc_precise_triangles,h->pc,h->reason);int ok=!h->stopped&&h->steps>=100000000;gpu_window_release(h);cdrom_free(h);free(h);return !ok;}

/* Owner-provided JP executable and disc only. Compare nominal elapsed time,
 * actual AOT progress and device output; not a gameplay-speed proof. */
#include "runtime.h"
#include "audio.h"
#include <assert.h>
#include <inttypes.h>
#include <stdlib.h>
extern void bios_set_root(const char*);
int main(int argc,char **argv){if(argc!=4)return 2;H*h=calloc(1,sizeof *h);assert(h);cdrom_set_root(argv[2]);bios_set_root(argv[2]);assert(load_exe(h,argv[1]));h->timing_active=1;h->limit=UINT64_MAX;unsigned p=strtoul(argv[3],NULL,10);clock_set_percent(h,p);const uint64_t nominal=282199ull*120;h->yield_at=clock_frame_budget(h,nominal);execute(h,1);timing_sync(h);printf("clock=%u%% CPU-work=%"PRIu64" device=%"PRIu64" VBlank=%"PRIu64" SPU samples=%"PRIu64" PC=%08x stop=%s\n",p,h->steps,device_now(h),h->vblanks,audio_samples_generated(),h->pc,h->reason);int ok=!h->stopped&&h->vblanks==120&&device_now(h)>=nominal&&device_now(h)<nominal+282199&&audio_samples_generated()==device_now(h)/384;cdrom_free(h);free(h);return !ok;}

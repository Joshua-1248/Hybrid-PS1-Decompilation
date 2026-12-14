#ifndef HYBRID_AUDIO_QUEUE_H
#define HYBRID_AUDIO_QUEUE_H
#include <stdint.h>
/* Normal playback: give a draining host queue a chance to accept the next
 * block. Fast forward preserves the previous discard policy. A wedged device
 * is bounded to 32 ms per block. Callbacks are injected for deterministic tests. */
#define AUDIO_QUEUE_HIGH_BYTES (44100u*4u*40u/1000u)
static inline int audio_queue_room(uint32_t (*queued)(void *),void (*wait_ms)(void *),void *ctx,int fast)
{
    const uint32_t high=AUDIO_QUEUE_HIGH_BYTES;
    for(unsigned tries=0;;tries++){
        if(queued(ctx)<=high)return 1;
        if(fast||tries==32)return 0;
        wait_ms(ctx);
    }
}
#endif

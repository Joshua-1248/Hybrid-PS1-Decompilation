/* SPU (0x1F801C00-0x1F801FFF), DMA channel 4, CD audio input and host audio. */
#ifndef HYBRID_PC_AUDIO_H
#define HYBRID_PC_AUDIO_H
#include <stdint.h>
/* spu_read/spu_write/spu_update are declared in runtime.h. */
/* CD controller hooks: raw 2352-byte sectors. */
void audio_xa_sector(const uint8_t *sector);
void audio_cdda_sector(const uint8_t *sector);
void audio_cd_flush(void);
void audio_cd_volume(uint8_t ll, uint8_t lr, uint8_t rr, uint8_t rl);
/* Host output: interleaved stereo s16 at 44100 Hz. Implemented by the
 * frontend; the default is silent (headless). */
typedef void (*AudioSink)(const int16_t *frames, unsigned count, void *user);
void audio_set_sink(AudioSink sink, void *user);
void audio_submit_pending(void);
uint64_t audio_samples_generated(void);
void audio_reset(void);
/* Session diagnostics, deliberately outside serialized emulated state. */
void audio_audit_report(void);
void audio_audit_host(unsigned frames, int outcome);
void audio_audit_xa(int outcome, uint32_t lba, unsigned file, unsigned channel);
int audio_trace_enabled(void);
void audio_audit_guest_voice(unsigned dispatch,unsigned bank,unsigned channel,unsigned arg2,unsigned caller,uint64_t step,int muted);
void audio_audit_cd_command(unsigned command);
void audio_audit_cd_response_drop(void);
#endif

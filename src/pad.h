/* Controller input: BIOS InitPAD/StartPAD buffers refreshed at VBlank, and
 * the host input state written by the frontend. */
#ifndef HYBRID_PC_PAD_H
#define HYBRID_PC_PAD_H
#include "runtime.h"
/* Digital pad button bits (active-high here; inverted on the wire). */
enum {
    PAD_SELECT = 0x0001, PAD_L3 = 0x0002, PAD_R3 = 0x0004, PAD_START = 0x0008,
    PAD_UP = 0x0010, PAD_RIGHT = 0x0020, PAD_DOWN = 0x0040, PAD_LEFT = 0x0080,
    PAD_L2 = 0x0100, PAD_R2 = 0x0200, PAD_L1 = 0x0400, PAD_R1 = 0x0800,
    PAD_TRIANGLE = 0x1000, PAD_CIRCLE = 0x2000, PAD_CROSS = 0x4000, PAD_SQUARE = 0x8000
};
void pad_host_set(int port, int connected, uint16_t buttons);
void pad_bios_init(H *h, uint32_t buf1, uint32_t size1, uint32_t buf2, uint32_t size2);
void pad_bios_start(H *h, int on);
void pad_bios_init2(H *h, uint32_t type, uint32_t dest);
void pad_bios_enable(int on);
void pad_reset(void);
uint32_t pad_bios_word(H *h);
/* Called at every VBlank by the timing model. */
void pad_vblank(H *h);
int sio_read(H *h, uint32_t p, unsigned n, uint32_t *out);
int sio_write(H *h, uint32_t p, unsigned n, uint32_t v);
#endif

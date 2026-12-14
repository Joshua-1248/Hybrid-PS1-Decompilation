/* Controller support.
 *
 * BIOS path: InitPAD(buf1,siz1,buf2,siz2) registers two receive buffers;
 * after StartPAD the BIOS VBlank handler polls both ports and writes, per
 * buffer: status (00h = ok, FFh = no controller), controller ID (41h =
 * digital pad), then the button halfword (active-low). This matches
 * PSX-SPX "Kernel (BIOS) - Joypad and memory card functions".
 *
 * SIO0 registers are modelled only far enough to report "no transfer
 * pending"; direct-SIO pad drivers are not used by this title's BIOS path. */
#include "pad.h"
#include <string.h>
#include <stdlib.h>

static struct {
    int connected[2];
    uint16_t buttons[2];
    uint32_t buf[2], size[2];
    int started;
    uint32_t word_dest; /* B(15h) PAD_init2 destination word */
    int word_enabled;
} P = {{1, 0}, {0, 0}, {0, 0}, {0, 0}, 0, 0, 1};

/* B(15h) OutdatedPadInitAndStart(type, dest): the BIOS VBlank handler stores
 * both pads as one active-low word, pad 1 in bits 0-15. Each halfword holds
 * the second wire byte in bits 0-7 and the first in bits 8-15, which gives
 * the libetc PAD bit layout (PADLup = 1<<12, PADstart = 1<<11, ...). */
void pad_bios_init2(H *h, uint32_t type, uint32_t dest)
{
    (void)type;
    if (getenv("HYBRID_PAD_TRACE")) fprintf(stderr,"PAD init2 %08x %08x\n",type,dest);
    P.word_dest = dest;
    P.started = 1;
    pad_vblank(h);
}
void pad_bios_enable(int on) { if (getenv("HYBRID_PAD_TRACE")) fprintf(stderr,"PAD enable %d\n",on); P.word_enabled = on; }
void pad_reset(void)
{
    P.buf[0] = P.buf[1] = P.size[0] = P.size[1] = 0;
    P.started = 0;
    P.word_dest = 0;
    P.word_enabled = 1;
}
uint32_t pad_bios_word(H *h) { return P.word_dest ? readmem(h, P.word_dest, 4) : 0xffffffffu; }

void pad_host_set(int port, int connected, uint16_t buttons)
{
    if (port < 0 || port > 1)
        return;
    if (getenv("HYBRID_PAD_TRACE") && (P.buttons[port]!=buttons || P.connected[port]!=connected)) fprintf(stderr,"PAD host port %d conn %d buttons %04x started %d dest %08x enabled %d buf %08x %08x\n",port,connected,buttons,P.started,P.word_dest,P.word_enabled,P.buf[0],P.buf[1]);
    P.connected[port] = connected;
    P.buttons[port] = buttons;
}

void pad_bios_init(H *h, uint32_t buf1, uint32_t size1, uint32_t buf2, uint32_t size2)
{
    (void)h;
    if (getenv("HYBRID_PAD_TRACE")) fprintf(stderr,"PAD init %08x %u %08x %u\n",buf1,size1,buf2,size2);
    P.buf[0] = buf1;
    P.size[0] = size1;
    P.buf[1] = buf2;
    P.size[1] = size2;
}

void pad_bios_start(H *h, int on)
{
    if (getenv("HYBRID_PAD_TRACE")) fprintf(stderr,"PAD start %d\n",on);
    P.started = on;
    if (on)
        pad_vblank(h);
}

void pad_vblank(H *h)
{
    if (!P.started)
        return;
    if (P.word_dest && P.word_enabled && ram_ptr(h, P.word_dest, 4)) {
        uint32_t w = 0;
        for (int port = 0; port < 2; port++) {
            uint16_t wire = P.connected[port] ? (uint16_t)~P.buttons[port] : 0xffff;
            uint16_t half = (uint16_t)(((wire & 0xff) << 8) | (wire >> 8));
            w |= (uint32_t)half << (16 * port);
        }
        writemem(h, P.word_dest, w, 4);
    }
    for (int port = 0; port < 2; port++) {
        uint32_t b = P.buf[port];
        if (!b || P.size[port] < 2 || !ram_ptr(h, b, P.size[port] < 4 ? P.size[port] : 4))
            continue;
        if (!P.connected[port]) {
            writemem(h, b, 0xff, 1);
            writemem(h, b + 1, 0xff, 1);
            continue;
        }
        uint16_t wire = (uint16_t)~P.buttons[port];
        writemem(h, b, 0x00, 1);
        writemem(h, b + 1, 0x41, 1);
        if (P.size[port] >= 4) {
            writemem(h, b + 2, wire & 0xff, 1);
            writemem(h, b + 3, wire >> 8, 1);
        }
    }
}

int sio_read(H *h, uint32_t p, unsigned n, uint32_t *out)
{
    (void)h;
    (void)n;
    if (p < 0x1f801040u || p > 0x1f80105eu)
        return 0;
    switch (p) {
    case 0x1f801040u: *out = 0xff; break;        /* RX data: nothing */
    case 0x1f801044u: *out = 0x0005; break;      /* STAT: TX ready, TX finished */
    default: *out = 0; break;
    }
    return 1;
}

int sio_write(H *h, uint32_t p, unsigned n, uint32_t v)
{
    (void)h;
    (void)n;
    (void)v;
    return p >= 0x1f801040u && p <= 0x1f80105eu;
}

#include "qs_pad.h"

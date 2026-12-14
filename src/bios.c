/* High-level BIOS kernel services that have no ROM in this port.
 *
 * Implemented from the documented kernel interfaces (PSX-SPX "Kernel (BIOS)",
 * https://psx-spx.consoledev.net/kernelbios/). Each service follows the
 * documented contract; anything outside it stops explicitly.
 *
 *  - Event table: OpenEvent, CloseEvent, EnableEvent, DisableEvent,
 *    TestEvent, WaitEvent, DeliverEvent, UnDeliverEvent.
 *  - Controller: InitPAD / StartPAD / StopPAD with the BIOS pad buffers
 *    refreshed at every VBlank from the host input state (see pad.c).
 *  - Memory card: InitCARD / StartCARD / StopCARD / _card_info / _card_load /
 *    _card_read / _card_write / _new_card / _card_status / _card_wait
 *    backed by host files bin/memcard/card1.mcd and card2.mcd (raw 128 KiB).
 */
#include "runtime.h"
#include "pad.h"
#include <stdlib.h>
#include <string.h>

#define EV_COUNT 32
enum { EV_FREE = 0, EV_DISABLED = 0x1000, EV_ENABLED = 0x2000, EV_READY = 0x4000 };

typedef struct Event {
    uint32_t cls, spec, mode, func, status;
} Event;

static Event events[EV_COUNT];
int bios_libc(H *h, uint32_t fn);
void bios_reset(void) { memset(events, 0, sizeof events); }

static int ev_index(uint32_t ev)
{
    if ((ev & 0xffff0000u) != 0xf1000000u)
        return -1;
    uint32_t i = ev & 0xffffu;
    return i < EV_COUNT ? (int)i : -1;
}

/* Mark matching enabled events as delivered (mode 2000h). Timer 2 callback
 * events have their own interrupt-context delivery below. Other callback
 * sources remain fail-closed. */
void bios_deliver_event(H *h, uint32_t cls, uint32_t spec)
{
    for (int i = 0; i < EV_COUNT; i++) {
        Event *e = &events[i];
        if (e->status != EV_ENABLED || e->cls != cls || e->spec != spec)
            continue;
        if (e->mode == 0x2000)
            e->status = EV_READY;
        else if (e->mode == 0x1000 && e->func) {
            stop(h, "unsupported callback-mode BIOS event", cls);
            return;
        }
    }
}

/* Timer 2's kernel root-counter interrupt delivers RCntCNT2/EvSpINT.
 * The original game registers its handler via OpenEvent, not VSyncCallback.
 * Run registered AOT callback(s) on the guest stack with interrupted state
 * preserved, in the masked IRQ context established by timing_irq. */
int bios_timer2_event(H *h)
{
    int delivered=0;
    for(int i=0;i<EV_COUNT&&!h->stopped;i++) {
        Event *e=&events[i];
        if(e->status!=EV_ENABLED||e->cls!=0xf2000002u||e->spec!=2u)continue;
        if(e->mode==0x2000){e->status=EV_READY;delivered++;}
        else if(e->mode==0x1000&&e->func){
            call_aot4(h,e->func,0,0,0,0);
            if(!h->stopped){h->timer2_callbacks++;delivered++;}
        }
    }
    return delivered;
}

static uint32_t arg(H *h, unsigned n) { return n < 4 ? h->r[4 + n] : readmem(h, h->r[29] + 4 * n, 4); }

/* ------------------------------------------------------------------ */
/* Memory card (raw 128 KiB images, 128-byte frames)                  */

static char card_path[2][4096];
static int card_root_set;
void bios_set_root(const char *root)
{
    for (int i = 0; i < 2; i++)
        snprintf(card_path[i], sizeof card_path[i], "%s/bin/memcard/card%d.mcd", root, i + 1);
    card_root_set = 1;
}

static int card_present(int port)
{
    if (!card_root_set)
        return 0;
    FILE *f = fopen(card_path[port & 1], "rb");
    if (!f)
        return 0;
    fclose(f);
    return 1;
}

/* Complete an asynchronous card operation: SwCARD (F4000001) for the
 * software layer and HwCARD (F0000011) for the hardware layer, as the BIOS
 * card driver does. ok: EvSpIOE (4); missing card: EvSpTIMOUT (100h). */
static void card_complete(H *h, int ok)
{
    uint32_t spec = ok ? 0x0004u : 0x0100u;
    bios_deliver_event(h, 0xf4000001u, spec);
    bios_deliver_event(h, 0xf0000011u, spec);
}

static int card_io(H *h, int write, uint32_t chan, uint32_t sector, uint32_t buf)
{
    int port = (chan >> 4) & 1;
    if (!card_present(port) || sector >= 1024)
        return 0;
    FILE *f = fopen(card_path[port], write ? "r+b" : "rb");
    if (!f)
        return 0;
    uint8_t frame[128];
    if (fseek(f, (long)sector * 128, SEEK_SET) != 0) {
        fclose(f);
        return 0;
    }
    if (write) {
        for (int i = 0; i < 128; i++)
            frame[i] = (uint8_t)readmem(h, buf + (uint32_t)i, 1);
        fwrite(frame, 1, 128, f);
    } else {
        if (fread(frame, 1, 128, f) != 128)
            memset(frame, 0, 128);
        for (int i = 0; i < 128; i++)
            writemem(h, buf + (uint32_t)i, frame[i], 1);
    }
    fclose(f);
    return 1;
}

/* ------------------------------------------------------------------ */
/* Kanji ROM substitute (B(51h) Krom2RawAdd)                           */

extern const unsigned krom_cells_range0, krom_cells_range1;
extern const uint8_t krom_font[];
/* Host layout: glyph cells are stored contiguously from this ROM address.
 * Addresses differ from a console ROM; the title only reads 30 bytes at the
 * returned pointer. */
#define KROM_BASE 0x1fc64000u

static int sjis_cell(uint32_t c, uint32_t lo, uint32_t hi, unsigned *index)
{
    if (c < lo || c > hi)
        return 0;
    unsigned b = c & 0xff;
    if (b < 0x40 || b == 0x7f || b > 0xfc)
        return 0;
    unsigned lead = (c >> 8) - (lo >> 8);
    unsigned col = b < 0x7f ? b - 0x40 : b - 0x41; /* 188 valid trail bytes */
    unsigned first = (lo & 0xff) < 0x7f ? (lo & 0xff) - 0x40 : (lo & 0xff) - 0x41;
    *index = lead * 188 + col - first;
    return 1;
}

static uint32_t krom2rawadd(uint32_t code)
{
    unsigned i;
    if (sjis_cell(code, 0x8140, 0x84be, &i) && i < krom_cells_range0)
        return 0xa0000000u | (KROM_BASE + 30u * i);
    if (sjis_cell(code, 0x889f, 0x9872, &i) && i < krom_cells_range1)
        return 0xa0000000u | (KROM_BASE + 30u * (krom_cells_range0 + i));
    return 0xffffffffu;
}

int krom_read(H *h, uint32_t p, unsigned n, uint32_t *out)
{
    uint32_t end = KROM_BASE + 30u * (krom_cells_range0 + krom_cells_range1);
    if (p < KROM_BASE || p + n > end) {
        stop(h, "BIOS ROM read outside the Kanji font substitute", p);
        *out = 0;
        return 1;
    }
    uint32_t v = 0;
    for (unsigned i = 0; i < n; i++)
        v |= (uint32_t)krom_font[p - KROM_BASE + i] << (8 * i);
    *out = v;
    return 1;
}

/* ------------------------------------------------------------------ */

int bios_hle(H *h, uint32_t vector, uint32_t fn)
{
    if (vector == 0xb0) {
        switch (fn) {
        case 0x07: /* DeliverEvent(class, spec) */
            bios_deliver_event(h, arg(h, 0), arg(h, 1));
            return 1;
        case 0x08: { /* OpenEvent(class, spec, mode, func) */
            for (int i = 0; i < EV_COUNT; i++)
                if (events[i].status == EV_FREE) {
                    events[i] = (Event){arg(h, 0), arg(h, 1), arg(h, 2), arg(h, 3), EV_DISABLED};
                    h->r[2] = 0xf1000000u | (uint32_t)i;
                    return 1;
                }
            h->r[2] = 0xffffffffu;
            return 1;
        }
        case 0x09: { /* CloseEvent */
            int i = ev_index(arg(h, 0));
            if (i >= 0)
                events[i].status = EV_FREE;
            h->r[2] = 1;
            return 1;
        }
        case 0x0a: { /* WaitEvent */
            int i = ev_index(arg(h, 0));
            if (i < 0 || events[i].status == EV_DISABLED || events[i].status == EV_FREE) {
                h->r[2] = 0;
                return 1;
            }
            if (events[i].status != EV_READY) {
                stop(h, "WaitEvent would block forever (no pending delivery)", arg(h, 0));
                return 1;
            }
            events[i].status = EV_ENABLED;
            h->r[2] = 1;
            return 1;
        }
        case 0x0b: { /* TestEvent */
            int i = ev_index(arg(h, 0));
            if (i >= 0 && events[i].status == EV_READY) {
                events[i].status = EV_ENABLED;
                h->r[2] = 1;
            } else
                h->r[2] = 0;
            return 1;
        }
        case 0x0c: /* EnableEvent */
        case 0x0d: { /* DisableEvent */
            int i = ev_index(arg(h, 0));
            if (i >= 0 && events[i].status != EV_FREE)
                events[i].status = fn == 0x0c ? EV_ENABLED : EV_DISABLED;
            h->r[2] = 1;
            return 1;
        }
        case 0x20: /* UnDeliverEvent(class, spec) */
            for (int i = 0; i < EV_COUNT; i++)
                if (events[i].status == EV_READY && events[i].cls == arg(h, 0) && events[i].spec == arg(h, 1))
                    events[i].status = EV_ENABLED;
            return 1;
        case 0x12: /* InitPAD(buf1, siz1, buf2, siz2) */
            pad_bios_init(h, arg(h, 0), arg(h, 1), arg(h, 2), arg(h, 3));
            h->r[2] = 1;
            return 1;
        case 0x15: /* PAD_init2 / OutdatedPadInitAndStart(type, dest) */
            pad_bios_init2(h, arg(h, 0), arg(h, 1));
            h->r[2] = 1;
            return 1;
        case 0x16: /* PAD_dr / OutdatedPadGetButtons */
            h->r[2] = pad_bios_word(h);
            return 1;
        case 0x13: /* StartPAD */
            pad_bios_start(h, 1);
            h->r[2] = 1;
            return 1;
        case 0x14: /* StopPAD */
            pad_bios_start(h, 0);
            h->r[2] = 1;
            return 1;
        case 0x51: /* Krom2RawAdd(sjis): 16x15 glyph pointer, -1 if unsupported */
            h->r[2] = krom2rawadd(arg(h, 0) & 0xffff);
            return 1;
        case 0x18: /* ResetEntryInt: back to the kernel's default handler */
            h->irq_hook = 0;
            h->irq_hook_reset = 1;
            return 1;
        case 0x38: /* exit(code) */
            stop(h, "game called exit()", arg(h, 0));
            return 1;
        case 0x4a: /* InitCARD(pad_enable) */
        case 0x4b: /* StartCARD */
        case 0x4c: /* StopCARD */
            h->r[2] = 1;
            return 1;
        case 0x4d: /* _card_info(port) */
            card_complete(h, card_present((arg(h, 0) >> 4) & 1));
            h->r[2] = 1;
            return 1;
        case 0x4e: /* _card_write(port, sector, src) */
            card_complete(h, card_io(h, 1, arg(h, 0), arg(h, 1), arg(h, 2)));
            h->r[2] = 1;
            return 1;
        case 0x4f: /* _card_read(port, sector, dst) */
            card_complete(h, card_io(h, 0, arg(h, 0), arg(h, 1), arg(h, 2)));
            h->r[2] = 1;
            return 1;
        case 0x50: /* _new_card */
            h->r[2] = 1;
            return 1;
        case 0x5c: /* _card_status(slot) */
            h->r[2] = card_present((arg(h, 0) >> 4) & 1) ? 0x11 : 0;
            return 1;
        case 0x5d: /* _card_wait(slot) */
            h->r[2] = 1;
            return 1;
        }
    }
    if (vector == 0xc0 && (fn == 0x02 || fn == 0x03)) {
        /* SysEnqIntRP / SysDeqIntRP: libapi's PAD_init queues a priority-1
         * handler (_Pad1/_IsVSync) that times the ROM pad routine. The host
         * pad service has no ROM routine to time, so the queue entry is
         * accepted and not called. */
        h->r[2] = 0;
        return 1;
    }
    if (vector == 0xa0) {
        switch (fn) {
        case 0xab: /* _card_info (A(ABh)) */
            card_complete(h, card_present((arg(h, 0) >> 4) & 1));
            h->r[2] = 1;
            return 1;
        case 0xac: /* _card_load(port) */
            card_complete(h, card_present((arg(h, 0) >> 4) & 1));
            h->r[2] = 1;
            return 1;
        case 0x55: /* _bu_init */
        case 0x70: /* _bu_init */
            return 1;
        case 0x71: /* _96_init: the host CD driver is always present */
            h->cd_bios_detached = 0;
            return 1;
        case 0x51: { /* LoadExec(path, stack_base, stack_offset) */
            char path[128];
            unsigned i = 0;
            for (; i < sizeof path - 1; i++)
                if (!(path[i] = (char)readmem(h, arg(h, 0) + i, 1)))
                    break;
            path[i] = 0;
            fprintf(stderr, "LoadExec(%s): restarting the authenticated P69.EXE (no other executable is translated)\n", path);
            h->reset_request = 1;
            stop(h, "LoadExec soft reset", arg(h, 0));
            return 1;
        }
        }
        if (bios_libc(h, fn))
            return 1;
    }
    return 0;
}

#include "qs_bios.h"

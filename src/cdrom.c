/* CD-ROM controller (0x1F801800-0x1F801803) and DMA channel 3.
 *
 * Register-level model of the PlayStation CD controller as documented in
 * PSX-SPX (https://psx-spx.consoledev.net/cdromdrive/). The retail libcd
 * (CD_init, CD_cw, getintr, CD_getsector, read_int) drives it unmodified
 * through its own interrupt callback; nothing in libcd is bypassed.
 *
 * Timing is expressed in diagnostic steps (one step = two nominal CPU clocks,
 * see platform.c). Responses are queued and delivered one at a time: a new
 * interrupt is raised only after the guest acknowledges the previous one, as
 * on hardware. Sectors arrive every 1/75 s (single speed) or 1/150 s (double).
 * Unsupported commands and modes stop the run explicitly. */
#include "runtime.h"
#include "disc.h"
#include "audio.h"
#include "voice_preferences.h"
#include "pc_options.h"
#include <stdlib.h>
#include <string.h>

#define CLOCKS_PER_SECOND 33868800u
#define STEPS(c) ((uint64_t)(c) / 2u)
#define ACK_DELAY STEPS(25000)
#define SECOND_DELAY STEPS(60000)
#define INIT_DELAY STEPS(120000)
#define SEEK_DELAY STEPS(250000)
#define TOC_DELAY STEPS(CLOCKS_PER_SECOND / 2)

enum {
    STAT_ERROR = 0x01,
    STAT_MOTOR = 0x02,
    STAT_SEEKERR = 0x04,
    STAT_IDERR = 0x08,
    STAT_SHELL = 0x10,
    STAT_READ = 0x20,
    STAT_SEEK = 0x40,
    STAT_PLAY = 0x80
};

enum { MODE_CDDA = 0x01, MODE_AUTOPAUSE = 0x02, MODE_REPORT = 0x04, MODE_FILTER = 0x08,
       MODE_IGNORE = 0x10, MODE_SIZE = 0x20, MODE_XA = 0x40, MODE_SPEED = 0x80 };

typedef struct Response {
    uint8_t type; /* INT1..INT5 */
    uint8_t len;
    uint8_t data[16];
    uint64_t due;
} Response;

typedef struct Cdrom {
    Disc disc;
    int opened;
    uint8_t index;
    uint8_t param[16];
    unsigned param_len;
    uint8_t resp[16];
    unsigned resp_len, resp_pos;
    uint8_t int_enable, int_flag;
    int irq_line;
    uint8_t request;
    uint8_t stat, mode, filter_file, filter_channel;
    int muted;
    uint8_t volume[4];
    int busy;
    uint64_t busy_until;
    Response queue[8];
    unsigned queue_len;
    /* positioning */
    uint32_t setloc;
    int setloc_pending;
    uint32_t lba;
    uint32_t xa_end; /* reconstructed voice read cannot spill into neighboring files */
    int reading, playing;
    uint64_t next_sector;
    /* sector buffers */
    uint8_t sector[DISC_SECTOR_RAW];  /* most recently delivered */
    int sector_valid;
    uint8_t pending[DISC_SECTOR_RAW]; /* read, awaiting INT1 delivery */
    int pending_valid;
    uint32_t pending_lba;
    uint8_t last_header[8];
    uint8_t fifo[2352];
    unsigned fifo_len, fifo_pos;
    /* DMA3 */
    uint32_t madr, bcr, chcr;
    uint64_t sectors_read, commands, irqs;
} Cdrom;

static char g_root[4096] = ".";
static int g_trace = -1;
static int trace_on(void) { if (g_trace < 0) { const char *e = getenv("HYBRID_TRACE_CD"); g_trace = e && *e && *e != '0'; } return g_trace; }
void cdrom_set_root(const char *root) { snprintf(g_root, sizeof g_root, "%s", root); }
void cdrom_free(H *h)
{
    Cdrom *cd = (Cdrom *)h->cd_state;
    if (!cd)
        return;
    disc_close(&cd->disc);
    free(cd);
    h->cd_state = NULL;
}

static Cdrom *state(H *h)
{
    if (!h->cd_state) {
        Cdrom *cd = calloc(1, sizeof *cd);
        if (!cd) {
            stop(h, "out of memory for CD-ROM state", 0);
            return NULL;
        }
        cd->stat = STAT_MOTOR;
        cd->mode = 0;
        cd->volume[0] = cd->volume[2] = 0x80;
        audio_cd_volume(0x80,0,0x80,0);
        cd->int_flag = 0;
        /* State left by the BIOS CD driver after boot: all five interrupt
         * sources enabled. libcd's CD_init rewrites the enable register only
         * when a stale interrupt is pending, so it relies on this. */
        cd->int_enable = 0x1f;
        h->cd_state = cd;
    }
    return (Cdrom *)h->cd_state;
}

static int ensure_disc(H *h, Cdrom *cd)
{
    if (cd->opened)
        return cd->disc.present;
    cd->opened = 1;
    if (disc_open(&cd->disc, g_root))
        fprintf(stderr, "Disc: %s\n", cd->disc.description);
    else
        fprintf(stderr, "Disc: %s\n", cd->disc.description);
    (void)h;
    return cd->disc.present;
}

size_t cdrom_magic_sample(H*h,unsigned bank,uint8_t*out,size_t cap){
 Cdrom*cd=state(h);return cd&&ensure_disc(h,cd)?disc_magic_sample(&cd->disc,bank,out,cap):0;
}
int cdrom_asset_available(H*h,const char*path){
 Cdrom*cd=state(h);return cd&&ensure_disc(h,cd)&&disc_has_asset(&cd->disc,path);
}

const char *cdrom_disc_description(H *h)
{
    Cdrom *cd = state(h);
    return cd ? cd->disc.description : "";
}

void cdrom_stats(H *h, uint64_t *sectors, uint64_t *commands, uint64_t *irqs)
{
    Cdrom *cd = state(h);
    *sectors = cd ? cd->sectors_read : 0;
    *commands = cd ? cd->commands : 0;
    *irqs = cd ? cd->irqs : 0;
}

static void update_irq(H *h, Cdrom *cd)
{
    int line = (cd->int_flag & cd->int_enable & 0x1f) != 0;
    if (line && !cd->irq_line) {
        h->irq_status |= 4;
        cd->irqs++;
    }
    cd->irq_line = line;
}

static uint8_t stat_byte(Cdrom *cd)
{
    uint8_t s = cd->stat & ~(STAT_READ | STAT_PLAY | STAT_SEEK);
    if (cd->reading)
        s |= STAT_READ;
    if (cd->playing)
        s |= STAT_PLAY;
    return s;
}

static void queue(Cdrom *cd, uint64_t due, uint8_t type, const uint8_t *data, unsigned len)
{
    if (cd->queue_len >= 8) { audio_audit_cd_response_drop(); return; }
    Response *r = &cd->queue[cd->queue_len++];
    r->type = type;
    r->len = (uint8_t)len;
    memcpy(r->data, data, len);
    r->due = due;
}

static void queue_stat(Cdrom *cd, uint64_t due, uint8_t type)
{
    uint8_t s = stat_byte(cd);
    queue(cd, due, type, &s, 1);
}

static void deliver(H *h, Cdrom *cd, uint8_t type, const uint8_t *data, unsigned len)
{
    if (trace_on()) fprintf(stderr, "CD INT%u len %u first %02x enable %02x imask %03x @%llu\n", type, len, len ? data[0] : 0, cd->int_enable, h->irq_mask, (unsigned long long)device_now(h));
    cd->int_flag = (uint8_t)((cd->int_flag & ~7u) | type);
    memcpy(cd->resp, data, len);
    cd->resp_len = len;
    cd->resp_pos = 0;
    update_irq(h, cd);
}

static void stop_reading(Cdrom *cd)
{
    cd->reading = 0;
    cd->playing = 0;
    cd->next_sector = 0;
    cd->pending_valid = 0;
}

static void start_reading(H *h, Cdrom *cd, int play)
{
    uint64_t now = device_now(h);
    if (cd->setloc_pending) {
        cd->lba = cd->setloc;
        cd->setloc_pending = 0;
    }
    audio_cd_flush();
    cd->reading = !play;
    cd->playing = play;
    cd->xa_end = !play && (cd->mode & MODE_XA) ? disc_reconstructed_xa_end(&cd->disc,cd->lba) : 0;
    uint64_t period = STEPS(CLOCKS_PER_SECOND / ((cd->mode & MODE_SPEED) && !play ? 150 : 75));
    cd->next_sector = now + SEEK_DELAY + period;
    cd->pending_valid = 0;
}

/* Read/Play without a new target (or with the next sector as target) is
 * an acknowledgement of the existing stream, not another seek. Keep queued
 * samples, predictor state and the pending sector deadline intact. */
static int continuing_stream(Cdrom *cd, int play)
{
    if (!(play ? cd->playing : cd->reading))
        return 0;
    if (cd->setloc_pending && cd->setloc != cd->lba)
        return 0;
    cd->setloc_pending = 0;
    return 1;
}

static void error_response(H *h, Cdrom *cd, uint8_t code)
{
    uint8_t r[2] = {(uint8_t)(stat_byte(cd) | STAT_ERROR), code};
    queue(cd, device_now(h) + ACK_DELAY, 5, r, 2);
}

/* A menu change or Quickload can occur with decoded dialogue still queued.
 * CD input has one active stream. Never flush CDDA, FMVs or miscellaneous XA
 * because of a Player Voice preference. The current and previous LBA cover
 * the first-sector and just-past-end cases. */
void cdrom_apply_voice_preferences(H *h)
{
    Cdrom *cd = h->cd_state;
    if (!cd || !cd->reading || cd->playing || !(cd->mode & MODE_XA)) return;
    if (!(cd->mode & MODE_FILTER) && !cd->xa_end) return;
    if (cd->filter_channel >= 16 || !pc_voice_category_muted(pc_options, pc_voice_mute_mask, cd->filter_channel)) return;
    if (cd->lba && disc_character_voice(&cd->disc, cd->lba-1) &&
        (cd->last_header[6]&0x24)==0x24 && cd->last_header[4]==cd->filter_file &&
        cd->last_header[5]==cd->filter_channel) audio_cd_flush();
    else if (disc_character_voice(&cd->disc, cd->lba)) audio_cd_flush();
}

static int xa_audio_sector(Cdrom *cd, const uint8_t *s)
{
    if (!(cd->mode & MODE_XA))
        return 0;
    uint8_t submode = s[18];
    if (!(submode & 0x04) || !(submode & 0x20)) /* audio, form 2 */
        return 0;
    if (((cd->mode & MODE_FILTER) || cd->xa_end) && (s[16] != cd->filter_file || s[17] != cd->filter_channel)) {
        audio_audit_xa(1,cd->lba-1,s[16],s[17]);
        return 1; /* filtered out: neither data nor audio */
    }
    if (!cd->muted && !(pc_voice_category_muted(pc_options,pc_voice_mute_mask,s[17])&&disc_character_voice(&cd->disc,cd->lba-1))) {
        audio_audit_xa(0,cd->lba-1,s[16],s[17]);
        audio_xa_sector(s);
    } else audio_audit_xa(2,cd->lba-1,s[16],s[17]);
    return 1;
}

static void sector_event(H *h, Cdrom *cd)
{
    uint64_t period = STEPS(CLOCKS_PER_SECOND / ((cd->mode & MODE_SPEED) && cd->reading ? 150 : 75));
    if (cd->pending_valid) {
        /* Previous sector not yet handed over (interrupt still pending):
         * the drive holds position until the buffer is free. */
        cd->next_sector = device_now(h) + period / 8;
        return;
    }
    if (cd->lba >= cd->disc.lead_out || (cd->reading && cd->xa_end && cd->lba >= cd->xa_end)) {
        stop_reading(cd);
        uint8_t s = (uint8_t)(stat_byte(cd));
        queue(cd, device_now(h) + ACK_DELAY, 4, &s, 1);
        return;
    }
    disc_read(&cd->disc, cd->lba, cd->pending);
    cd->sectors_read++;
    if (cd->playing) {
        int track = disc_track_of(&cd->disc, cd->lba);
        if (!track || !cd->disc.track[track].audio || cd->lba >= cd->disc.track[track].start + cd->disc.track[track].length) {
            stop_reading(cd);
            uint8_t s = stat_byte(cd);
            queue(cd, device_now(h) + ACK_DELAY, 4, &s, 1);
            return;
        }
        if (!cd->muted)
            audio_cdda_sector(cd->pending);
        uint32_t next = cd->lba + 1;
        int next_track = disc_track_of(&cd->disc, next);
        cd->lba = next;
        if ((cd->mode & MODE_AUTOPAUSE) && (next_track != track || next >= cd->disc.track[track].start + cd->disc.track[track].length)) {
            stop_reading(cd);
            uint8_t s = stat_byte(cd);
            queue(cd, device_now(h) + ACK_DELAY, 4, &s, 1);
            return;
        }
        cd->next_sector += period;
        if (cd->mode & MODE_REPORT) {
            /* Report every 10 sectors with absolute position (simplified). */
            if ((cd->lba % 10) == 0) {
                uint8_t r[8], msf[3];
                lba_to_bcd_msf(cd->lba, msf);
                r[0] = stat_byte(cd);
                r[1] = to_bcd((unsigned)track);
                r[2] = 1;
                r[3] = msf[0];
                r[4] = msf[1];
                r[5] = msf[2];
                r[6] = 0;
                r[7] = 0;
                queue(cd, device_now(h), 1, r, 8);
            }
        }
        return;
    }
    memcpy(cd->last_header, cd->pending + 12, 8);
    uint32_t this_lba = cd->lba;
    cd->lba++;
    cd->next_sector = device_now(h) + period;
    if (xa_audio_sector(cd, cd->pending))
        return;
    cd->pending_valid = 1;
    cd->pending_lba = this_lba;
}

static void execute_command(H *h, Cdrom *cd, uint8_t cmd)
{
    uint64_t now = device_now(h), ack = now + ACK_DELAY;
    uint8_t *p = cd->param;
    unsigned n = cd->param_len;
    uint8_t r[16];
    /* Render prior audio before any command changes CD input or flushes it. */
    spu_update(h);
    cd->commands++;
    audio_audit_cd_command(cmd);
    ensure_disc(h, cd);
    if (trace_on() || (audio_trace_enabled() && ((cmd>=2&&cmd<=0x0e)||cmd==0x1b))) { fprintf(stderr, "CD cmd %02x params", cmd); for (unsigned i = 0; i < n; i++) fprintf(stderr, " %02x", p[i]); fprintf(stderr, " @%llu\n", (unsigned long long)now); }
    switch (cmd) {
    case 0x01: /* GetStat */
        queue_stat(cd, ack, 3);
        cd->stat &= ~STAT_SHELL;
        break;
    case 0x02: /* Setloc */
        if (n < 3) {
            error_response(h, cd, 0x20);
            break;
        }
        cd->setloc = ((from_bcd(p[0]) * 60u + from_bcd(p[1])) * 75u + from_bcd(p[2]));
        cd->setloc = cd->setloc >= DISC_PREGAP ? cd->setloc - DISC_PREGAP : 0;
        cd->setloc_pending = 1;
        queue_stat(cd, ack, 3);
        break;
    case 0x03: /* Play */
        if ((!n || !p[0]) && continuing_stream(cd, 1)) {
            queue_stat(cd, ack, 3);
            break;
        }
        if (n >= 1 && p[0]) {
            unsigned t = from_bcd(p[0]);
            if (t >= 1 && (int)t <= cd->disc.track_count) {
                cd->setloc = cd->disc.track[t].start;
                cd->setloc_pending = 1;
            } else { error_response(h, cd, 0x10); break; }
        } else if(cd->setloc_pending) {
            cd->setloc=disc_play_position(&cd->disc,cd->setloc);
        }
        {uint32_t lba=cd->setloc_pending?cd->setloc:cd->lba; int t=disc_track_of(&cd->disc,lba);
         if(!t || !cd->disc.track[t].audio || lba>=cd->disc.track[t].start+cd->disc.track[t].length){error_response(h,cd,0x10);break;}
         fprintf(stderr,"CDDA Play track %02d LBA %u%s\n",t,lba,cd->disc.track[t].missing?" (missing WAV; silence)":"");}
        start_reading(h, cd, 1);
        queue_stat(cd, ack, 3);
        break;
    case 0x04: /* Forward */
    case 0x05: /* Backward */
        queue_stat(cd, ack, 3);
        break;
    case 0x06: /* ReadN */
    case 0x1b: /* ReadS */
        if (!continuing_stream(cd, 0))
            start_reading(h, cd, 0);
        queue_stat(cd, ack, 3);
        break;
    case 0x07: /* MotorOn */
        cd->stat |= STAT_MOTOR;
        queue_stat(cd, ack, 3);
        queue_stat(cd, ack + SECOND_DELAY, 2);
        break;
    case 0x08: /* Stop */
        audio_cd_flush();
        stop_reading(cd);
        queue_stat(cd, ack, 3);
        cd->stat &= ~STAT_MOTOR;
        queue_stat(cd, ack + SECOND_DELAY, 2);
        break;
    case 0x09: /* Pause */
        audio_cd_flush();
        queue_stat(cd, ack, 3);
        stop_reading(cd);
        queue_stat(cd, ack + SECOND_DELAY, 2);
        break;
    case 0x0a: /* Init */
        audio_cd_flush();
        stop_reading(cd);
        cd->mode = 0x20;
        cd->stat = STAT_MOTOR;
        queue_stat(cd, ack, 3);
        queue_stat(cd, ack + INIT_DELAY, 2);
        break;
    case 0x0b: /* Mute */
        audio_cd_flush();
        cd->muted = 1;
        queue_stat(cd, ack, 3);
        break;
    case 0x0c: /* Demute */
        cd->muted = 0;
        queue_stat(cd, ack, 3);
        break;
    case 0x0d: /* Setfilter */
        if (n >= 2) {
            if (cd->reading && (cd->mode & MODE_XA) && (cd->filter_file != p[0] || cd->filter_channel != p[1])) audio_cd_flush();
            cd->filter_file = p[0];
            cd->filter_channel = p[1];
        }
        queue_stat(cd, ack, 3);
        break;
    case 0x0e: /* Setmode */
        if (n < 1) {
            error_response(h, cd, 0x20);
            break;
        }
        cd->mode = p[0];
        queue_stat(cd, ack, 3);
        break;
    case 0x0f: /* Getparam */
        r[0] = stat_byte(cd);
        r[1] = cd->mode;
        r[2] = 0;
        r[3] = cd->filter_file;
        r[4] = cd->filter_channel;
        queue(cd, ack, 3, r, 5);
        break;
    case 0x10: /* GetlocL */
        queue(cd, ack, 3, cd->last_header, 8);
        break;
    case 0x11: { /* GetlocP */
        uint32_t lba = cd->lba;
        int t = disc_track_of(&cd->disc, lba);
        uint32_t start = t ? cd->disc.track[t].start : 0;
        uint32_t rel = lba >= start ? lba - start : start - lba;
        uint8_t abs[3];
        lba_to_bcd_msf(lba, abs);
        r[0] = to_bcd((unsigned)t);
        r[1] = lba >= start ? 1 : 0;
        r[2] = to_bcd(rel / 4500);
        r[3] = to_bcd((rel / 75) % 60);
        r[4] = to_bcd(rel % 75);
        r[5] = abs[0];
        r[6] = abs[1];
        r[7] = abs[2];
        queue(cd, ack, 3, r, 8);
        break;
    }
    case 0x12: /* SetSession */
        queue_stat(cd, ack, 3);
        queue_stat(cd, ack + SECOND_DELAY, 2);
        break;
    case 0x13: /* GetTN */
        r[0] = stat_byte(cd);
        r[1] = 1;
        r[2] = to_bcd((unsigned)cd->disc.track_count);
        queue(cd, ack, 3, r, 3);
        break;
    case 0x14: { /* GetTD */
        unsigned t = n ? from_bcd(p[0]) : 0;
        if ((int)t > cd->disc.track_count) {
            error_response(h, cd, 0x10);
            break;
        }
        uint32_t lba = t == 0 ? cd->disc.lead_out : cd->disc.track[t].start;
        uint8_t msf[3];
        lba_to_bcd_msf(lba, msf);
        r[0] = stat_byte(cd);
        r[1] = msf[0];
        r[2] = msf[1];
        queue(cd, ack, 3, r, 3);
        break;
    }
    case 0x15: /* SeekL */
    case 0x16: /* SeekP */
        audio_cd_flush();
        stop_reading(cd);
        if (cd->setloc_pending) {
            cd->lba = cmd==0x16 ? disc_play_position(&cd->disc,cd->setloc) : cd->setloc;
            cd->setloc_pending = 0;
        }
        queue_stat(cd, ack, 3);
        queue_stat(cd, ack + SEEK_DELAY, 2);
        break;
    case 0x19: /* Test */
        if (n >= 1 && p[0] == 0x20) {
            static const uint8_t version[4] = {0x94, 0x09, 0x19, 0xc0};
            queue(cd, ack, 3, version, 4);
        } else {
            stop(h, "unsupported CD Test subfunction", n ? p[0] : 0xff);
        }
        break;
    case 0x1a: { /* GetID */
        queue_stat(cd, ack, 3);
        static const uint8_t id[8] = {0x02, 0x00, 0x20, 0x00, 'S', 'C', 'E', 'I'};
        if (cd->disc.present)
            queue(cd, ack + SECOND_DELAY, 2, id, 8);
        else {
            uint8_t e[2] = {0x08, 0x40};
            queue(cd, ack + SECOND_DELAY, 5, e, 2);
        }
        break;
    }
    case 0x1e: /* ReadTOC */
        queue_stat(cd, ack, 3);
        queue_stat(cd, ack + TOC_DELAY, 2);
        break;
    default:
        if (cmd == 0x00 || cmd > 0x1f) {
            error_response(h, cd, 0x40); /* invalid command, as on hardware */
        } else {
            stop(h, "unsupported CD-ROM command", cmd);
        }
        break;
    }
    cd->param_len = 0;
    cd->busy = 1;
    cd->busy_until = ack;
}

/* Deliver due responses and sectors. Called from the timing model. */
/* R129: timing_sync already sampled and normalized the device clock.
 * Keep the public entry for independent register accesses. */
void cdrom_update_at(H *h, uint64_t now)
{
    Cdrom *cd = (Cdrom *)h->cd_state;
    if (!cd || h->stopped)
        return;
    if (cd->busy && now >= cd->busy_until)
        cd->busy = 0;
    if ((cd->reading || cd->playing) && cd->next_sector && now >= cd->next_sector) {
        /* A sector becomes available now, never retroactively to the SPU. */
        spu_update(h);
        sector_event(h, cd);
    }
    if ((cd->int_flag & 7) == 0) {
        if (cd->queue_len && cd->queue[0].due <= now) {
            Response r = cd->queue[0];
            memmove(cd->queue, cd->queue + 1, (cd->queue_len - 1) * sizeof cd->queue[0]);
            cd->queue_len--;
            deliver(h, cd, r.type, r.data, r.len);
        } else if (cd->pending_valid) {
            memcpy(cd->sector, cd->pending, DISC_SECTOR_RAW);
            cd->sector_valid = 1;
            cd->pending_valid = 0;
            uint8_t s = stat_byte(cd);
            deliver(h, cd, 1, &s, 1);
        }
    }
}

void cdrom_update(H *h)
{
    if (!h->cd_state || h->stopped) return;
    cdrom_update_at(h, device_now(h));
}

static void load_fifo(Cdrom *cd)
{
    if (!cd->sector_valid) {
        cd->fifo_len = cd->fifo_pos = 0;
        return;
    }
    if (cd->mode & MODE_SIZE) {
        memcpy(cd->fifo, cd->sector + 12, 2340);
        cd->fifo_len = 2340;
    } else {
        memcpy(cd->fifo, cd->sector + 24, 2048);
        cd->fifo_len = 2048;
    }
    cd->fifo_pos = 0;
}

static uint8_t fifo_byte(Cdrom *cd)
{
    if (cd->fifo_pos < cd->fifo_len)
        return cd->fifo[cd->fifo_pos++];
    /* Reading past the end repeats the last byte on hardware. */
    return cd->fifo_len ? cd->fifo[cd->fifo_len - 1] : 0;
}

static void dma3_start(H *h, Cdrom *cd)
{
    if ((cd->chcr & 0x11000000u) != 0x11000000u && (cd->chcr & 0x01000000u) == 0)
        return;
    if (!(cd->chcr & 0x01000000u))
        return;
    if (!(h->dpcr & 0x8000u)) {
        stop(h, "DMA3 started while disabled in DPCR", cd->chcr);
        return;
    }
    if (cd->chcr & 1u) {
        stop(h, "unsupported DMA3 direction (to CD)", cd->chcr);
        return;
    }
    uint32_t words = cd->bcr & 0xffffu;
    uint32_t blocks = cd->bcr >> 16;
    if (!words)
        words = 0x10000u;
    if (((cd->chcr >> 9) & 3) == 1)
        words *= blocks ? blocks : 1;
    uint32_t addr = cd->madr & 0x1ffffcu;
    for (uint32_t i = 0; i < words && !h->stopped; i++) {
        uint32_t w = 0;
        for (int b = 0; b < 4; b++)
            w |= (uint32_t)fifo_byte(cd) << (8 * b);
        writemem(h, 0x80000000u | (addr & 0x1ffffcu), w, 4);
        addr += 4;
    }
    cd->madr = addr & 0xffffffu;
    cd->chcr &= ~0x11000000u;
    uint32_t old = h->dicr;
    if (h->dicr & (1u << 19))
        h->dicr |= 1u << 27;
    if ((h->dicr & 0x8000u) || ((h->dicr & 0x800000u) && ((h->dicr >> 24) & (h->dicr >> 16) & 127)))
        h->dicr |= 0x80000000u;
    if (!(old >> 31) && (h->dicr >> 31))
        h->irq_status |= 8;
}

int cdrom_read(H *h, uint32_t p, unsigned n, uint32_t *out)
{
    if (p >= 0x1f8010b0u && p <= 0x1f8010b8u && n == 4) {
        Cdrom *cd = state(h);
        if (!cd)
            return 1;
        *out = p == 0x1f8010b0u ? cd->madr : p == 0x1f8010b4u ? cd->bcr : cd->chcr;
        return 1;
    }
    if (p < 0x1f801800u || p > 0x1f801803u)
        return 0;
    Cdrom *cd = state(h);
    if (!cd)
        return 1;
    cdrom_update(h);
    if (n != 1) {
        if (p == 0x1f801802u && n == 2) {
            *out = fifo_byte(cd);
            *out |= (uint32_t)fifo_byte(cd) << 8;
            return 1;
        }
        stop(h, "unsupported CD register access width", p | (n << 28));
        return 1;
    }
    switch (p & 3) {
    case 0: {
        uint8_t s = cd->index;
        if (cd->param_len == 0)
            s |= 0x08;
        if (cd->param_len < 16)
            s |= 0x10;
        if (cd->resp_pos < cd->resp_len)
            s |= 0x20;
        if (cd->fifo_pos < cd->fifo_len)
            s |= 0x40;
        if (cd->busy)
            s |= 0x80;
        *out = s;
        break;
    }
    case 1:
        *out = cd->resp_pos < cd->resp_len ? cd->resp[cd->resp_pos++] : 0;
        break;
    case 2:
        *out = fifo_byte(cd);
        break;
    case 3:
        *out = (cd->index & 1) ? (uint32_t)(cd->int_flag | 0xe0) : (uint32_t)(cd->int_enable | 0xe0);
        break;
    }
    return 1;
}

int cdrom_write(H *h, uint32_t p, unsigned n, uint32_t v)
{
    if (p >= 0x1f8010b0u && p <= 0x1f8010b8u && n == 4) {
        Cdrom *cd = state(h);
        if (!cd)
            return 1;
        if (p == 0x1f8010b0u)
            cd->madr = v & 0xffffffu;
        else if (p == 0x1f8010b4u)
            cd->bcr = v;
        else {
            cd->chcr = v;
            dma3_start(h, cd);
        }
        return 1;
    }
    if (p < 0x1f801800u || p > 0x1f801803u)
        return 0;
    Cdrom *cd = state(h);
    if (!cd)
        return 1;
    if (n != 1) {
        stop(h, "unsupported CD register write width", p | (n << 28));
        return 1;
    }
    cdrom_update(h);
    uint8_t b = (uint8_t)v;
    unsigned reg = p & 3, idx = cd->index;
    if (reg == 0) {
        cd->index = b & 3;
        return 1;
    }
    switch (reg * 4 + idx) {
    case 1 * 4 + 0: /* command */
        execute_command(h, cd, b);
        break;
    case 1 * 4 + 1: /* sound map data out */
    case 1 * 4 + 2: /* sound map coding info */
        break;
    case 1 * 4 + 3:
        cd->volume[2] = b; /* right -> right */
        break;
    case 2 * 4 + 0: /* parameter FIFO */
        if (cd->param_len < 16)
            cd->param[cd->param_len++] = b;
        break;
    case 2 * 4 + 1: /* interrupt enable */
        cd->int_enable = b & 0x1f;
        update_irq(h, cd);
        break;
    case 2 * 4 + 2:
        cd->volume[0] = b; /* left -> left */
        break;
    case 2 * 4 + 3:
        cd->volume[3] = b; /* right -> left */
        break;
    case 3 * 4 + 0: /* request register */
        cd->request = b;
        if (b & 0x80) {
            if (cd->fifo_pos >= cd->fifo_len)
                load_fifo(cd);
        } else {
            cd->fifo_len = cd->fifo_pos = 0;
        }
        break;
    case 3 * 4 + 1: /* interrupt flag acknowledge */
        cd->int_flag &= (uint8_t)~(b & 0x1f);
        if (b & 0x40)
            cd->param_len = 0;
        if (!(cd->int_flag & 7)) {
            cd->resp_len = cd->resp_pos = 0;
        }
        update_irq(h, cd);
        cdrom_update(h);
        break;
    case 3 * 4 + 2:
        cd->volume[1] = b; /* left -> right */
        break;
    case 3 * 4 + 3: /* apply audio volume */
        spu_update(h);
        audio_cd_volume(cd->volume[0], cd->volume[1], cd->volume[2], cd->volume[3]);
        break;
    }
    return 1;
}

#include "qs_cdrom.h"

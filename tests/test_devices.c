/* CD-ROM controller + synthesised ISO9660, SPU voice output, controller
 * word, BIOS C library and heap checks. Usage: test_devices TMPDIR */
#define _POSIX_C_SOURCE 200809L
#include "runtime.h"
#include "audio.h"
#include "pad.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

int bios_libc(H *h, uint32_t fn);
int bios_hle(H *h, uint32_t vector, uint32_t fn);
static H *h;

/* ---------------- CD helpers ---------------- */
static void cw(unsigned idx, unsigned reg, uint8_t v)
{
    writemem(h, 0x1f801800, idx, 1);
    writemem(h, 0x1f801800 + reg, v, 1);
    assert(!h->stopped);
}
static uint8_t cr(unsigned idx, unsigned reg)
{
    writemem(h, 0x1f801800, idx, 1);
    return (uint8_t)readmem(h, 0x1f801800 + reg, 1);
}
static unsigned wait_int(void)
{
    for (int i = 0; i < 20000; i++) {
        unsigned f = cr(1, 3) & 7;
        if (f)
            return f;
        h->steps += 1000;
        cdrom_update(h);
    }
    assert(!"CD interrupt timeout");
    return 0;
}
static void ack(void) { cw(1, 3, 0x07); }
static unsigned command(uint8_t c, const uint8_t *p, unsigned n)
{
    for (unsigned i = 0; i < n; i++)
        cw(0, 2, p[i]);
    cw(0, 1, c);
    unsigned f = wait_int();
    ack();
    return f;
}
static uint8_t bcd(unsigned v) { return (uint8_t)(((v / 10) << 4) | (v % 10)); }
static void read_sector(unsigned lba, uint8_t *out)
{
    unsigned a = lba + 150;
    uint8_t loc[3] = {bcd(a / 75 / 60), bcd(a / 75 % 60), bcd(a % 75)};
    assert(command(0x02, loc, 3) == 3);
    uint8_t mode = 0x80;
    assert(command(0x0e, &mode, 1) == 3);
    assert(command(0x06, NULL, 0) == 3);
    assert(wait_int() == 1);
    cw(0, 3, 0x80); /* BFRD */
    for (int i = 0; i < 2048; i++)
        out[i] = (uint8_t)readmem(h, 0x1f801802, 1);
    ack();
    assert(command(0x09, NULL, 0) == 3);
    assert(wait_int() == 2);
    ack();
}
static unsigned le32(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | (unsigned)p[3] << 24; }
static unsigned find(const uint8_t *dir, const char *name, unsigned *size)
{
    for (unsigned o = 0; o < 2048 && dir[o];) {
        unsigned len = dir[o], nl = dir[o + 32];
        if (nl == strlen(name) && !memcmp(dir + o + 33, name, nl)) {
            if (size)
                *size = le32(dir + o + 10);
            return le32(dir + o + 2);
        }
        o += len;
    }
    return 0;
}

/* ---------------- SPU sink ---------------- */
static int32_t peak;
static uint64_t sunk;
static void sink(const int16_t *f, unsigned n, void *u)
{
    (void)u;
    for (unsigned i = 0; i < n * 2; i++)
        if (abs(f[i]) > peak)
            peak = abs(f[i]);
    sunk += n;
}
static void spu(unsigned off, uint16_t v) { writemem(h, 0x1f801c00 + off, v, 2); assert(!h->stopped); }

static void put_str(uint32_t a, const char *s)
{
    do writemem(h, a++, (uint8_t)*s, 1); while (*s++);
}
static uint32_t call(uint32_t fn, uint32_t a0, uint32_t a1, uint32_t a2)
{
    h->r[4] = a0; h->r[5] = a1; h->r[6] = a2;
    assert(bios_libc(h, fn));
    return h->r[2];
}

int main(int argc, char **argv)
{
    assert(argc == 2);
    char path[4096];
    const char *root = argv[1];
    snprintf(path, sizeof path, "%s/bin", root); mkdir(path, 0755);
    snprintf(path, sizeof path, "%s/bin/game", root); mkdir(path, 0755);
    snprintf(path, sizeof path, "%s/bin/game/startup", root); mkdir(path, 0755);
    snprintf(path, sizeof path, "%s/bin/game/SYSTEM.CNF", root);
    FILE *f = fopen(path, "wb"); assert(f); fputs("BOOT = cdrom:\\SLPS_011.02;1\r\n", f); fclose(f);
    snprintf(path, sizeof path, "%s/bin/game/startup/test.bin", root);
    f = fopen(path, "wb"); assert(f);
    for (int i = 0; i < 5000; i++) fputc((i * 7 + 3) & 255, f);
    fclose(f);
    cdrom_set_root(root);

    h = calloc(1, sizeof *h);
    assert(h);
    h->dpcr = 0x07654321u;
    int groups = 0;

    /* 1. CD: GetStat, PVD, root directory, subdirectory, multi-sector file. */
    assert(command(0x01, NULL, 0) == 3);
    uint8_t s[2048], dir[2048];
    read_sector(16, s);
    assert(s[0] == 1 && !memcmp(s + 1, "CD001", 5) && !memcmp(s + 8, "PLAYSTATION", 11));
    unsigned root_lba = le32(s + 156 + 2);
    read_sector(root_lba, dir);
    unsigned sub = find(dir, "STARTUP", NULL);
    assert(sub && find(dir, "SYSTEM.CNF;1", NULL));
    read_sector(sub, dir);
    unsigned size = 0, lba = find(dir, "TEST.BIN;1", &size);
    assert(lba && size == 5000);
    for (unsigned k = 0; k < 3; k++) {
        read_sector(lba + k, s);
        for (unsigned i = 0; i < 2048 && k * 2048 + i < 5000; i++)
            assert(s[i] == (((k * 2048 + i) * 7 + 3) & 255));
    }
    assert(h->irq_status & 4);
    groups++;

    /* 2. Unknown CD command 00h answers INT5 instead of stopping. */
    assert(command(0x00, NULL, 0) == 5);
    groups++;

    /* 3. SPU: one looping ADPCM block keyed on reaches the output. */
    audio_set_sink(sink, NULL);
    spu(0x1aa, 0xc000 | 0x10);         /* enable, unmute, manual write */
    spu(0x1a6, 0x200);                  /* transfer address 0x1000 */
    spu(0x1a8, 0x0300);                 /* shift 0 filter 0, flags: loop end + repeat */
    for (int i = 0; i < 7; i++) spu(0x1a8, 0x7777);
    spu(0x180, 0x3fff); spu(0x182, 0x3fff);
    spu(0x00, 0x3fff); spu(0x02, 0x3fff); /* voice 0 volume */
    spu(0x04, 0x1000);                  /* pitch 44.1 kHz */
    spu(0x06, 0x200);                   /* start */
    spu(0x0e, 0x200);                   /* repeat */
    spu(0x08, 0x000f);                  /* fastest attack, sustain level max */
    spu(0x0a, 0x0000);
    spu(0x188, 0x0001);                 /* KON voice 0 */
    h->steps += 384 * 4096;
    spu_update(h);
    assert(sunk >= 3072 && peak > 1000);
    groups++;

    /* 4. Controller word (B(15h)): pad 1 START+CROSS, pad 2 absent. */
    uint32_t dest = 0x100000;
    pad_host_set(0, 1, PAD_START | PAD_CROSS);
    pad_host_set(1, 0, 0);
    pad_bios_init2(h, 0x20000001, dest);
    pad_vblank(h);
    assert(readmem(h, dest, 4) == 0xfffff7bfu);
    assert((~readmem(h, dest, 4) & 0xffff) == ((1u << 11) | (1u << 6))); /* libetc PADstart | PADRdown */
    groups++;

    /* Both ports must remain independent, including disconnect/release. */
    pad_host_set(1, 1, PAD_START | PAD_CROSS);
    pad_vblank(h);
    assert(readmem(h, dest, 4) == 0xf7bff7bfu);
    pad_host_set(0, 1, 0);
    pad_vblank(h);
    assert(readmem(h, dest, 4) == 0xf7bfffffu);
    pad_host_set(1, 0, 0);
    pad_vblank(h);
    assert(readmem(h, dest, 4) == 0xffffffffu);
    groups++;

    /* 5. BIOS C library. */
    put_str(0x110000, "\\STARTUP\\FONT.MUF;1");
    assert(call(0x1b, 0x110000, 0, 0) == 19);                     /* strlen */
    assert(call(0x19, 0x111000, 0x110000, 0) == 0x111000);        /* strcpy */
    assert(call(0x17, 0x111000, 0x110000, 0) == 0);               /* strcmp */
    put_str(0x112000, "\\STARTUP\\FONT.MUG");
    assert((int32_t)call(0x17, 0x110000, 0x112000, 0) < 0);
    assert(call(0x18, 0x110000, 0x112000, 16) == 0);              /* strncmp */
    assert(call(0x2b, 0x113000, 0xab, 5) == 0x113000 && readmem(h, 0x113004, 1) == 0xab && readmem(h, 0x113005, 1) == 0);
    assert(call(0x2a, 0x113100, 0x110000, 4) == 0x113100 && readmem(h, 0x113100, 4) == readmem(h, 0x110000, 4));
    assert(call(0x1e, 0x110000, 'F', 0) == 0x110009);             /* strchr */
    assert(call(0x1f, 0x110000, '\\', 0) == 0x110008);            /* strrchr */
    assert(call(0x25, 'a', 0, 0) == 'A' && call(0x26, 'Q', 0, 0) == 'q');
    call(0x30, 1, 0, 0);                                           /* srand(1) */
    assert(call(0x2f, 0, 0, 0) == 16838 && call(0x2f, 0, 0, 0) == 5758);
    groups++;

    /* 6. Heap: InitHeap, malloc, free and reuse, calloc zeroing. */
    call(0x39, 0x180000, 0x10000, 0);
    uint32_t a = call(0x33, 100, 0, 0), b = call(0x33, 200, 0, 0);
    assert(a && b && b >= a + 100 && a >= 0x180000 && b < 0x190000);
    call(0x34, a, 0, 0);
    assert(call(0x33, 64, 0, 0) == a);
    writemem(h, b, 0x55555555, 4);
    call(0x34, b, 0, 0);
    uint32_t c = call(0x37, 4, 8, 0);
    assert(c && readmem(h, c, 4) == 0);
    assert(call(0x33, 0x20000, 0, 0) == 0); /* larger than the heap */
    groups++;

    /* 7. Event table: OpenEvent / EnableEvent / DeliverEvent / TestEvent. */
    h->r[4] = 0xf4000001; h->r[5] = 4; h->r[6] = 0x2000; h->r[7] = 0;
    assert(bios_hle(h, 0xb0, 0x08));
    uint32_t ev = h->r[2];
    assert((ev & 0xffff0000u) == 0xf1000000u);
    h->r[4] = ev; assert(bios_hle(h, 0xb0, 0x0c));
    h->r[4] = ev; assert(bios_hle(h, 0xb0, 0x0b) && h->r[2] == 0);
    h->r[4] = 0xf4000001; h->r[5] = 4; assert(bios_hle(h, 0xb0, 0x07));
    h->r[4] = ev; assert(bios_hle(h, 0xb0, 0x0b) && h->r[2] == 1);
    h->r[4] = ev; assert(bios_hle(h, 0xb0, 0x0b) && h->r[2] == 0);
    groups++;

    /* 8. Krom2RawAdd: glyph pointers for kana/kanji, -1 outside the ROM ranges. */
    {
        uint32_t codes[3] = {0x82a0, 0x889f, 0x9872};
        for (int k = 0; k < 3; k++) {
            h->r[4] = codes[k];
            assert(bios_hle(h, 0xb0, 0x51));
            uint32_t a = h->r[2], bits = 0;
            assert(a != 0xffffffffu && (a >> 24) == 0xbf);
            for (int i = 0; i < 30; i++)
                bits |= readmem(h, a + (uint32_t)i, 1);
            assert(bits && !h->stopped);
        }
        h->r[4] = 0x8140; assert(bios_hle(h, 0xb0, 0x51));
        uint32_t a = h->r[2], bits = 0;
        for (int i = 0; i < 30; i++) bits |= readmem(h, a + (uint32_t)i, 1);
        assert(bits == 0); /* full-width space is blank */
        h->r[4] = 0x9873; assert(bios_hle(h, 0xb0, 0x51) && h->r[2] == 0xffffffffu);
        h->r[4] = 0x8540; assert(bios_hle(h, 0xb0, 0x51) && h->r[2] == 0xffffffffu);
        groups++;
    }

    printf("Device checks passed: %d groups (CD controller reading a synthesised ISO9660 volume: PVD, directories, 3-sector file, IRQ; INT5 on invalid command; SPU ADPCM voice output; B(15h) controller word layout; BIOS string/memory/rand functions; heap allocator; BIOS events; Krom2RawAdd glyphs)\n", groups);
    free(h);
    return 0;
}

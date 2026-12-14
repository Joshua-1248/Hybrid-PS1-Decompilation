/* BIOS A-table C library functions (A(0Ch)..A(39h)), implemented from the
 * documented kernel interface (PSX-SPX "BIOS String Functions", "BIOS
 * Memory Allocation"). Each service reads and writes guest memory only.
 *
 * Documented ROM behaviour is preserved where the title can observe it:
 *  - NULL string arguments return 0 instead of faulting;
 *  - memcpy/memset/memmove return the destination;
 *  - rand() is the ROM's LCG: x = x*41C64E6Dh + 3039h, result (x>>16)&7FFFh.
 * Heap: InitHeap/malloc/free/calloc/realloc use a first-fit list stored in
 * the guest heap region (8-byte headers), not the ROM's allocator layout.
 */
#include "runtime.h"
#include <stdlib.h>
#include <string.h>

static uint32_t arg(H *h, unsigned n) { return n < 4 ? h->r[4 + n] : readmem(h, h->r[29] + 4 * n, 4); }
static uint8_t rb(H *h, uint32_t a) { return (uint8_t)readmem(h, a, 1); }
static void wb(H *h, uint32_t a, uint8_t v) { writemem(h, a, v, 1); }

static uint32_t g_strlen(H *h, uint32_t s)
{
    uint32_t n = 0;
    while (!h->stopped && rb(h, s + n))
        n++;
    return n;
}

static uint32_t rand_seed; /* ROM default seed is 0 until srand() */

/* Heap: [size|used] word, next word reserved; payload follows. */
static uint32_t heap_base, heap_size;
#define HDR 8u
static void heap_init(H *h, uint32_t base, uint32_t size)
{
    heap_base = (base + 7u) & ~7u;
    heap_size = size > (heap_base - base) ? (size - (heap_base - base)) & ~7u : 0;
    if (heap_size >= HDR) {
        writemem(h, heap_base, heap_size, 4); /* one free block */
        writemem(h, heap_base + 4, 0, 4);
    }
}
static uint32_t heap_alloc(H *h, uint32_t n)
{
    if (!heap_size || n == 0)
        return 0;
    n = (n + 7u) & ~7u;
    for (uint32_t p = heap_base; p < heap_base + heap_size && !h->stopped;) {
        uint32_t w = readmem(h, p, 4), sz = w & ~7u;
        if (sz < HDR)
            return 0; /* corrupted heap: report allocation failure */
        if (!(w & 1) && sz >= n + HDR) {
            if (sz >= n + 2 * HDR) {
                writemem(h, p + HDR + n, sz - n - HDR, 4);
                writemem(h, p + HDR + n + 4, 0, 4);
                sz = n + HDR;
            }
            writemem(h, p, sz | 1u, 4);
            return p + HDR;
        }
        p += sz;
    }
    return 0;
}
static void heap_free(H *h, uint32_t a)
{
    if (!a || a < heap_base + HDR || a >= heap_base + heap_size)
        return;
    uint32_t p = a - HDR;
    writemem(h, p, readmem(h, p, 4) & ~1u, 4);
    /* coalesce all adjacent free blocks */
    for (uint32_t q = heap_base; q < heap_base + heap_size;) {
        uint32_t w = readmem(h, q, 4), sz = w & ~7u;
        if (sz < HDR)
            break;
        if (!(w & 1) && q + sz < heap_base + heap_size) {
            uint32_t w2 = readmem(h, q + sz, 4);
            if (!(w2 & 1) && (w2 & ~7u) >= HDR) {
                writemem(h, q, sz + (w2 & ~7u), 4);
                continue;
            }
        }
        q += sz;
    }
}

int bios_libc(H *h, uint32_t fn)
{
    uint32_t a0 = arg(h, 0), a1 = arg(h, 1), a2 = arg(h, 2);
    switch (fn) {
    case 0x0c: case 0x0d: case 0x10: case 0x11: { /* strtoul / strtol / atoi / atol */
        char buf[64];
        uint32_t i = 0;
        if (!a0) { h->r[2] = 0; return 1; }
        while (i < sizeof buf - 1 && (buf[i] = (char)rb(h, a0 + i)))
            i++;
        buf[i] = 0;
        char *end = buf;
        int base = fn >= 0x10 ? 10 : (int)a2;
        long long v = fn == 0x0c ? (long long)strtoul(buf, &end, base) : strtol(buf, &end, base);
        if (fn <= 0x0d && a1)
            writemem(h, a1, a0 + (uint32_t)(end - buf), 4);
        h->r[2] = (uint32_t)v;
        return 1;
    }
    case 0x0e: case 0x0f: /* abs / labs */
        h->r[2] = (int32_t)a0 < 0 ? (uint32_t)-(int32_t)a0 : a0;
        return 1;
    case 0x15: case 0x16: { /* strcat / strncat */
        if (!a0 || !a1) { h->r[2] = 0; return 1; }
        uint32_t d = a0 + g_strlen(h, a0), i = 0;
        for (; (fn == 0x15 || i < a2); i++) {
            uint8_t c = rb(h, a1 + i);
            wb(h, d + i, c);
            if (!c) break;
        }
        if (fn == 0x16 && i == a2) wb(h, d + i, 0);
        h->r[2] = a0;
        return 1;
    }
    case 0x17: case 0x18: { /* strcmp / strncmp */
        if (!a0 || !a1) { h->r[2] = a0 == a1 ? 0 : (a0 ? 1 : (uint32_t)-1); return 1; }
        int r = 0;
        for (uint32_t i = 0; fn == 0x17 || i < a2; i++) {
            uint8_t x = rb(h, a0 + i), y = rb(h, a1 + i);
            if (x != y) { r = (int)x - (int)y; break; }
            if (!x) break;
        }
        h->r[2] = (uint32_t)r;
        return 1;
    }
    case 0x19: case 0x1a: { /* strcpy / strncpy */
        if (!a0 || !a1) { h->r[2] = 0; return 1; }
        uint32_t i = 0;
        for (; fn == 0x19 || i < a2; i++) {
            uint8_t c = rb(h, a1 + i);
            wb(h, a0 + i, c);
            if (!c) { i++; break; }
        }
        if (fn == 0x1a) for (; i < a2; i++) wb(h, a0 + i, 0);
        h->r[2] = a0;
        return 1;
    }
    case 0x1b: /* strlen */
        h->r[2] = a0 ? g_strlen(h, a0) : 0;
        return 1;
    case 0x1c: case 0x1e: case 0x1d: case 0x1f: { /* index/strchr, rindex/strrchr */
        uint32_t found = 0;
        if (a0) for (uint32_t i = 0;; i++) {
            uint8_t c = rb(h, a0 + i);
            if (c == (uint8_t)a1) { found = a0 + i; if (fn == 0x1c || fn == 0x1e) break; }
            if (!c) break;
        }
        h->r[2] = found;
        return 1;
    }
    case 0x24: { /* strstr */
        uint32_t r = 0, n = a1 ? g_strlen(h, a1) : 0;
        if (a0 && a1) for (uint32_t i = 0; rb(h, a0 + i) || n == 0; i++) {
            uint32_t k = 0;
            while (k < n && rb(h, a0 + i + k) == rb(h, a1 + k)) k++;
            if (k == n) { r = a0 + i; break; }
        }
        h->r[2] = r;
        return 1;
    }
    case 0x25: h->r[2] = (a0 & 0xff) >= 'a' && (a0 & 0xff) <= 'z' ? (a0 & 0xff) - 32 : (a0 & 0xff); return 1;
    case 0x26: h->r[2] = (a0 & 0xff) >= 'A' && (a0 & 0xff) <= 'Z' ? (a0 & 0xff) + 32 : (a0 & 0xff); return 1;
    case 0x27: /* bcopy(src, dst, len) */
        for (uint32_t i = 0; i < a2 && (int32_t)a2 > 0; i++) wb(h, a1 + i, rb(h, a0 + i));
        return 1;
    case 0x28: /* bzero(dst, len) */
        for (uint32_t i = 0; (int32_t)a1 > 0 && i < a1; i++) wb(h, a0 + i, 0);
        return 1;
    case 0x29: case 0x2d: { /* bcmp / memcmp */
        int r = 0;
        for (uint32_t i = 0; (int32_t)a2 > 0 && i < a2; i++) {
            uint8_t x = rb(h, a0 + i), y = rb(h, a1 + i);
            if (x != y) { r = (int)x - (int)y; break; }
        }
        h->r[2] = (uint32_t)r;
        return 1;
    }
    case 0x2a: { /* memcpy(dst, src, len) */
        uint8_t *d = ram_ptr(h, a0, a2), *s = ram_ptr(h, a1, a2);
        if (!a0 || (int32_t)a2 <= 0) { h->r[2] = 0; return 1; }
        if (d && s) { pc_vertex_invalidate(h,a0,a2);memmove(d, s, a2); }
        else for (uint32_t i = 0; i < a2; i++) wb(h, a0 + i, rb(h, a1 + i));
        h->r[2] = a0;
        return 1;
    }
    case 0x2b: { /* memset(dst, c, len) */
        uint8_t *d = ram_ptr(h, a0, a2);
        if (!a0 || (int32_t)a2 <= 0) { h->r[2] = 0; return 1; }
        if (d) {pc_vertex_invalidate(h,a0,a2);memset(d, (int)(a1 & 0xff), a2);}
        else for (uint32_t i = 0; i < a2; i++) wb(h, a0 + i, (uint8_t)a1);
        h->r[2] = a0;
        return 1;
    }
    case 0x2c: { /* memmove */
        if (!a0 || (int32_t)a2 <= 0) { h->r[2] = 0; return 1; }
        uint8_t *d = ram_ptr(h, a0, a2), *s = ram_ptr(h, a1, a2);
        if (d && s) { pc_vertex_invalidate(h,a0,a2);memmove(d, s, a2); }
        else if (a0 < a1) for (uint32_t i = 0; i < a2; i++) wb(h, a0 + i, rb(h, a1 + i));
        else for (uint32_t i = a2; i-- > 0;) wb(h, a0 + i, rb(h, a1 + i));
        h->r[2] = a0;
        return 1;
    }
    case 0x2e: { /* memchr */
        uint32_t r = 0;
        for (uint32_t i = 0; a0 && (int32_t)a2 > 0 && i < a2; i++)
            if (rb(h, a0 + i) == (uint8_t)a1) { r = a0 + i; break; }
        h->r[2] = r;
        return 1;
    }
    case 0x2f: /* rand */
        rand_seed = rand_seed * 0x41c64e6du + 0x3039u;
        h->r[2] = (rand_seed >> 16) & 0x7fffu;
        return 1;
    case 0x30: /* srand */
        rand_seed = a0;
        return 1;
    case 0x33: h->r[2] = heap_alloc(h, a0); return 1;                 /* malloc */
    case 0x34: heap_free(h, a0); return 1;                            /* free */
    case 0x37: {                                                      /* calloc */
        uint32_t n = a0 * a1, p = heap_alloc(h, n);
        for (uint32_t i = 0; p && i < n; i++) wb(h, p + i, 0);
        h->r[2] = p;
        return 1;
    }
    case 0x38: { /* realloc(old, size) */
        if (!a0) { h->r[2] = heap_alloc(h, a1); return 1; }
        if (!a1) { heap_free(h, a0); h->r[2] = 0; return 1; }
        uint32_t old = (readmem(h, a0 - HDR, 4) & ~7u) - HDR, p = heap_alloc(h, a1);
        for (uint32_t i = 0; p && i < old && i < a1; i++) wb(h, p + i, rb(h, a0 + i));
        if (p) heap_free(h, a0);
        h->r[2] = p;
        return 1;
    }
    case 0x39: heap_init(h, a0, a1); return 1;                        /* InitHeap */
    case 0x44: return 1;                                              /* FlushCache: no I-cache model */
    }
    return 0;
}

#include "qs_bios_libc.h"

/* GPU rasterizer checks against hand-computed PSX-SPX semantics. */
#include "runtime.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define GP0 0x1f801810u
#define GP1 0x1f801814u
static H *h;
static void g0(uint32_t v) { writemem(h, GP0, v, 4); assert(!h->stopped); }
static void g1(uint32_t v) { writemem(h, GP1, v, 4); assert(!h->stopped); }
static uint16_t px(int x, int y) { return h->vram[y * 1024 + x]; }
static void clear(void)
{
    memset(h->vram, 0, sizeof h->vram);
    g0(0xe3000000);               /* draw area 0,0 */
    g0(0xe4000000 | (511u << 10) | 1023u); /* to 1023,511 */
    g0(0xe5000000);               /* offset 0 */
    g0(0xe1000000);
    g0(0xe2000000);
    g0(0xe6000000);
}
static int count(int x0, int y0, int x1, int y1)
{
    int n = 0;
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++)
            n += px(x, y) != 0;
    return n;
}
static uint32_t xy(int x, int y) { return ((uint32_t)(y & 0x7ff) << 16) | (uint32_t)(x & 0x7ff); }

int main(void)
{
    h = calloc(1, sizeof *h);
    assert(h);
    gpu_reset(h);
    int checks = 0;

    /* 1. Flat triangle and the top-left rule: (0,0),(4,0),(0,4) covers x+y<4. */
    clear();
    g0(0x200000ff); g0(xy(0, 0)); g0(xy(4, 0)); g0(xy(0, 4));
    assert(count(0, 0, 8, 8) == 10);
    for (int y = 0; y < 4; y++)
        for (int x = 0; x < 4; x++)
            assert((px(x, y) != 0) == (x + y < 4));
    assert(px(0, 0) == 31); /* red 0xff -> 31 */
    checks++;

    /* 2. Flat quad (0,0),(4,0),(0,4),(4,4) covers exactly 4x4, no seam overlap. */
    clear();
    g0(0x2800ff00); g0(xy(0, 0)); g0(xy(4, 0)); g0(xy(0, 4)); g0(xy(4, 4));
    assert(count(0, 0, 8, 8) == 16 && px(3, 3) == (31 << 5) && px(4, 4) == 0);
    checks++;

    /* 3. Drawing offset and drawing-area clip. */
    clear();
    g0(0xe5000000 | (10u << 11) | 20u); /* offset x=20 y=10 */
    g0(0xe3000000 | (10u << 10) | 21u); /* clip x>=21 y>=10 */
    g0(0x60ffffff); g0(xy(0, 0)); g0(0x00040004);
    assert(count(0, 0, 40, 40) == 3 * 4 && px(20, 10) == 0 && px(21, 10) == 0x7fff && px(23, 13) == 0x7fff);
    checks++;

    /* 4. Gouraud: vertex colours land at the vertices of a large triangle. */
    clear();
    g0(0x300000f8); g0(xy(0, 0)); g0(0x0000f800); g0(xy(200, 0)); g0(0x00f80000); g0(xy(0, 200));
    assert(px(0, 0) == 31);
    uint16_t c = px(1, 1);
    assert((c & 31) >= 29 && ((c >> 5) & 31) <= 2 && ((c >> 10) & 31) <= 2);
    c = px(197, 1); /* near green vertex */
    assert(((c >> 5) & 31) >= 28);
    checks++;

    /* 5. 4-bit textured rectangle with CLUT, transparent index 0, raw texture. */
    clear();
    for (int i = 0; i < 16; i++)
        h->vram[480 * 1024 + 256 + i] = (uint16_t)(i ? (i | 0x0400) : 0); /* CLUT at (256,480) */
    h->vram[0 * 1024 + 640] = 0x3210; /* texpage x=640 (10*64): texels 0,1,2,3 */
    g0(0xe100000a);                   /* texpage 10, 4-bit */
    g0(0x65000000); g0(xy(100, 100)); g0(((uint32_t)((480 << 6) | (256 / 16)) << 16) | 0); g0(0x00010004);
    assert(px(100, 100) == 0 && px(101, 100) == 0x0401 && px(102, 100) == 0x0402 && px(103, 100) == 0x0403);
    checks++;

    /* 6. Modulated 15-bit texture: colour 0x80 is neutral, 0x40 halves. */
    clear();
    h->vram[0 * 1024 + 128] = 0x001e; /* red 30 at texpage x=128 */
    g0(0xe1000102);                   /* texpage 2 (x=128), 15-bit */
    g0(0x64000080 | 0x8080); g0(xy(10, 10)); g0(0); g0(0x00010001);
    assert(px(10, 10) == 30);
    g0(0x64404040); g0(xy(11, 10)); g0(0); g0(0x00010001);
    assert(px(11, 10) == 15);
    checks++;

    /* 7. Semi-transparency equations (mode in E1 bits 5-6). */
    for (int mode = 0; mode < 4; mode++) {
        clear();
        h->vram[50 * 1024 + 50] = 16 | (16 << 5) | (16 << 10);
        g0(0xe1000000 | (uint32_t)(mode << 5));
        g0(0x6a404040); /* 1x1 semi rect, 0x40 each -> 8 */
        g0(xy(50, 50));
        uint16_t p = px(50, 50) & 31;
        int want = mode == 0 ? 12 : mode == 1 ? 24 : mode == 2 ? 8 : 18;
        assert(p == want);
    }
    checks++;

    /* 8. Mask set and mask check. */
    clear();
    g0(0xe6000001);
    g0(0x680000ff); g0(xy(5, 5));
    assert(px(5, 5) == (31 | 0x8000));
    g0(0xe6000002);
    g0(0x6800ff00); g0(xy(5, 5));
    assert(px(5, 5) == (31 | 0x8000));
    checks++;

    /* 9. Lines include both end points; polyline stops at 5xxx5xxx. */
    clear();
    g0(0x400000ff); g0(xy(0, 0)); g0(xy(5, 0));
    assert(count(0, 0, 10, 0) == 6);
    clear();
    g0(0x4800ff00); g0(xy(0, 20)); g0(xy(4, 20)); g0(xy(4, 24)); g0(0x55555555);
    assert(count(0, 20, 10, 30) == 9 && !h->gpu_need);
    g0(0x680000ff); g0(xy(9, 9)); /* the next command parses normally */
    assert(px(9, 9) == 31);
    checks++;

    /* 10. VRAM-to-VRAM copy. */
    clear();
    h->vram[300 * 1024 + 300] = 0x1234;
    h->vram[300 * 1024 + 301] = 0x5678;
    g0(0x80000000); g0(xy(300, 300)); g0(xy(400, 310)); g0(0x00010002);
    assert(px(400, 310) == 0x1234 && px(401, 310) == 0x5678);
    checks++;

    /* 11. Dithering applies to Gouraud polygons only when E1 bit 9 is set. */
    clear();
    g0(0xe1000200);
    g0(0x38202020); g0(xy(0, 0)); g0(0x202020); g0(xy(8, 0)); g0(0x202020); g0(xy(0, 8)); g0(0x202020); g0(xy(8, 8));
    assert((px(0, 0) & 31) == 3 && (px(1, 0) & 31) == 4); /* 32-4=28>>3=3, 32+0=32>>3=4 */
    checks++;

    /* 12. Cull: vertex distance >= 1024 draws nothing. */
    clear();
    g0(0x200000ff); g0(xy(-512, 0)); g0(xy(600, 0)); g0(xy(0, 10));
    assert(count(0, 0, 1023, 20) == 0);
    checks++;

    /* 13. Display output: 15-bit and 24-bit conversion. */
    clear();
    g1(0x08000001);                     /* 320 wide, 15-bit */
    g1(0x05000000);
    g1(0x07040010);                     /* lines 16..256 */
    g1(0x03000000);                     /* display on */
    h->vram[0] = 31;
    static uint32_t out[640 * 480];
    int w, ht;
    assert(gpu_frame(h, out, &w, &ht) == 1 && w == 320 && ht == 240 && out[0] == 0xff0000);
    g1(0x08000011);                     /* 24-bit */
    h->vram[0] = 0x2211; h->vram[1] = 0x4433;
    assert(gpu_frame(h, out, &w, &ht) == 1 && out[0] == 0x112233 && (out[1] >> 16) == 0x44);
    g1(0x03000001);
    assert(gpu_frame(h, out, &w, &ht) == 0 && out[0] == 0);
    checks++;

    /* 14. Textured polygon updates the texpage in GPUSTAT; invalid GP0 stops. */
    clear();
    g0(0x2c808080); g0(xy(0, 0)); g0(0); g0(xy(4, 0)); g0((0x1a5u << 16)); g0(xy(0, 4)); g0(0); g0(xy(4, 4)); g0(0);
    assert((readmem(h, GP1, 4) & 0x1ff) == 0x1a5);
    writemem(h, GP0, 0xf0000000, 4);
    assert(h->stopped);
    checks++;

    printf("GPU rasterizer checks passed: %d groups (top-left fill, quads, offset/clip, Gouraud, 4-bit CLUT textures, modulation, 4 blend modes, mask, lines/polylines, VRAM copy, dither, cull, 15/24-bit output, texpage/invalid command)\n", checks);
    free(h);
    return 0;
}

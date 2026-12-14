/* GTE command checks with hand-computed PSX-SPX results. */
#include "runtime.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static H *h;
static void cw(unsigned r, uint32_t v) { gte_write(h, r, 1, v); }
static void dw(unsigned r, uint32_t v) { gte_write(h, r, 0, v); }
static uint32_t dr(unsigned r) { return gte_read(h, r, 0); }
static uint32_t flag(void) { return gte_read(h, 31, 1); }
static uint32_t cmd(unsigned op, int sf, int lm, unsigned mx, unsigned v, unsigned cv)
{
    return op | ((uint32_t)sf << 19) | ((uint32_t)lm << 10) | (mx << 17) | (v << 15) | (cv << 13);
}
static void identity(unsigned base)
{
    cw(base + 0, 0x1000);       /* 11=1.0, 12=0 */
    cw(base + 1, 0);            /* 13, 21 */
    cw(base + 2, 0x1000);       /* 22, 23 */
    cw(base + 3, 0);            /* 31, 32 */
    cw(base + 4, 0x1000);       /* 33 */
}

int main(void)
{
    h = calloc(1, sizeof *h);
    assert(h);
    int groups = 0;

    /* RTPS: identity rotation, TRZ=1000, H=1000, offsets (160,120).
     * H/SZ3 = 1.0 exactly through the UNR path -> SX=260, SY=170. */
    identity(0);
    cw(5, 0); cw(6, 0); cw(7, 1000);
    cw(24, 160u << 16); cw(25, 120u << 16); cw(26, 1000);
    cw(27, (uint32_t)-100); cw(28, 0x800000);
    dw(0, (50u << 16) | 100u); dw(1, 0);
    gte_cmd(h, cmd(0x01, 1, 0, 0, 0, 0));
    assert(dr(9) == 100 && dr(10) == 50 && dr(11) == 1000);
    assert(dr(19) == 1000);
    assert(dr(14) == ((170u << 16) | 260u));
    assert(flag() == 0);
    /* Depth cue: MAC0 = 0x10000*DQA + DQB, IR0 = MAC0>>12 */
    assert((int32_t)dr(24) == -6553600 + 0x800000 && dr(8) == (uint32_t)((-6553600 + 0x800000) >> 12));
    groups++;

    /* RTPT pushes three SXY / SZ entries in order. */
    dw(2, (10u << 16) | 20u); dw(3, 0);
    dw(4, (uint32_t)((uint16_t)-10 << 16) | (uint16_t)-20); dw(5, 0);
    gte_cmd(h, cmd(0x30, 1, 0, 0, 0, 0));
    assert(dr(12) == ((170u << 16) | 260u) && dr(13) == ((130u << 16) | 180u) && dr(14) == ((110u << 16) | 140u));
    assert(dr(17) == 1000 && dr(18) == 1000 && dr(19) == 1000);
    groups++;

    /* Divide overflow: SZ3 <= H/2 gives 1FFFFh and FLAG bits 17 and 31; SX saturates. */
    cw(7, 100);
    dw(0, (0u << 16) | 1000u);
    gte_cmd(h, cmd(0x01, 1, 0, 0, 0, 0));
    assert(flag() & (1u << 17) && flag() & 0x80000000u);
    assert((int16_t)dr(14) == 0x3ff && (flag() & (1u << 14)));
    groups++;

    /* MVMVA: RT*V0 + TR (sf=1), and the far-colour bug for cv=2. */
    cw(5, 7); cw(6, 8); cw(7, 9);
    dw(0, (3u << 16) | 2u); dw(1, 4);
    gte_cmd(h, cmd(0x12, 1, 0, 0, 0, 0));
    assert(dr(25) == 9 && dr(26) == 11 && dr(27) == 13 && dr(9) == 9);
    cw(21, 1000); cw(22, 1000); cw(23, 1000);
    gte_cmd(h, cmd(0x12, 1, 0, 0, 0, 2));
    /* identity: column 1 (with FC) discarded -> MAC1 = 0*Vy + 0*Vz = 0; MAC2 = 1*Vy = 3; MAC3 = Vz = 4 */
    assert(dr(25) == 0 && dr(26) == 3 && dr(27) == 4);
    groups++;

    /* IR saturation with lm, MAC overflow flags. */
    dw(9, 0x7000); dw(10, 0x7000); dw(11, 0x7000);
    gte_cmd(h, cmd(0x28, 0, 0, 0, 0, 0)); /* SQR sf=0: MAC = IR^2 = 0x31000000 */
    assert(dr(25) == 0x31000000u && dr(9) == 0x7fff && (flag() & (1u << 24)) && (flag() & 0x80000000u));
    dw(9, (uint32_t)-5); dw(10, 0); dw(11, 0);
    dw(8, 0x1000); /* IR0 = 1.0 */
    gte_cmd(h, cmd(0x3d, 0, 1, 0, 0, 0)); /* GPF lm=1, IR0 = 0x1000 */
    assert((int32_t)dr(25) == -5 * 0x1000 && dr(9) == 0 && (flag() & (1u << 24)));
    groups++;

    /* AVSZ3 / AVSZ4 with OTZ saturation. */
    dw(16, 100); dw(17, 200); dw(18, 300); dw(19, 400);
    cw(29, 0x155); cw(30, 0x100);
    gte_cmd(h, cmd(0x2d, 0, 0, 0, 0, 0));
    assert(dr(24) == 0x155u * 900u && dr(7) == (0x155u * 900u) >> 12);
    gte_cmd(h, cmd(0x2e, 0, 0, 0, 0, 0));
    assert(dr(24) == 0x100u * 1000u && dr(7) == (0x100u * 1000u) >> 12);
    cw(29, 0x7fff);
    dw(17, 0xffff); dw(18, 0xffff); dw(19, 0xffff);
    gte_cmd(h, cmd(0x2d, 0, 0, 0, 0, 0));
    assert(dr(7) == 0xffff && (flag() & (1u << 18)));
    groups++;

    /* DPCS with IR0=0 returns RGBC unchanged; with IR0=1000h returns FC. */
    dw(6, 0x12406080);
    dw(8, 0);
    cw(21, 0x10); cw(22, 0x20); cw(23, 0x30);
    gte_cmd(h, cmd(0x10, 1, 0, 0, 0, 0));
    assert(dr(22) == 0x12406080u);
    dw(8, 0x1000);
    gte_cmd(h, cmd(0x10, 1, 0, 0, 0, 0));
    assert(dr(22) == 0x12030201u);
    groups++;

    /* NCS: light matrix identity, colour matrix identity, BK 0:
     * normal (0x800,0,0) -> IR1 = 0x800 -> MAC1 = 0x800, colour R = 0x800>>4 = 0x80. */
    identity(8);
    identity(16);
    cw(13, 0); cw(14, 0); cw(15, 0);
    dw(6, 0xaa000000);
    dw(0, 0x800); dw(1, 0);
    gte_cmd(h, cmd(0x1e, 1, 1, 0, 0, 0));
    assert(dr(22) == 0xaa000080u && dr(9) == 0x800);
    /* NCCS with RGBC red 0x80: MAC1 = (0x80*0x800)<<4 >> 12 = 0x400, R = 0x40 */
    dw(6, 0x00000080);
    gte_cmd(h, cmd(0x1b, 1, 1, 0, 0, 0));
    assert((dr(22) & 0xff) == 0x40);
    groups++;

    /* Undocumented opcode stops explicitly. */
    gte_cmd(h, 0x02);
    assert(h->stopped);
    groups++;

    printf("GTE command checks passed: %d groups (RTPS projection and depth cue, RTPT FIFO order, divide overflow and SX clamp, MVMVA with FC bug, SQR/GPF saturation and MAC flags, AVSZ3/4 and OTZ clamp, DPCS interpolation ends, NCS/NCCS lighting, undocumented opcode stop)\n", groups);
    free(h);
    return 0;
}

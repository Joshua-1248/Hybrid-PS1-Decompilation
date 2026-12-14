#ifndef HYBRID_SPU_VOLUME_H
#define HYBRID_SPU_VOLUME_H
/* PSX-SPX volume sweep hardware model. Q15 gain, fractional rate clock.
 * Behavior cross-checked with DuckStation's SPU volume envelope. */
typedef struct { int16_t level; uint16_t clock; uint8_t active; uint8_t reserved[3]; } SpuGain;
static int16_t spu_fixed_gain(uint16_t reg) { return (int16_t)(reg << 1); }
static unsigned spu_gain_increment(unsigned rate)
{
    if (rate == 127) return 0;
    unsigned shift = rate >> 2;
    unsigned inc = shift > 11 ? 32768u >> (shift - 11) : 32768u;
    return inc ? inc : 1;
}
static void spu_gain_write(SpuGain *g, uint16_t reg)
{
    g->clock = 0;
    g->active = (reg & 0x8000u) && spu_gain_increment(reg & 127u);
    if (!(reg & 0x8000u)) g->level = spu_fixed_gain(reg);
}
static void spu_gain_tick(SpuGain *g, uint16_t reg)
{
    if (!g->active) return;
    unsigned rate = reg & 127u, shift = rate >> 2;
    unsigned inc = spu_gain_increment(rate);
    int down = !!(reg & 0x2000u), neg = !!(reg & 0x1000u), exp = !!(reg & 0x4000u);
    int32_t step = 7 - (int)(rate & 3u);
    if ((down != neg) || (down && exp)) step = -step - 1;
    if (shift < 11) step *= 1 << (11 - shift);
    if (exp && down) step = (step * g->level) >> 15;
    if (exp && !down && g->level >= 0x6000) {
        if (rate < 40) step >>= 2;
        else if (rate < 44) { step >>= 1; inc >>= 1; }
        else inc >>= 2;
    }
    unsigned elapsed = g->clock + inc;
    if (elapsed < 32768u) { g->clock = (uint16_t)elapsed; return; }
    g->clock = 0;
    int32_t level = g->level + step;
    if (!down) {
        if (level > 32767) level = 32767;
        if (level < -32768) level = -32768;
        g->active = level != (step < 0 ? -32768 : 32767);
    } else if (neg && (!exp || g->level < 0)) {
        if (level > 0) level = 0;
        if (level < -32768) level = -32768;
        g->active = level < 0 && step != 0;
    } else {
        if (level < 0) level = 0;
        g->active = level > 0;
    }
    g->level = (int16_t)level;
}
#endif

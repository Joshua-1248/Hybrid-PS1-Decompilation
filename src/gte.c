/* Geometry Transformation Engine (COP2).
 *
 * Implemented from the PSX-SPX "Geometry Transformation Engine (GTE)"
 * chapter: register widths and sign rules, FLAG bits, the SXY/SZ/RGB FIFOs,
 * 44-bit MAC1-3 overflow checks at every accumulation step, IR saturation
 * (including the RTPS/RTPT IR3 flag quirk and the MVMVA far-colour bug),
 * the UNR reciprocal used for perspective division, and all 22 documented
 * commands. Commands outside that list stop explicitly.
 *
 * Each command also charges its documented cycle count to the step counter
 * (one step is about two CPU clocks), so frame timing keeps GTE cost.
 */
#include "render_distance.h"
#include "geometry_projection.h"
#include "runtime.h"
#include "pc_options.h"
#include <limits.h>

static int32_t s16(uint32_t v) { return (int16_t)v; }
/* Host count-leading-zero instruction where available. Never call the
 * compiler builtin with zero; portable C fallback retains the same count. */
static unsigned leading_zeroes32(uint32_t v)
{
    if (!v) return 32;
#if defined(__GNUC__) || defined(__clang__)
    return (unsigned)__builtin_clz(v);
#else
    unsigned n = 0;
    while (!(v & 0x80000000u)) { v <<= 1; ++n; }
    return n;
#endif
}
static uint32_t flags(uint32_t v)
{
    v &= 0x7ffff000u;
    return v | ((v & 0x7f87e000u) ? 0x80000000u : 0);
}
static unsigned clamp5(int32_t v) { return v < 0 ? 0 : v > 31 ? 31 : (unsigned)v; }

uint32_t gte_read(H *h, unsigned r, int ctrl)
{
    if (ctrl)
        return h->gte_ctrl[r];
    uint32_t *d = h->gte_data;
    if (r == 15)
        return d[14];
    if (r == 28 || r == 29)
        return clamp5(s16(d[9]) >> 7) | (clamp5(s16(d[10]) >> 7) << 5) | (clamp5(s16(d[11]) >> 7) << 10);
    return d[r];
}

void gte_write(H *h, unsigned r, int ctrl, uint32_t v)
{
    if (h->stopped)
        return;
    if (ctrl) {
        if (r == 4 || r == 12 || r == 20 || r == 26 || r == 27 || r == 29 || r == 30)
            v = (uint32_t)s16(v);
        if (r == 31)
            v = flags(v);
        h->gte_ctrl[r] = v;
        return;
    }
    uint32_t *d = h->gte_data;
    if(r>=12&&r<=14)h->pc_sxy[r-12].invz=0;
    if (r == 15) {
        h->pc_sxy[0]=h->pc_sxy[1];h->pc_sxy[1]=h->pc_sxy[2];h->pc_sxy[2].invz=0;
        d[12] = d[13];
        d[13] = d[14];
        d[14] = v;
        return;
    }
    if (r == 28) {
        d[9] = (v & 31) << 7;
        d[10] = ((v >> 5) & 31) << 7;
        d[11] = ((v >> 10) & 31) << 7;
        return;
    }
    if (r == 29 || r == 31)
        return;
    if (r == 30) {
        d[30] = v;
        uint32_t x = (v >> 31) ? ~v : v;
        d[31] = leading_zeroes32(x);
        return;
    }
    if(r==8)v=pc_distance_ir0(h,v);
    if (r == 1 || r == 3 || r == 5 || (r >= 8 && r <= 11))
        v = (uint32_t)s16(v);
    if (r == 7 || (r >= 16 && r <= 19))
        v &= 0xffffu;
    d[r] = v;
}

/* ------------------------------------------------------------------ */
/* Command helpers                                                    */

#define D (h->gte_data)
#define C (h->gte_ctrl)
#define FLAG (h->gte_ctrl[31])

static int32_t ir(H *h, int i) { return (int16_t)D[8 + i]; } /* i: 0=IR0, 1..3 */
static int32_t vx(H *h, int v) { return (int16_t)D[2 * v]; }
static int32_t vy(H *h, int v) { return (int16_t)(D[2 * v] >> 16); }
static int32_t vz(H *h, int v) { return (int16_t)D[2 * v + 1]; }
/* 3x3 matrix element (row, col) stored as 16-bit pairs from control base. */
static int32_t mel(H *h, unsigned base, int row, int col)
{
    unsigned k = (unsigned)(row * 3 + col);
    return (int16_t)(C[base + k / 2] >> (16 * (k & 1)));
}

static const uint32_t MAC_POS[4] = {1u << 16, 1u << 30, 1u << 29, 1u << 28};
static const uint32_t MAC_NEG[4] = {1u << 15, 1u << 27, 1u << 26, 1u << 25};

/* MAC1-3 are 44-bit accumulators: flag and wrap after every addition. */
static void mac_check(H *h, int i, int64_t v)
{
    if (v > 0x7ffffffffffLL)
        FLAG |= MAC_POS[i];
    else if (v < -0x80000000000LL)
        FLAG |= MAC_NEG[i];
}
static int64_t mac_ext(H *h, int i, int64_t v)
{
    mac_check(h, i, v);
    return (int64_t)((uint64_t)v << 20) >> 20;
}

static inline int32_t clamp_ir(H *h, int i, int64_t v, int lm)
{
    int64_t lo = lm ? 0 : -0x8000;
    if (v < lo) {
        v = lo;
        FLAG |= 1u << (25 - i);
    } else if (v > 0x7fff) {
        v = 0x7fff;
        FLAG |= 1u << (25 - i);
    }
    return (int32_t)v;
}
static void set_ir(H *h, int i, int64_t v, int lm)
{
    D[8 + i] = (uint32_t)clamp_ir(h, i, v, lm);
}

/* Truncate (44-bit check), shift by sf*12, store MAC i, saturate IR i. */
/* Caller has proved the 44-bit range or already accumulated its flags. */
static inline int64_t set_mac_ir_bounded(H *h, int i, int64_t v, int shift, int lm)
{
    int64_t m = v >> shift;
    D[24 + i] = (uint32_t)(int32_t)m;
    set_ir(h, i, (int32_t)m, lm);
    return m;
}
static int64_t set_mac_ir(H *h, int i, int64_t v, int shift, int lm)
{
    mac_check(h, i, v);
    return set_mac_ir_bounded(h, i, v, shift, lm);
}

static void set_mac0(H *h, int64_t v)
{
    if (v > INT32_MAX)
        FLAG |= MAC_POS[0];
    else if (v < INT32_MIN)
        FLAG |= MAC_NEG[0];
    D[24] = (uint32_t)(int32_t)v;
}

static void set_ir0(H *h, int64_t v)
{
    if (v < 0) {
        v = 0;
        FLAG |= 1u << 12;
    } else if (v > 0x1000) {
        v = 0x1000;
        FLAG |= 1u << 12;
    }
    D[8] = (uint32_t)v;
}

static void push_sz(H *h, int64_t z)
{
    if (z < 0) {
        z = 0;
        FLAG |= 1u << 18;
    } else if (z > 0xffff) {
        z = 0xffff;
        FLAG |= 1u << 18;
    }
    D[16] = D[17];
    D[17] = D[18];
    D[18] = D[19];
    D[19] = (uint32_t)z;
}

static void push_sxy(H *h, int64_t x, int64_t y)
{
    if (x < -0x400) {
        x = -0x400;
        FLAG |= 1u << 14;
    } else if (x > 0x3ff) {
        x = 0x3ff;
        FLAG |= 1u << 14;
    }
    if (y < -0x400) {
        y = -0x400;
        FLAG |= 1u << 13;
    } else if (y > 0x3ff) {
        y = 0x3ff;
        FLAG |= 1u << 13;
    }
    D[12] = D[13];
    D[13] = D[14];
    D[14] = ((uint32_t)(uint16_t)x) | ((uint32_t)(uint16_t)y << 16);
}

static uint32_t col_sat(H *h, int32_t v, int bit)
{
    if (v < 0) {
        FLAG |= 1u << bit;
        return 0;
    }
    if (v > 255) {
        FLAG |= 1u << bit;
        return 255;
    }
    return (uint32_t)v;
}

/* Colour FIFO: RGB = MAC/16 saturated, code byte from RGBC. */
static void push_color(H *h)
{
    uint32_t r = col_sat(h, (int32_t)D[25] >> 4, 21);
    uint32_t g = col_sat(h, (int32_t)D[26] >> 4, 20);
    uint32_t b = col_sat(h, (int32_t)D[27] >> 4, 19);
    D[20] = D[21];
    D[21] = D[22];
    D[22] = r | (g << 8) | (b << 16) | (D[6] & 0xff000000u);
}

/* Unsigned Newton-Raphson reciprocal (PSX-SPX "GTE Division Inaccuracy"). */
static uint32_t unr_reciprocal[32768];
static int unr_ready;
static void unr_init(void)
{
    /* R155: the two Newton refinements depend only on the normalized
     * denominator. Precompute the exact integer multiplier once; the
     * guest overflow check and final rounded numerator product stay intact. */
    uint8_t table[257];
    for (int i = 0; i < 257; i++) {
        int v = (0x40000 / (i + 0x100) + 1) / 2 - 0x101;
        table[i] = (uint8_t)(v < 0 ? 0 : v);
    }
    for (uint32_t d = 0x8000; d <= 0xffff; ++d) {
        uint32_t u = table[(d - 0x7fc0) >> 7] + 0x101u;
        uint32_t r = (uint32_t)((0x2000080u - (uint64_t)d * u) >> 8);
        unr_reciprocal[d - 0x8000] = (uint32_t)((0x80u + (uint64_t)r * u) >> 8);
    }
    unr_ready = 1;
}
static uint32_t gte_divide(H *h, uint32_t num, uint32_t den)
{
    if (num >= den * 2u) {
        FLAG |= 1u << 17;
        return 0x1ffff;
    }
    if (!unr_ready)
        unr_init();
    /* The overflow check above excludes zero; SZ3 is a 16-bit value. */
    unsigned z = leading_zeroes32(den) - 16;
    uint64_t n = (uint64_t)num << z;
    uint32_t d = unr_reciprocal[(den << z) - 0x8000];
    uint64_t q = (n * d + 0x8000u) >> 16;
    return q > 0x1ffff ? 0x1ffff : (uint32_t)q;
}

/* R155: every signed 16-bit product has magnitude <= 2^30.
 * If |T| <= 2^31-786433, even the largest possible three-product sum
 * remains inside the signed 44-bit accumulator. In that common case
 * no intermediate or final wrap or overflow flag is possible. Keep the exact
 * per-addition fallback at the extreme control-register boundaries. */
static inline int64_t translated_dot(H *h, unsigned mb, int i, int64_t t,
                                     int32_t x, int32_t y, int32_t z)
{
    int64_t a = t * 4096 + (int64_t)(mel(h, mb, i, 0) * x);
    int64_t b = (int64_t)(mel(h, mb, i, 1) * y);
    int64_t c = (int64_t)(mel(h, mb, i, 2) * z);
    if (t >= -2146697215LL && t <= 2146697215LL)
        return a + b + c;
    int64_t sum = mac_ext(h, i + 1, mac_ext(h, i + 1, a) + b) + c;
    mac_check(h, i + 1, sum);
    return sum;
}
static inline void mat_vec_row(H *h, unsigned mb, int i, int64_t t,
                               int32_t x, int32_t y, int32_t z, int shift, int lm)
{
    set_mac_ir_bounded(h, i + 1, translated_dot(h, mb, i, t, x, y, z), shift, lm);
}

/* MAC = (T<<12 + M*V) >> shift for matrix base mb, translation t[3]. */
static void mat_vec(H *h, unsigned mb, const int64_t t[3], int32_t x, int32_t y, int32_t z, int shift, int lm)
{
    /* Constant row indices let the host compiler resolve packed matrix
     * offsets and MAC/IR flag masks. Extreme translations still wrap twice. */
    mat_vec_row(h, mb, 0, t[0], x, y, z, shift, lm);
    mat_vec_row(h, mb, 1, t[1], x, y, z, shift, lm);
    mat_vec_row(h, mb, 2, t[2], x, y, z, shift, lm);
}

/* Constant row indices avoid the projection loop's dynamic matrix and
 * flag indexing. The first two additions retain their individual 44-bit
 * wrap and flag checks, including for extreme translation registers. */
static inline int64_t rtp_sum(H *h, int row, int32_t x, int32_t y, int32_t z, int shift)
{
    int64_t s = translated_dot(h, 0, row, (int32_t)C[5 + row], x, y, z);
    D[25 + row] = (uint32_t)(int32_t)(s >> shift);
    return s;
}

static uint32_t rtp(H *h, int v, int shift, int lm, int last)
{
    int32_t x = vx(h, v), y = vy(h, v), z = vz(h, v);
    int64_t sumxy[2];
    sumxy[0] = rtp_sum(h, 0, x, y, z, shift);
    set_ir(h, 1, (int32_t)D[25], lm);
    sumxy[1] = rtp_sum(h, 1, x, y, z, shift);
    set_ir(h, 2, (int32_t)D[26], lm);
    int64_t sum3 = rtp_sum(h, 2, x, y, z, shift);
    /* IR3 flag uses the signed MAC3>>12 range regardless of sf and lm. */
    int64_t f = (int32_t)(sum3 >> 12);
    if (f < -0x8000 || f > 0x7fff) FLAG |= 1u << 22;
    int32_t lo = lm ? 0 : -0x8000;
    int32_t mac = (int32_t)D[27];
    D[11] = (uint32_t)(mac < lo ? lo : mac > 0x7fff ? 0x7fff : mac);
    push_sz(h, (int32_t)(sum3 >> 12));
    uint32_t q = gte_divide(h, (uint16_t)C[26], D[19]);
    int64_t sx = (int64_t)q * ir(h, 1) + (int32_t)C[24];
    set_mac0(h, sx);
    int64_t sy = (int64_t)q * ir(h, 2) + (int32_t)C[25];
    set_mac0(h, sy);
    push_sxy(h, sx >> 16, sy >> 16);
    if(pc_capture_projection()){
        h->pc_sxy[0]=h->pc_sxy[1];h->pc_sxy[1]=h->pc_sxy[2];
        PCVertex p={0};
        /* Reject saturation, near-plane overflow and projections whose exact
         * coordinates disagree materially with retail integer coordinates. */
        if(sum3>0 && q<0x1ffff && D[19]>0 && D[19]<65535 &&
           (sx>>16)>=-1024 && (sx>>16)<=1023 && (sy>>16)>=-1024 && (sy>>16)<=1023){
            double scale=(double)(uint16_t)C[26]/(double)sum3;
            double xx=(double)sumxy[0]*scale+(int32_t)C[24]/65536.0;
            double yy=(double)sumxy[1]*scale+(int32_t)C[25]/65536.0;
            double dx=xx-s16(D[14]),dy=yy-s16(D[14]>>16);
            if(dx>=-1.0&&dx<=2.0&&dy>=-1.0&&dy<=2.0){p.x=xx;p.y=yy;p.invz=4096.0/(double)sum3;p.word=D[14];}
        }
        /* Keep the pre-SXY-clamp integer position only for a finite,
         * front-facing, non-overflowing projection. This is NOT a PGXP
         * depth tag and never changes the original GTE registers/flags. */
        int64_t ix=sx>>16,iy=sy>>16;
        if((pc_options&PC_GEOMETRY_CRACK_FIX)&&sum3>0&&q<0x1ffff&&D[19]>0&&D[19]<65535&&
           (ix < -1024 || ix > 1023 || iy < -1024 || iy > 1023)&&
           ix>=-PC_GEOMETRY_COORD_LIMIT&&ix<=PC_GEOMETRY_COORD_LIMIT&&
           iy>=-PC_GEOMETRY_COORD_LIMIT&&iy<=PC_GEOMETRY_COORD_LIMIT&&
           (sumxy[0]>>shift)==ir(h,1)&&(sumxy[1]>>shift)==ir(h,2)){
            p.x=(double)ix;p.y=(double)iy;p.invz=PC_GEOMETRY_SATURATED;p.word=D[14];
        }
        /* Retain only the original model RTPT loop's near/behind vertices.
         * Raw GTE output remains unchanged; ordinary projections retain the
         * R86 perspective/saturation tags. Never infer missing depth. */
        unsigned focal=(uint16_t)C[26];
        if(((pc_options&PC_GEOMETRY_CRACK_FIX)||pc_full_model_clip())&&h->at==0x8002a54cu&&
           h->r[11]==0x1f800020u&&!h->boot_phase&&!h->irq_active&&shift==12&&!lm&&focal&&
           sum3>=-65535LL*4096&&sum3<((int64_t)(focal/2)+1)*4096&&
           sumxy[0]>=-65535LL*4096&&sumxy[0]<=65535LL*4096&&
           sumxy[1]>=-65535LL*4096&&sumxy[1]<=65535LL*4096){
            double z=sum3/4096.0;
            p.x=sumxy[0]/4096.0*focal+(int32_t)C[24]/65536.0*z;
            p.y=sumxy[1]/4096.0*focal+(int32_t)C[25]/65536.0*z;
            p.invz=-(PC_MODEL_NEAR_BASE+(double)((sum3+PC_MODEL_NEAR_BIAS)*65536+focal));
            p.word=D[14];
        }
        h->pc_sxy[2]=p;
    }else h->pc_sxy[0].invz=h->pc_sxy[1].invz=h->pc_sxy[2].invz=0;
    if (last) {
        int64_t dq = (int64_t)q * (int16_t)C[27] + (int32_t)C[28];
        set_mac0(h, dq);
        set_ir0(h, dq >> 12);
    }
    return q;
}

/* R151: repeated endpoints are common in ECD billboards and effects.
 * RTPT performs all three FIFO shifts and the final depth-cue update even
 * when vertices repeat. Reuse only the arithmetic result inside this
 * one command, not across commands. All per-vertex flags are ORed into
 * FLAG, so a duplicate cannot set a bit not already set by its first use. */
static inline int rtp_equal(H*h,int a,int b){
    return D[2*a]==D[2*b]&&(uint16_t)D[2*a+1]==(uint16_t)D[2*b+1];
}
static inline void rtp_repeat_fifo(H*h,uint32_t xy,uint32_t z,PCVertex tag){
    D[16]=D[17];D[17]=D[18];D[18]=D[19];D[19]=z;
    D[12]=D[13];D[13]=D[14];D[14]=xy;
    if(pc_capture_projection()){
        h->pc_sxy[0]=h->pc_sxy[1];h->pc_sxy[1]=h->pc_sxy[2];h->pc_sxy[2]=tag;
    }else h->pc_sxy[0].invz=h->pc_sxy[1].invz=h->pc_sxy[2].invz=0;
}
static inline void rtp_repeat_last(H*h,uint32_t q,uint32_t xy,uint32_t z,PCVertex tag){
    rtp_repeat_fifo(h,xy,z,tag);
    int64_t dq=(int64_t)q*(int16_t)C[27]+(int32_t)C[28];
    set_mac0(h,dq);set_ir0(h,dq>>12);
}
static void rtpt(H*h,int shift,int lm){
    uint32_t q0=rtp(h,0,shift,lm,0);
    if(rtp_equal(h,0,1)){
        rtp_repeat_fifo(h,D[14],D[19],h->pc_sxy[2]);
        if(rtp_equal(h,0,2))rtp_repeat_last(h,q0,D[14],D[19],h->pc_sxy[2]);
        else rtp(h,2,shift,lm,1);
    }else if(rtp_equal(h,0,2)){
        uint32_t mac[3]={D[25],D[26],D[27]},irs[3]={D[9],D[10],D[11]};
        uint32_t xy=D[14],z=D[19];PCVertex tag=h->pc_sxy[2];
        rtp(h,1,shift,lm,0);
        for(int i=0;i<3;i++){D[25+i]=mac[i];D[9+i]=irs[i];}
        rtp_repeat_last(h,q0,xy,z,tag);
    }else{
        uint32_t q1=rtp(h,1,shift,lm,0);
        if(rtp_equal(h,1,2))rtp_repeat_last(h,q1,D[14],D[19],h->pc_sxy[2]);
        else rtp(h,2,shift,lm,1);
    }
}

void gte_nclip(H *h)
{
    int64_t x0 = s16(D[12]), x1 = s16(D[13]), x2 = s16(D[14]);
    int64_t y0 = s16(D[12] >> 16), y1 = s16(D[13] >> 16), y2 = s16(D[14] >> 16);
    int64_t a = x0 * (y1 - y2) + x1 * (y2 - y0) + x2 * (y0 - y1);
    D[24] = (uint32_t)a;
    FLAG = flags(a > INT32_MAX ? 1u << 16 : a < INT32_MIN ? 1u << 15 : 0);
}

/* [IR] = ((FC<<12) - MAC) >> sf (lm=0); [MAC] = IR*IR0 + MAC; >> sf; IR(lm). */
/* R156: IR0 and the three FC inputs are independent of the intermediate
 * MAC1..3 / IR1..3 writes. Retain the flags and signed 32-bit narrowing,
 * but forward each saturated intermediate directly to its final channel. */
static inline void interpolate_channel(H *h, int i, int64_t in,
                                       int32_t ir0, int shift, int lm)
{
    int64_t delta = (int64_t)(int32_t)C[20+i] * 4096 - in;
    mac_check(h, i, delta);
    int32_t intermediate = clamp_ir(h, i, (int32_t)(delta >> shift), 0);
    set_mac_ir(h, i, (int64_t)intermediate * ir0 + in, shift, lm);
}
static void interpolate(H *h, const int64_t in[3], int shift, int lm)
{
    int32_t ir0 = ir(h, 0);
    interpolate_channel(h, 1, in[0], ir0, shift, lm);
    interpolate_channel(h, 2, in[1], ir0, shift, lm);
    interpolate_channel(h, 3, in[2], ir0, shift, lm);
}

static int64_t rgbc(H *h, int c) { return (int64_t)((D[6] >> (8 * c)) & 0xff); }

/* Light (LLM*V) followed by colour matrix (BK + LCM*IR). */
static void normal_light(H *h, int32_t x, int32_t y, int32_t z, int shift, int lm)
{
    /* All six factors are signed 16-bit: each product <= 2^30,
     * so no intermediate zero-translation sum can overflow 44 bits. */
    set_mac_ir_bounded(h, 1, (int64_t)(mel(h, 8, 0, 0) * x) + (int64_t)(mel(h, 8, 0, 1) * y) + (int64_t)(mel(h, 8, 0, 2) * z), shift, lm);
    set_mac_ir_bounded(h, 2, (int64_t)(mel(h, 8, 1, 0) * x) + (int64_t)(mel(h, 8, 1, 1) * y) + (int64_t)(mel(h, 8, 1, 2) * z), shift, lm);
    set_mac_ir_bounded(h, 3, (int64_t)(mel(h, 8, 2, 0) * x) + (int64_t)(mel(h, 8, 2, 1) * y) + (int64_t)(mel(h, 8, 2, 2) * z), shift, lm);
    int64_t bk[3] = {(int32_t)C[13], (int32_t)C[14], (int32_t)C[15]};
    mat_vec(h, 16, bk, ir(h, 1), ir(h, 2), ir(h, 3), shift, lm);
}

enum { NC_PLAIN, NC_COLOR, NC_DEPTH };
static void nc(H *h, int v, int kind, int shift, int lm)
{
    normal_light(h, vx(h, v), vy(h, v), vz(h, v), shift, lm);
    if (kind == NC_COLOR) {
        set_mac_ir_bounded(h, 1, rgbc(h, 0) * ir(h, 1) * 16, shift, lm);
        set_mac_ir_bounded(h, 2, rgbc(h, 1) * ir(h, 2) * 16, shift, lm);
        set_mac_ir_bounded(h, 3, rgbc(h, 2) * ir(h, 3) * 16, shift, lm);
    } else if (kind == NC_DEPTH) {
        int64_t in[3] = {rgbc(h,0)*ir(h,1)*16, rgbc(h,1)*ir(h,2)*16, rgbc(h,2)*ir(h,3)*16};
        interpolate(h, in, shift, lm);
    }
    push_color(h);
}

/* R155: triple lighting commands use the same matrices, RGBC and IR0
 * for each normal. Repeated normals yield the same MAC/IR, colour and
 * ORed flags. Push every FIFO entry, even when reusing arithmetic. */
static inline void repeat_color(H *h, uint32_t color)
{
    D[20]=D[21]; D[21]=D[22]; D[22]=color;
}
static void nct(H *h, int kind, int shift, int lm)
{
    nc(h,0,kind,shift,lm);
    if (rtp_equal(h,0,1)) {
        repeat_color(h,D[22]);
        if (rtp_equal(h,0,2)) repeat_color(h,D[22]);
        else nc(h,2,kind,shift,lm);
    } else if (rtp_equal(h,0,2)) {
        uint32_t mac[3]={D[25],D[26],D[27]},irs[3]={D[9],D[10],D[11]},color=D[22];
        nc(h,1,kind,shift,lm);
        for(int i=0;i<3;i++){D[25+i]=mac[i];D[9+i]=irs[i];}
        repeat_color(h,color);
    } else {
        nc(h,1,kind,shift,lm);
        if (rtp_equal(h,1,2)) repeat_color(h,D[22]);
        else nc(h,2,kind,shift,lm);
    }
}

/* Cycle counts from PSX-SPX "GTE Command Summary". */
static unsigned gte_cycles(unsigned op)
{
    switch (op) {
    case 0x01: return 15;
    case 0x06: return 8;
    case 0x0c: return 6;
    case 0x10: return 8;
    case 0x11: return 8;
    case 0x12: return 8;
    case 0x13: return 19;
    case 0x14: return 13;
    case 0x16: return 44;
    case 0x1b: return 17;
    case 0x1c: return 11;
    case 0x1e: return 14;
    case 0x20: return 30;
    case 0x28: return 5;
    case 0x29: return 8;
    case 0x2a: return 17;
    case 0x2d: return 5;
    case 0x2e: return 6;
    case 0x30: return 23;
    case 0x3d: return 5;
    case 0x3e: return 5;
    case 0x3f: return 39;
    }
    return 0;
}

void gte_cmd(H *h, uint32_t cmd)
{
    unsigned op = cmd & 0x3f;
    int shift = (cmd & (1u << 19)) ? 12 : 0;
    int lm = (cmd >> 10) & 1;
    unsigned cyc = gte_cycles(op);
    if (!cyc) {
        stop(h, "undocumented GTE command", cmd);
        return;
    }
    h->gte_cmds++;
    FLAG = 0;
    switch (op) {
    case 0x01: /* RTPS */
        rtp(h, 0, shift, lm, 1);
        break;
    case 0x30: /* RTPT */
        rtpt(h, shift, lm);
        break;
    case 0x06: /* NCLIP */
        gte_nclip(h);
        h->steps += cyc / 2;
        return;
    case 0x0c: { /* OP: cross product with RT diagonal */
        int64_t d1 = mel(h, 0, 0, 0), d2 = mel(h, 0, 1, 1), d3 = mel(h, 0, 2, 2);
        int64_t i1 = ir(h, 1), i2 = ir(h, 2), i3 = ir(h, 3);
        set_mac_ir_bounded(h, 1, d2 * i3 - d3 * i2, shift, lm);
        set_mac_ir_bounded(h, 2, d3 * i1 - d1 * i3, shift, lm);
        set_mac_ir_bounded(h, 3, d1 * i2 - d2 * i1, shift, lm);
        break;
    }
    case 0x10: { /* DPCS */
        int64_t in[3] = {rgbc(h, 0) << 16, rgbc(h, 1) << 16, rgbc(h, 2) << 16};
        interpolate(h, in, shift, lm);
        push_color(h);
        break;
    }
    case 0x2a: /* DPCT: three times on RGB0 (FIFO advances each time) */
        for (int k = 0; k < 3; k++) {
            int64_t in[3];
            for (int i = 0; i < 3; i++)
                in[i] = (int64_t)((D[20] >> (8 * i)) & 0xff) << 16;
            interpolate(h, in, shift, lm);
            push_color(h);
        }
        break;
    case 0x11: { /* INTPL */
        int64_t in[3] = {(int64_t)ir(h, 1) << 12, (int64_t)ir(h, 2) << 12, (int64_t)ir(h, 3) << 12};
        interpolate(h, in, shift, lm);
        push_color(h);
        break;
    }
    case 0x12: { /* MVMVA */
        unsigned mx = (cmd >> 17) & 3, vsel = (cmd >> 15) & 3, cv = (cmd >> 13) & 3;
        int32_t x, y, z;
        if (vsel == 3) {
            x = ir(h, 1);
            y = ir(h, 2);
            z = ir(h, 3);
        } else {
            x = vx(h, (int)vsel);
            y = vy(h, (int)vsel);
            z = vz(h, (int)vsel);
        }
        /* The ordinary MVMVA path needs neither a temporary unpacked
         * matrix nor the far-colour/garbage-matrix branch in each row. */
        if (mx != 3 && cv != 2) {
            unsigned mb = mx * 8;
            int64_t t[3] = {0, 0, 0};
            if (cv != 3) {
                unsigned tb = 5 + cv * 8;
                t[0] = (int32_t)C[tb];
                t[1] = (int32_t)C[tb + 1];
                t[2] = (int32_t)C[tb + 2];
            }
            if (cv == 3) {
                /* Three signed 16-bit products cannot overflow a 44-bit MAC. */
                set_mac_ir_bounded(h, 1, (int64_t)(mel(h,mb,0,0)*x) + (int64_t)(mel(h,mb,0,1)*y) + (int64_t)(mel(h,mb,0,2)*z), shift, lm);
                set_mac_ir_bounded(h, 2, (int64_t)(mel(h,mb,1,0)*x) + (int64_t)(mel(h,mb,1,1)*y) + (int64_t)(mel(h,mb,1,2)*z), shift, lm);
                set_mac_ir_bounded(h, 3, (int64_t)(mel(h,mb,2,0)*x) + (int64_t)(mel(h,mb,2,1)*y) + (int64_t)(mel(h,mb,2,2)*z), shift, lm);
            } else mat_vec(h, mb, t, x, y, z, shift, lm);
            break;
        }
        int32_t m[3][3];
        if (mx == 3) { /* undocumented "garbage" matrix */
            int32_t r = (int32_t)rgbc(h, 0) << 4;
            m[0][0] = -r;
            m[0][1] = r;
            m[0][2] = ir(h, 0);
            for (int j = 0; j < 3; j++) {
                m[1][j] = mel(h, 0, 0, 2);
                m[2][j] = mel(h, 0, 1, 1);
            }
        } else {
            unsigned mb = mx == 0 ? 0 : mx == 1 ? 8 : 16;
            for (int i = 0; i < 3; i++)
                for (int j = 0; j < 3; j++)
                    m[i][j] = mel(h, mb, i, j);
        }
        int64_t t[3] = {0, 0, 0};
        if (cv == 0) {
            t[0] = (int32_t)C[5]; t[1] = (int32_t)C[6]; t[2] = (int32_t)C[7];
        } else if (cv == 1) {
            t[0] = (int32_t)C[13]; t[1] = (int32_t)C[14]; t[2] = (int32_t)C[15];
        } else if (cv == 2) {
            t[0] = (int32_t)C[21]; t[1] = (int32_t)C[22]; t[2] = (int32_t)C[23];
        }
        for (int i = 0; i < 3; i++) {
            int64_t v;
            if (cv == 2) {
                /* Far-colour bug: the first column with FC sets flags only. */
                int64_t junk = mac_ext(h, i + 1, (t[i] << 12) + (int64_t)m[i][0] * x);
                set_ir(h, i + 1, (int32_t)(junk >> shift), 0);
                v = mac_ext(h, i + 1, (int64_t)m[i][1] * y);
                v = v + (int64_t)m[i][2] * z;
            } else {
                v = mac_ext(h, i + 1, (t[i] << 12) + (int64_t)m[i][0] * x);
                v = mac_ext(h, i + 1, v + (int64_t)m[i][1] * y);
                v = v + (int64_t)m[i][2] * z;
            }
            set_mac_ir(h, i + 1, v, shift, lm);
        }
        break;
    }
    case 0x13: nc(h, 0, NC_DEPTH, shift, lm); break;                 /* NCDS */
    case 0x16: nct(h, NC_DEPTH, shift, lm); break; /* NCDT */
    case 0x1b: nc(h, 0, NC_COLOR, shift, lm); break;                 /* NCCS */
    case 0x3f: nct(h, NC_COLOR, shift, lm); break; /* NCCT */
    case 0x1e: nc(h, 0, NC_PLAIN, shift, lm); break;                 /* NCS */
    case 0x20: nct(h, NC_PLAIN, shift, lm); break; /* NCT */
    case 0x14: { /* CDP */
        int64_t bk[3] = {(int32_t)C[13], (int32_t)C[14], (int32_t)C[15]};
        mat_vec(h, 16, bk, ir(h, 1), ir(h, 2), ir(h, 3), shift, lm);
        int64_t in[3] = {rgbc(h,0)*ir(h,1)*16, rgbc(h,1)*ir(h,2)*16, rgbc(h,2)*ir(h,3)*16};
        interpolate(h, in, shift, lm);
        push_color(h);
        break;
    }
    case 0x1c: { /* CC */
        int64_t bk[3] = {(int32_t)C[13], (int32_t)C[14], (int32_t)C[15]};
        mat_vec(h, 16, bk, ir(h, 1), ir(h, 2), ir(h, 3), shift, lm);
        set_mac_ir_bounded(h, 1, rgbc(h, 0) * ir(h, 1) * 16, shift, lm);
        set_mac_ir_bounded(h, 2, rgbc(h, 1) * ir(h, 2) * 16, shift, lm);
        set_mac_ir_bounded(h, 3, rgbc(h, 2) * ir(h, 3) * 16, shift, lm);
        push_color(h);
        break;
    }
    case 0x28: /* SQR */
        set_mac_ir_bounded(h, 1, (int64_t)(ir(h,1)*ir(h,1)), shift, lm);
        set_mac_ir_bounded(h, 2, (int64_t)(ir(h,2)*ir(h,2)), shift, lm);
        set_mac_ir_bounded(h, 3, (int64_t)(ir(h,3)*ir(h,3)), shift, lm);
        break;
    case 0x29: { /* DCPL */
        int64_t in[3] = {rgbc(h,0)*ir(h,1)*16, rgbc(h,1)*ir(h,2)*16, rgbc(h,2)*ir(h,3)*16};
        interpolate(h, in, shift, lm);
        push_color(h);
        break;
    }
    case 0x2d: { /* AVSZ3 */
        int64_t v = (int64_t)(int16_t)C[29] * ((int64_t)D[17] + D[18] + D[19]);
        set_mac0(h, v);
        int64_t o = v >> 12;
        if (o < 0) { o = 0; FLAG |= 1u << 18; } else if (o > 0xffff) { o = 0xffff; FLAG |= 1u << 18; }
        D[7] = (uint32_t)o;
        break;
    }
    case 0x2e: { /* AVSZ4 */
        int64_t v = (int64_t)(int16_t)C[30] * ((int64_t)D[16] + D[17] + D[18] + D[19]);
        set_mac0(h, v);
        int64_t o = v >> 12;
        if (o < 0) { o = 0; FLAG |= 1u << 18; } else if (o > 0xffff) { o = 0xffff; FLAG |= 1u << 18; }
        D[7] = (uint32_t)o;
        break;
    }
    case 0x3d: /* GPF */
        for (int i = 1; i <= 3; i++)
            set_mac_ir_bounded(h, i, (int64_t)ir(h, 0) * ir(h, i), shift, lm);
        push_color(h);
        break;
    case 0x3e: /* GPL */
        for (int i = 1; i <= 3; i++)
            set_mac_ir(h, i, ((int64_t)(int32_t)D[24 + i] << shift) + (int64_t)ir(h, 0) * ir(h, i), shift, lm);
        push_color(h);
        break;
    }
    FLAG = flags(FLAG);
    h->steps += cyc / 2;
}

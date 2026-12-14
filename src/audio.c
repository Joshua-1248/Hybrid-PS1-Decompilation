/* SPU model: registers, 512 KiB sound RAM, manual and DMA4 transfers, 24
 * ADPCM voices with ADSR envelopes, noise, pitch modulation, CD audio input
 * (CD-DA and XA-ADPCM decoded by the CD controller path) and host output.
 *
 * Reference: PSX-SPX "Sound Processing Unit (SPU)" and "CDROM XA Audio ADPCM
 * Compression" (https://psx-spx.consoledev.net/soundprocessingunitspu/).
 *
 * Known simplifications (documented, not hidden):
 *  - Four-tap Gaussian interpolation uses the fixed hardware coefficients;
 *    exact key-on priming remains unmodeled.
 *  - Reverb uses native register taps and sound RAM, with approximate 2:1 resampling.
 *  - IRQ9 covers active ADPCM block fetches and synchronous transfers;
 *    capture writes also match IRQ9 in R62; R63 advances silent voices with
 *    nonzero pitch. Reverb IRQ accesses are not yet modeled. Key commands latch on pairs of samples;
 *    exact hardware startup pipeline delay is not yet modeled.
 * Generation runs at 44100 Hz relative to the step clock (384 steps/sample). */
#include "audio.h"
#include "xa_decode.h"
#include "spu_volume.h"
#include "spu_adsr.h"
#include "spu_gaussian.h"
#include "runtime.h"
#include <string.h>
#include <stdlib.h>

#define SPU_RAM 0x80000u
#define STEPS_PER_SAMPLE 384u
#define MELEE_CAP 8192u
extern size_t cdrom_magic_sample(H*,unsigned,uint8_t*,size_t);

typedef struct Voice {
    uint16_t vol_l, vol_r, pitch, start, adsr1, adsr2, adsr_vol_reg, repeat;
    uint32_t addr;        /* current block byte address */
    uint32_t repeat_addr; /* byte address */
    uint32_t counter;     /* 12.12 pitch counter */
    int16_t buf[28];
    int16_t prev[2];      /* decoder history */
    int16_t last[2];      /* legacy snapshot history (last[1] is previous block tail) */
    int block_valid;
    int phase;            /* 0 off, 1 attack, 2 decay, 3 sustain, 4 release */
    int32_t env;
    uint32_t env_wait;    /* legacy snapshot countdown; unused since R76 */
    int16_t output;       /* last output, for pitch modulation */
    uint8_t flags;
} Voice;

/* Host/session telemetry: never influences guest-visible registers or saves. */
static struct {
    uint64_t kon, koff, repeated_off, ended, dma4, irq9;
    uint64_t xa[3], cd_command[256], response_drops;
    uint64_t cd_input, cd_consumed, cd_overflow, cd_flushed;
    uint64_t host[3];
    uint64_t guest_voice_requests[2],guest_voice_dispatches[2],guest_voice_muted;
} audit;
int audio_trace_enabled(void)
{
    static int enabled=-1;
    if(enabled<0) { const char *e=getenv("HYBRID_TRACE_AUDIO"); enabled=e&&*e&&strcmp(e,"0"); }
    return enabled;
}
void audio_audit_host(unsigned frames,int outcome) {
    if((unsigned)outcome<3) audit.host[outcome]+=frames;
    if(outcome&&audio_trace_enabled()) fprintf(stderr,"Audio trace: host %s frames=%u\n",outcome==1?"latency drop":"queue error",frames);
}
void audio_audit_xa(int outcome,uint32_t lba,unsigned file,unsigned channel) {
    if((unsigned)outcome<3) audit.xa[outcome]++;
    if(audio_trace_enabled()) fprintf(stderr,"Audio trace: XA lba=%u file=%u channel=%u %s\n",lba,file,channel,outcome==0?"accepted":outcome==1?"filtered":"muted");
}
void audio_audit_guest_voice(unsigned dispatch,unsigned bank,unsigned channel,unsigned arg2,unsigned caller,uint64_t step,int muted)
{
    unsigned misc=bank>=4;
    if(dispatch) audit.guest_voice_dispatches[misc]++;
    else { audit.guest_voice_requests[misc]++; if(muted) audit.guest_voice_muted++; }
    if(audio_trace_enabled()) fprintf(stderr,"Audio trace: native voice %s bank=%u channel=%u arg2=%u caller=%08x step=%llu%s\n",dispatch?"dispatch":"request",bank,channel,arg2,caller,(unsigned long long)step,muted?" (PC mute preference)":"");
}
void audio_audit_cd_command(unsigned command) { if(command<256) audit.cd_command[command]++; }
void audio_audit_cd_response_drop(void) { audit.response_drops++; }
void audio_audit_report(void)
{
    fprintf(stderr,"Audio audit: native player voice requests=%llu dispatches=%llu muted=%llu; other banks requests=%llu dispatches=%llu\n",
        (unsigned long long)audit.guest_voice_requests[0],(unsigned long long)audit.guest_voice_dispatches[0],(unsigned long long)audit.guest_voice_muted,(unsigned long long)audit.guest_voice_requests[1],(unsigned long long)audit.guest_voice_dispatches[1]);
    fprintf(stderr,"Audio audit: SPU key_on=%llu key_off=%llu repeated_key_off=%llu voice_end=%llu DMA4=%llu\n",
        (unsigned long long)audit.kon,(unsigned long long)audit.koff,(unsigned long long)audit.repeated_off,(unsigned long long)audit.ended,(unsigned long long)audit.dma4);
    fprintf(stderr,"Audio audit: SPU IRQ9 assertions=%llu\n",(unsigned long long)audit.irq9);
    fprintf(stderr,"Audio audit: XA accepted=%llu filtered=%llu muted=%llu ReadN=%llu ReadS=%llu Setfilter=%llu Pause=%llu Stop=%llu CD_response_drops=%llu\n",
        (unsigned long long)audit.xa[0],(unsigned long long)audit.xa[1],(unsigned long long)audit.xa[2],(unsigned long long)audit.cd_command[6],(unsigned long long)audit.cd_command[0x1b],(unsigned long long)audit.cd_command[0x0d],(unsigned long long)audit.cd_command[9],(unsigned long long)audit.cd_command[8],(unsigned long long)audit.response_drops);
    fprintf(stderr,"Audio audit: CD frames queued=%llu consumed=%llu overflow=%llu flushed=%llu; host frames queued=%llu latency_dropped=%llu queue_error=%llu\n",
        (unsigned long long)audit.cd_input,(unsigned long long)audit.cd_consumed,(unsigned long long)audit.cd_overflow,(unsigned long long)audit.cd_flushed,(unsigned long long)audit.host[0],(unsigned long long)audit.host[1],(unsigned long long)audit.host[2]);
}

static struct AudioState {
    uint16_t regs[0x200];
    uint8_t ram[SPU_RAM];
    Voice v[24];
    uint32_t transfer_addr;
    uint16_t spucnt, spustat;
    uint32_t endx;
    uint32_t madr, bcr, chcr;
    uint64_t last_step;
    int32_t noise;
    uint32_t noise_count;
    uint32_t rv_pos;
    unsigned rv_phase;
    int32_t rv_input[2], rv_wet[2];
    /* CD input ring, stereo s16 at 44.1 kHz */
    int16_t cd_ring[44100 * 2 * 2];
    uint32_t cd_read, cd_write;
    int16_t xa_prev[2][2];
    double xa_phase;
    int16_t xa_last[2];
    uint8_t cd_vol[4];
    AudioSink sink;
    void *sink_user;
    int16_t out[1024 * 2];
    unsigned out_len;
    uint64_t samples;
    /* Appended state: legacy snapshots end immediately before pending_on. */
    uint32_t pending_on, pending_off;
    uint16_t capture_pos;
    uint8_t key_phase;
    /* R70: append after the complete R69 ABI, including its tail padding. */
    _Alignas(8) SpuGain gain[50]; /* 48 voice gains, then main L/R */
    /* R71: preserve R70 ABI and append three previous-block samples per voice. */
    _Alignas(8) int16_t gaussian_history[24][3];
    /* R73: optional per-voice ADPCM source. Never overwrite shared SPU RAM. */
    _Alignas(8) uint32_t melee_pending_size,melee_active_size,melee_base;
    uint8_t melee_pending[MELEE_CAP],melee_active[MELEE_CAP];
    /* R76: append fractional ADSR clocks without shifting any old fields. */
    _Alignas(8) uint16_t adsr_clock[24];
} S;
int audio_melee_available(H*h,unsigned bank){uint8_t tmp[MELEE_CAP];return cdrom_magic_sample(h,bank,tmp,sizeof tmp)>0;}
void audio_stage_melee(H*h,int bank){
 S.melee_pending_size=bank>=0?(uint32_t)cdrom_magic_sample(h,(unsigned)bank,S.melee_pending,MELEE_CAP):0;
}


void audio_set_sink(AudioSink sink, void *user) { S.sink = sink; S.sink_user = user; }
/* Publish only already-generated samples. Frontend frame boundaries no longer
 * have to wait for the next full 1024-frame batch before submitting audio. */
void audio_submit_pending(void)
{
    if (S.sink && S.out_len) {
        S.sink(S.out, S.out_len, S.sink_user);
        S.out_len = 0;
    }
}
/* Machine reset (LoadExec soft reset): clear the SPU, keep the host sink. */
void audio_reset(void)
{
    AudioSink sink = S.sink;
    void *user = S.sink_user;
    uint64_t samples = S.samples;
    memset(&S, 0, sizeof S);
    S.sink = sink;
    S.sink_user = user;
    S.samples = samples;
    S.cd_vol[0] = S.cd_vol[2] = 0x80;
}
uint64_t audio_samples_generated(void) { return S.samples; }

static int16_t clamp16(int32_t x) { return (int16_t)(x < -32768 ? -32768 : x > 32767 ? 32767 : x); }

/* ------------------------------------------------------------------ */
/* CD input                                                            */

static void cd_push(int16_t l, int16_t r)
{
    uint32_t cap = sizeof S.cd_ring / sizeof S.cd_ring[0] / 2;
    if (S.cd_write - S.cd_read >= cap) {
        S.cd_read++; /* overflow: drop oldest */
        audit.cd_overflow++;
    }
    audit.cd_input++;
    uint32_t i = (S.cd_write % cap) * 2;
    S.cd_ring[i] = l;
    S.cd_ring[i + 1] = r;
    S.cd_write++;
}

void audio_cd_flush(void)
{
    audit.cd_flushed += S.cd_write - S.cd_read;
    if(audio_trace_enabled()) fprintf(stderr,"Audio trace: CD flush frames=%u step=%llu\n",S.cd_write-S.cd_read,(unsigned long long)S.last_step);
    S.cd_read=S.cd_write=0;
    memset(S.xa_prev,0,sizeof S.xa_prev);
    memset(S.xa_last,0,sizeof S.xa_last);
    S.xa_phase=0;
}

void audio_cd_volume(uint8_t ll, uint8_t lr, uint8_t rr, uint8_t rl)
{
    S.cd_vol[0] = ll; S.cd_vol[1] = lr; S.cd_vol[2] = rr; S.cd_vol[3] = rl;
}

void audio_cdda_sector(const uint8_t *s)
{
    for (unsigned i = 0; i < 2352; i += 4)
        cd_push((int16_t)(s[i] | s[i + 1] << 8), (int16_t)(s[i + 2] | s[i + 3] << 8));
}



void audio_xa_sector(const uint8_t *s)
{
    uint8_t coding = s[19];
    int stereo = coding & 1, half = (coding >> 2) & 1, bits8 = (coding >> 4) & 1;
    int16_t l[4032], r[4032];
    unsigned nl = 0, nr = 0;
    for (int g = 0; g < 18; g++) {
        const uint8_t *sg = s + 24 + g * 128;
        for (unsigned u = 0; u < (bits8 ? 4u : 8u); u++) {
            int ch = stereo ? (u & 1) : 0;
            for (unsigned i = 0; i < 28; i++) {
                int16_t o=xa_decode_sample(sg,u,i,bits8,S.xa_prev[ch]);
                if (!stereo) {
                    l[nl++] = o;
                } else if (ch == 0) {
                    l[nl++] = o;
                } else {
                    r[nr++] = o;
                }
            }
        }
    }
    if (!stereo) {
        memcpy(r, l, nl * sizeof l[0]);
        nr = nl;
    }
    unsigned n = nl < nr ? nl : nr;
    double rate = half ? 18900.0 : 37800.0, step = rate / 44100.0;
    /* Linear resample to 44.1 kHz */
    while (S.xa_phase < (double)n) {
        unsigned i = (unsigned)S.xa_phase;
        double f = S.xa_phase - i;
        int16_t l0 = i ? l[i - 1] : S.xa_last[0], r0 = i ? r[i - 1] : S.xa_last[1];
        cd_push((int16_t)(l0 + (l[i] - l0) * f), (int16_t)(r0 + (r[i] - r0) * f));
        S.xa_phase += step;
    }
    S.xa_phase -= n;
    if (n) {
        S.xa_last[0] = l[n - 1];
        S.xa_last[1] = r[n - 1];
    }
}

/* ------------------------------------------------------------------ */
/* Voices                                                              */

static const int F0[5] = {0, 60, 115, 98, 122}, F1[5] = {0, 0, -52, -55, -60};

/* IRQA addresses 8-byte RAM units. Keep the latch in the existing saved
 * SPUSTAT field; CPU I_STAT acknowledgement is independent of this latch.
 * This is address matching, not a claim of cycle-accurate SPU IRQ timing. */
static void ram_irq(H *h, uint32_t addr)
{
    if (!h || !(S.spucnt & 0x40) || (S.spustat & 0x40)) return;
    if (((uint32_t)S.regs[0x1a4/2] * 8u) != (addr & (SPU_RAM-1))) return;
    S.spustat |= 0x40;
    h->irq_status |= 1u << 9;
    audit.irq9++;
    if(audio_trace_enabled()) fprintf(stderr,"Audio trace: IRQ9 RAM addr=%05x sample=%llu\n",addr,(unsigned long long)S.samples);
}
static void ram_irq_block(H *h, uint32_t addr)
{
    ram_irq(h,addr & (SPU_RAM-16));
    ram_irq(h,(addr & (SPU_RAM-16))+8);
}
static void ram_irq_late(H *h)
{
    ram_irq(h,S.transfer_addr);
    if (!(S.spucnt & 0x40) || (S.spustat & 0x40)) return;
    for (unsigned i=0;i<24;i++)
        if(S.v[i].block_valid) ram_irq_block(h,S.v[i].addr);
}

static void decode_block(H *h, Voice *v)
{
    ram_irq_block(h,v->addr);
    const uint8_t *b = S.ram + (v->addr & (SPU_RAM - 16));
    if(v==&S.v[8]&&S.melee_active_size){
        uint32_t offset=(v->addr-S.melee_base)&(SPU_RAM-1);
        static const uint8_t end[16]={0,1};
        b=offset<=S.melee_active_size-16?S.melee_active+offset:end;
    }
    int shift = b[0] & 15, filter = b[0] >> 4;
    if (shift > 12)
        shift = 9;
    /* Reserved predictor selectors use zero feedback, not filter 4. */
    if (filter > 4)
        filter = 0;
    v->flags = b[1];
    for (int i = 0; i < 28; i++) {
        int nib = (b[2 + i / 2] >> ((i & 1) * 4)) & 15;
        int32_t s = (int16_t)(nib << 12) >> shift;
        s += (v->prev[0] * F0[filter] + v->prev[1] * F1[filter] + 32) >> 6;
        int16_t o = clamp16(s);
        v->prev[1] = v->prev[0];
        v->prev[0] = o;
        v->buf[i] = o;
    }
    if (v->flags & 4) {
        v->repeat_addr = v->addr;
        v->repeat = (uint16_t)(v->addr / 8);
    }
    v->block_valid = 1;
}

/* ADSR uses the fractional rate clock, separately from volume sweeps. */
static void env_tick(Voice *v)
{
    unsigned i=(unsigned)(v-S.v);
    SpuAdsr a=spu_adsr_params(v->phase,v->adsr1,v->adsr2);
    if (!v->phase) return;
    v->env=spu_adsr_step(v->env,&S.adsr_clock[i],a);
    if ((v->phase==1 && v->env>=32767) ||
        (v->phase==2 && v->env<a.target) ||
        (v->phase==4 && v->env<=0)) {
        v->phase=v->phase==4?0:v->phase+1;
        S.adsr_clock[i]=0;
    }
    v->adsr_vol_reg=(uint16_t)v->env;
}

static void key_on(uint32_t mask)
{
    for (int i = 0; i < 24; i++)
        if (mask & (1u << i)) {
            Voice *v = &S.v[i];
            v->addr = (uint32_t)(v->start & ~1u) * 8u;
            v->repeat_addr = (uint32_t)(v->repeat & ~1u) * 8u;
            if(i==8){
                S.melee_active_size=S.melee_pending_size;S.melee_base=v->addr;
                memcpy(S.melee_active,S.melee_pending,S.melee_pending_size);S.melee_pending_size=0;
            }
            audit.kon++;
            if(audio_trace_enabled()) fprintf(stderr,"Audio trace: KON voice=%d step=%llu addr=%05x pitch=%04x\n",i,(unsigned long long)S.last_step,v->addr,v->pitch);
            v->counter = 0;
            v->prev[0] = v->prev[1] = 0;
            v->last[0] = v->last[1] = 0;
            memset(S.gaussian_history[i], 0, sizeof S.gaussian_history[i]);
            v->block_valid = 0;
            v->phase = 1;
            v->env = 0;
            v->adsr_vol_reg = 0;
            v->output = 0;
            v->env_wait = 0;
            S.adsr_clock[i]=0;
            S.endx &= ~(1u << i);
        }
}

static void key_off(uint32_t mask)
{
    for (int i = 0; i < 24; i++)
        if ((mask & (1u << i)) && S.v[i].phase) {
            if (S.v[i].phase == 4) { audit.repeated_off++; continue; }
            audit.koff++;
            if(audio_trace_enabled()) fprintf(stderr,"Audio trace: KOFF voice=%d step=%llu\n",i,(unsigned long long)S.last_step);
            S.v[i].phase = 4;
            S.v[i].env_wait = 0;
            S.adsr_clock[i]=0;
        }
}

/* Hardware command latches are evaluated on a two-sample cadence. A
 * restart wins over release when both bits are set for the same voice.
 * Keep the guest's last-written register values separate from pending bits.
 * Independent implementation, behavior comparison: DuckStation SPU. */
static void key_boundary(void)
{
    S.key_phase ^= 1u;
    if (S.key_phase) return;
    uint32_t on=S.pending_on, off=S.pending_off;
    S.pending_on=S.pending_off=0;
    if (off) key_off(off);
    if (on) key_on(on);
}

/* Four 512-sample circular capture channels occupy the first 4 KiB of
 * sound RAM. Record the CD input and post-envelope voice output, before
 * main volume. RAM_CTRL must select a RAM size for capture accesses. */
static void capture_tick(H *h, int16_t l, int16_t r)
{
    if (!(S.regs[0x1ac/2] & 0x000cu)) return;
    int16_t sample[4]={l,r,S.v[1].output,S.v[3].output};
    for (unsigned channel=0;channel<4;channel++) {
        uint32_t addr=channel*0x400u+S.capture_pos;
        uint16_t value=(uint16_t)sample[channel];
        S.ram[addr]=(uint8_t)value;
        S.ram[addr+1]=(uint8_t)(value>>8);
        ram_irq(h,addr);
    }
    S.capture_pos=(S.capture_pos+2u)&0x3ffu;
}

static int16_t voice_sample(H *h, int i, uint32_t pmon, uint32_t non)
{
    Voice *v = &S.v[i];
    /* Silent voices still advance their RAM cursor at nonzero pitch. */
    if (!v->phase && !v->pitch) { v->output = 0; return 0; }
    if (!v->block_valid)
        decode_block(h,v);
    int32_t s = 0;
    if (v->phase) {
        if (non & (1u << i)) s = S.noise;
        else s = spu_gaussian_sample(S.gaussian_history[i], v->buf, v->counter);
    }
    /* Mix this sample with the current envelope; tick for the next sample. */
    int32_t out = (s * v->env) >> 15;
    if (v->phase) env_tick(v);
    /* Modulation uses the signed original 16-bit pitch; truncate its
     * product to 16 bits before the hardware's unsigned 0x3fff limit. */
    uint16_t step = v->pitch;
    if (i && (pmon & (1u << i)))
        step = (uint16_t)(((int32_t)(int16_t)step * (32768 + S.v[i - 1].output)) >> 15);
    if (step > 0x3fff) step = 0x3fff;
    v->counter += step;
    while ((v->counter >> 12) >= 28) {
        v->counter -= 28u << 12;
        v->last[1] = v->buf[27];
        memcpy(S.gaussian_history[i], v->buf + 25, sizeof S.gaussian_history[i]);
        uint8_t flags = v->flags;
        if (flags & 1) {
            S.endx |= 1u << i;
            v->addr = v->repeat_addr;
            /* Noise voices still fetch ADPCM headers and set ENDX, but
             * an end-without-repeat flag does not mute the noise source. */
            if (!(flags & 2) && !(non & (1u << i))) {
                if (v->phase) {
                    audit.ended++;
                    if(audio_trace_enabled()) fprintf(stderr,"Audio trace: ENDX one-shot voice=%d sample=%llu\n",i,(unsigned long long)S.samples);
                }
                v->phase = 0;
                v->env = 0;
                v->adsr_vol_reg = 0;
                S.adsr_clock[i]=0;
            }
        } else {
            v->addr = (v->addr + 16) & (SPU_RAM - 1);
        }
        /* Fetch the next block on the following sample. */
        v->block_valid = 0;
    }
    /* A release/end transition affects the next sample, not the sample
     * already mixed above. An initially inactive voice still yields zero. */
    v->output = clamp16(out);
    return v->output;
}

static void noise_tick(void)
{
    unsigned shift = (S.spucnt >> 10) & 15, step = ((S.spucnt >> 8) & 3) + 4;
    S.noise_count += step << (shift < 15 ? 0 : 0);
    uint32_t period = 0x8000u >> shift;
    if (!period)
        period = 1;
    while (S.noise_count >= period * 4) {
        S.noise_count -= period * 4;
        int fb = ((S.noise >> 15) ^ (S.noise >> 12) ^ (S.noise >> 11) ^ (S.noise >> 10) ^ 1) & 1;
        S.noise = (int16_t)((S.noise << 1) | fb);
    }
}

/* Programmable SPU Schroeder reverb: register offsets in 8-byte units,
 * signed Q15 coefficients, circular work area in the actual SPU RAM.
 * PSX-SPX SPU Reverb Formula. 2-sample box downsampling and held wet
 * output are approximations of the hardware 39-tap resampling filters. */
static uint32_t rv_addr(int32_t offset)
{
    uint32_t base=(uint32_t)S.regs[0x1a2/2]*8u;
    int32_t size=(int32_t)(SPU_RAM-base);
    int32_t rel=((int32_t)S.rv_pos-(int32_t)base+offset)%size;
    if(rel<0)rel+=size;
    return base+(uint32_t)rel;
}
static int32_t rv_read(int32_t offset)
{
    uint32_t a=rv_addr(offset);
    return (int16_t)(S.ram[a]|(uint16_t)S.ram[a+1]<<8);
}
static void rv_write(int32_t offset,int32_t value)
{
    if(!(S.spucnt&0x80))return;
    uint32_t a=rv_addr(offset);uint16_t v=(uint16_t)clamp16(value);
    S.ram[a]=(uint8_t)v;S.ram[a+1]=(uint8_t)(v>>8);
}
static int32_t rv_mul(int32_t x,int32_t k){return (int32_t)(((int64_t)x*k)>>15);}
static int32_t rv_off(unsigned i){return (int32_t)S.regs[0x1c0/2+i]*8;}
static int32_t rv_coef(unsigned i){return (int16_t)S.regs[0x1c0/2+i];}
static void rv_reflect(int32_t in,unsigned m,unsigned d)
{
    int32_t a=rv_off(m),prev=rv_read(a-2);
    rv_write(a,prev+rv_mul(in+rv_mul(rv_read(rv_off(d)),rv_coef(7))-prev,rv_coef(2)));
}
static int32_t rv_apf(int32_t in,unsigned m,unsigned d,unsigned v)
{
    int32_t a=rv_off(m),tap=rv_read(a-rv_off(d));
    int32_t x=clamp16(in-rv_mul(tap,rv_coef(v)));
    rv_write(a,x);
    return clamp16(rv_mul(x,rv_coef(v))+tap);
}
static void rv_tick(int32_t l,int32_t r)
{
    uint32_t base=(uint32_t)S.regs[0x1a2/2]*8u;
    if(S.rv_pos<base||S.rv_pos>=SPU_RAM)S.rv_pos=base;
    if(!S.rv_phase){S.rv_input[0]=clamp16(l);S.rv_input[1]=clamp16(r);S.rv_phase=1;return;}
    S.rv_phase=0;
    /* No allocated work area/effect at reset: avoid touching sample RAM. */
    if(base&&(S.spucnt&0x80||S.regs[0x184/2]||S.regs[0x186/2])){
        int32_t in[2]={rv_mul((S.rv_input[0]+clamp16(l))/2,rv_coef(30)),
                       rv_mul((S.rv_input[1]+clamp16(r))/2,rv_coef(31))};
        for(unsigned c=0;c<2;c++)rv_reflect(in[c],10+c,16+c);
        for(unsigned c=0;c<2;c++)rv_reflect(in[c],18+c,25-c);
        for(unsigned c=0;c<2;c++){
            int32_t y=rv_mul(rv_read(rv_off(12+c)),rv_coef(3))+
                rv_mul(rv_read(rv_off(14+c)),rv_coef(4))+
                rv_mul(rv_read(rv_off(20+c)),rv_coef(5))+
                rv_mul(rv_read(rv_off(22+c)),rv_coef(6));
            y=rv_apf(clamp16(y),26+c,0,8);
            S.rv_wet[c]=rv_apf(y,28+c,1,9);
        }
    }else S.rv_wet[0]=S.rv_wet[1]=0;
    S.rv_pos+=2;if(S.rv_pos>=SPU_RAM)S.rv_pos=base;
}

static void generate(H *h, unsigned count)
{
    uint32_t pmon = S.regs[0x190 / 2] | (uint32_t)S.regs[0x192 / 2] << 16;
    uint32_t non = S.regs[0x194 / 2] | (uint32_t)S.regs[0x196 / 2] << 16;
    uint32_t eon = S.regs[0x198/2] | (uint32_t)S.regs[0x19a/2]<<16;
    for (unsigned n = 0; n < count; n++) {
        int32_t l = 0, r = 0, wet_l=0, wet_r=0;
        const int voices_enabled = (S.spucnt & 0x8000) != 0;
        if (voices_enabled) noise_tick();
        for (int i = 0; voices_enabled && i < 24; i++) {
            int16_t s = voice_sample(h,i, pmon, non);
            int32_t vl=(s * S.gain[2*i].level) >> 15;
            int32_t vr=(s * S.gain[2*i+1].level) >> 15;
            /* A zero waveform is not a reason to stall the envelope. */
            spu_gain_tick(&S.gain[2*i],S.v[i].vol_l);
            spu_gain_tick(&S.gain[2*i+1],S.v[i].vol_r);
            l += vl; r += vr;
            if(eon&(1u<<i)){wet_l+=vl;wet_r+=vr;}
        }
        /* SPUCNT bit 14 mutes the voice sum, not the independent CD input.
         * The CD sample clock keeps running even when voices are disabled. */
        if (!(S.spucnt & 0x4000)) l = r = wet_l = wet_r = 0;
        /* CD input */
        int16_t cl = 0, cr = 0;
        if (S.cd_read != S.cd_write) {
            uint32_t cap = sizeof S.cd_ring / sizeof S.cd_ring[0] / 2;
            uint32_t k = (S.cd_read % cap) * 2;
            cl = S.cd_ring[k];
            cr = S.cd_ring[k + 1];
            S.cd_read++;
            audit.cd_consumed++;
        }
        /* The CD controller's matrix outputs signed 16-bit samples to
         * the SPU (including its capture channels), independent of CDON.
         * Each matrix product is shifted separately before summing. */
        int16_t matrix_l = clamp16(((cl * S.cd_vol[0]) >> 7) + ((cr * S.cd_vol[3]) >> 7));
        int16_t matrix_r = clamp16(((cr * S.cd_vol[2]) >> 7) + ((cl * S.cd_vol[1]) >> 7));
        if (S.spucnt & 1) {
            int32_t vl = (int16_t)S.regs[0x1b0 / 2], vr = (int16_t)S.regs[0x1b2 / 2];
            int32_t ml = (matrix_l*vl)>>15, mr = (matrix_r*vr)>>15;
            l+=ml; r+=mr;
            if(S.spucnt&4){wet_l+=ml;wet_r+=mr;}
        }
        rv_tick(wet_l,wet_r);
        l+=rv_mul(S.rv_wet[0],(int16_t)S.regs[0x184/2]);
        r+=rv_mul(S.rv_wet[1],(int16_t)S.regs[0x186/2]);
        /* Saturate the complete voice/CD/reverb mix before main gain.
         * This also bounds the multiplication to signed 32 bits. */
        l = (clamp16(l) * S.gain[48].level) >> 15;
        r = (clamp16(r) * S.gain[49].level) >> 15;
        spu_gain_tick(&S.gain[48],S.regs[0x180/2]);
        spu_gain_tick(&S.gain[49],S.regs[0x182/2]);
        S.out[S.out_len * 2] = clamp16(l);
        S.out[S.out_len * 2 + 1] = clamp16(r);
        if (++S.out_len == 1024) {
            if (S.sink)
                S.sink(S.out, S.out_len, S.sink_user);
            S.out_len = 0;
        }
        capture_tick(h,matrix_l,matrix_r);
        if (voices_enabled) key_boundary();
        S.samples++;
    }
    for (int i = 0; i < 24; i++)
        S.regs[(i * 16 + 12) / 2] = S.v[i].adsr_vol_reg;
}

void spu_update(H *h)
{
    uint64_t now = device_now(h);
    if (now < S.last_step)
        S.last_step = now;
    uint64_t due = (now - S.last_step) / STEPS_PER_SAMPLE;
    if (!due)
        return;
    if (due > 44100) { /* long gap (e.g. host-side reset): drop, do not catch up */
        due = 44100;
        S.last_step = now;
    } else
        S.last_step += due * STEPS_PER_SAMPLE;
    generate(h,(unsigned)due);
}

/* ------------------------------------------------------------------ */
/* Registers                                                           */

static void dma4_start(H *h)
{
    if (!(S.chcr & 0x01000000u))
        return;
    /* Render elapsed samples before a DMA can overwrite live sample data. */
    spu_update(h);
    audit.dma4++;
    uint32_t words = S.bcr & 0xffffu, blocks = S.bcr >> 16;
    if (!words)
        words = 0x10000u;
    if (((S.chcr >> 9) & 3) == 1)
        words *= blocks ? blocks : 1;
    uint32_t addr = S.madr & 0x1ffffcu;
    int to_spu = S.chcr & 1;
    for (uint32_t i = 0; i < words && !h->stopped; i++, addr += 4) {
        ram_irq(h,S.transfer_addr);
        ram_irq(h,S.transfer_addr+2);
        if (to_spu) {
            uint32_t w = readmem(h, 0x80000000u | (addr & 0x1ffffcu), 4);
            for (int b = 0; b < 4; b++)
                S.ram[(S.transfer_addr + b) & (SPU_RAM - 1)] = (uint8_t)(w >> (8 * b));
        } else {
            uint32_t w = 0;
            for (int b = 0; b < 4; b++)
                w |= (uint32_t)S.ram[(S.transfer_addr + b) & (SPU_RAM - 1)] << (8 * b);
            writemem(h, 0x80000000u | (addr & 0x1ffffcu), w, 4);
        }
        S.transfer_addr = (S.transfer_addr + 4) & (SPU_RAM - 1);
        ram_irq(h,S.transfer_addr);
    }
    S.madr = addr & 0xffffffu;
    S.chcr &= ~0x11000000u;
    uint32_t old = h->dicr;
    if (h->dicr & (1u << 20))
        h->dicr |= 1u << 28;
    if ((h->dicr & 0x8000u) || ((h->dicr & 0x800000u) && ((h->dicr >> 24) & (h->dicr >> 16) & 127)))
        h->dicr |= 0x80000000u;
    if (!(old >> 31) && (h->dicr >> 31))
        h->irq_status |= 8;
}

static uint16_t reg_read(unsigned off)
{
    if (off < 0x180) {
        Voice *v = &S.v[off / 16];
        switch (off & 15) {
        case 0: return v->vol_l;
        case 2: return v->vol_r;
        case 4: return v->pitch;
        case 6: return v->start;
        case 8: return v->adsr1;
        case 10: return v->adsr2;
        case 12: return v->adsr_vol_reg;
        case 14: return v->repeat;
        }
    }
    if(off>=0x200 && off<0x260) return (uint16_t)S.gain[(off-0x200)/2].level;
    switch (off) {
    case 0x1b8: return (uint16_t)S.gain[48].level;
    case 0x1ba: return (uint16_t)S.gain[49].level;
    case 0x19c: return (uint16_t)S.endx;
    case 0x19e: return (uint16_t)(S.endx >> 16);
    case 0x1a6: return S.regs[0x1a6/2];
    case 0x1aa: return S.spucnt;
    case 0x1ae: {
        uint16_t mode = S.spucnt & 0x3f;
        uint16_t st = mode | (S.spustat & 0x40);
        if ((S.regs[0x1ac/2] & 0x000cu) && S.capture_pos >= 0x200u) st |= 0x800;
        if (mode & 0x20)
            st |= 0x80;
        if (((S.spucnt >> 4) & 3) == 2)
            st |= 0x100;
        if (((S.spucnt >> 4) & 3) == 3)
            st |= 0x200;
        return st; /* transfers complete synchronously: busy bit 10 clear */
    }
    }
    return S.regs[off / 2];
}

static void reg_write(H *h, unsigned off, uint16_t v)
{
    S.regs[off / 2] = v;
    if (off < 0x180) {
        Voice *vc = &S.v[off / 16];
        switch (off & 15) {
        case 0: vc->vol_l = v; spu_gain_write(&S.gain[off/8],v); break;
        case 2: vc->vol_r = v; spu_gain_write(&S.gain[off/8+1],v); break;
        case 4: vc->pitch = v; break;
        case 6: vc->start = v; break;
        case 8: vc->adsr1 = v; if(vc->phase) S.adsr_clock[off/16]=0; break;
        case 10: vc->adsr2 = v; if(vc->phase) S.adsr_clock[off/16]=0; break;
        case 12: vc->adsr_vol_reg = v; vc->env = (int16_t)v; break;
        case 14: vc->repeat = v; vc->repeat_addr = (uint32_t)(v & ~1u) * 8u; break;
        }
        return;
    }
    switch (off) {
    case 0x180: spu_gain_write(&S.gain[48],v); break;
    case 0x182: spu_gain_write(&S.gain[49],v); break;
    case 0x1b8: S.gain[48].level=(int16_t)v; break;
    case 0x1ba: S.gain[49].level=(int16_t)v; break;
    case 0x188: S.pending_on=(S.pending_on & 0xff0000u)|v; break;
    case 0x18a: S.pending_on=(S.pending_on & 0xffffu)|((uint32_t)(v & 0xffu)<<16); break;
    case 0x18c: S.pending_off=(S.pending_off & 0xff0000u)|v; break;
    case 0x18e: S.pending_off=(S.pending_off & 0xffffu)|((uint32_t)(v & 0xffu)<<16); break;
    case 0x1a2: S.rv_pos=(uint32_t)v*8u; break;
    case 0x1a4: ram_irq_late(h); break;
    case 0x1a6: S.transfer_addr = ((uint32_t)v * 8u) & (SPU_RAM - 1); ram_irq(h,S.transfer_addr); break;
    case 0x1a8: /* manual transfer FIFO (applied immediately) */
        ram_irq(h,S.transfer_addr);
        S.ram[S.transfer_addr] = (uint8_t)v;
        S.ram[(S.transfer_addr + 1) & (SPU_RAM - 1)] = (uint8_t)(v >> 8);
        S.transfer_addr = (S.transfer_addr + 2) & (SPU_RAM - 1);
        ram_irq(h,S.transfer_addr);
        break;
    case 0x1aa: spu_update(h);
        if ((S.spucnt & 0x8000) && !(v & 0x8000)) {
            /* Hardware disable forces voices off immediately. CD audio is
             * still sampled and obeys its separate CD input enable. */
            for (unsigned i=0;i<24;i++) {
                S.v[i].phase=0; S.v[i].env=0; S.v[i].env_wait=0; S.adsr_clock[i]=0;
                S.v[i].output=0; S.v[i].adsr_vol_reg=0;
                S.regs[(i*16+12)/2]=0;
            }
            S.pending_on=S.pending_off=0;
        }
        S.spucnt = v;
        if(!(v & 0x40)) S.spustat &= ~0x40u;
        else ram_irq_late(h);
        break;
    default: break;
    }
}

int spu_read(H *h, uint32_t p, unsigned n, uint32_t *out)
{
    if (p >= 0x1f8010c0u && p <= 0x1f8010c8u && n == 4) {
        *out = p == 0x1f8010c0u ? S.madr : p == 0x1f8010c4u ? S.bcr : S.chcr;
        return 1;
    }
    if (p < 0x1f801c00u || p >= 0x1f802000u)
        return 0;
    spu_update(h);
    unsigned off = p - 0x1f801c00u;
    if (n == 4)
        *out = reg_read(off & ~1u) | (uint32_t)reg_read((off & ~1u) + 2) << 16;
    else if (n == 2)
        *out = reg_read(off & ~1u);
    else {
        stop(h, "unsupported 8-bit SPU read", p);
        return 1;
    }
    return 1;
}

int spu_write(H *h, uint32_t p, unsigned n, uint32_t v)
{
    if (p >= 0x1f8010c0u && p <= 0x1f8010c8u && n == 4) {
        if (p == 0x1f8010c0u)
            S.madr = v & 0xffffffu;
        else if (p == 0x1f8010c4u)
            S.bcr = v;
        else {
            S.chcr = v;
            dma4_start(h);
        }
        return 1;
    }
    if (p < 0x1f801c00u || p >= 0x1f802000u)
        return 0;
    spu_update(h);
    unsigned off = p - 0x1f801c00u;
    if (n == 4) {
        reg_write(h, off & ~1u, (uint16_t)v);
        reg_write(h, (off & ~1u) + 2, (uint16_t)(v >> 16));
    } else if (n == 2) {
        reg_write(h, off & ~1u, (uint16_t)v);
    } else {
        stop(h, "unsupported 8-bit SPU write", p);
    }
    return 1;
}

#include "qs_audio.h"

#ifndef HYBRID_SPU_ADSR_H
#define HYBRID_SPU_ADSR_H
#include <stdint.h>
/* PSX-SPX ADSR bit layout and fractional envelope clock; behavior
 * cross-checked against DuckStation's SPU VolumeEnvelope/UpdateADSREnvelope. */
typedef struct { unsigned rate, mask; int down, exponential, target; } SpuAdsr;
static inline SpuAdsr spu_adsr_params(int phase,uint16_t a,uint16_t b)
{
    switch(phase){
    case 1:return (SpuAdsr){(a>>8)&127u,127,0,!!(a&0x8000),32767};
    case 2:{int target=((a&15)+1)*2048;return (SpuAdsr){((a>>4)&15u)*4,124,1,1,target>32767?32767:target};}
    case 3:return (SpuAdsr){(b>>6)&127u,127,!!(b&0x4000),!!(b&0x8000),0};
    case 4:return (SpuAdsr){(b&31u)*4,124,1,!!(b&0x20),0};
    default:return (SpuAdsr){0,0,0,0,0};
    }
}
static inline int32_t spu_adsr_step(int32_t level,uint16_t *clock,SpuAdsr a)
{
    unsigned shift=a.rate>>2;
    unsigned inc=shift>11?32768u>>(shift-11):32768u;
    if(!inc && (a.rate&a.mask)!=a.mask)inc=1;
    int32_t step=7-(int)(a.rate&3);
    if(a.down)step=-step-1;
    if(shift<11)step*=1<<(11-shift);
    if(a.exponential){
        if(a.down)step=(step*level)>>15;
        else if(level>=0x6000){
            if(a.rate<40)step>>=2;
            else if(a.rate<44){step>>=1;inc>>=1;}
            else inc>>=2;
        }
    }
    unsigned elapsed=*clock+inc;
    if(elapsed<32768){*clock=(uint16_t)elapsed;return level;}
    *clock=0;
    level+=step;
    if(level>32767)level=32767;
    if(level<(a.down?0:-32768))level=a.down?0:-32768;
    return level;
}
#endif

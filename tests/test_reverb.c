#include "../src/audio.c"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static const uint16_t room[]={0x007D,0x005B,0x6D80,0x54B8,0xBED0,0,0,0xBA80,0x5800,0x5300,0x04D6,0x0333,0x03F0,0x0227,0x0374,0x01EF,0x0334,0x01B5,0,0,0,0,0,0,0,0,0x01B4,0x0136,0x00B8,0x005C,0x8000,0x8000};
static unsigned nonzero,tail;static uint64_t energy;static unsigned frames;
static void capture(const int16_t *s,unsigned n,void*u){(void)u;for(unsigned i=0;i<n;i++,frames++){if(s[2*i]||s[2*i+1]){nonzero++;if(frames>=588)tail++;}energy+=abs(s[2*i])+abs(s[2*i+1]);}}
static void fixture(unsigned send,unsigned master,unsigned volume){audio_reset();nonzero=tail=frames=0;energy=0;audio_set_sink(capture,NULL);S.spucnt=0xc001|(send?4:0)|(master?0x80:0);S.regs[0x1a2/2]=(SPU_RAM-0x26c0)/8;S.rv_pos=S.regs[0x1a2/2]*8;memcpy(S.regs+0x1c0/2,room,sizeof room);reg_write(NULL,0x180,0x3fff);reg_write(NULL,0x182,0x3fff);S.regs[0x184/2]=S.regs[0x186/2]=volume;S.regs[0x1b0/2]=S.regs[0x1b2/2]=0x7fff;for(int i=0;i<588;i++)cd_push(i<128?12000:0,0);generate(NULL,8192);}
int main(void){fixture(0,1,0x6000);assert(nonzero==128&&!tail);uint64_t dry=energy;fixture(1,0,0x6000);assert(energy==dry&&!tail);fixture(1,1,0);assert(energy==dry&&!tail);fixture(1,1,0x6000);assert(tail>100&&energy>dry);printf("Room preset CD send: dry energy %llu, wet mix %llu, tail samples %u PASS\n",(unsigned long long)dry,(unsigned long long)energy,tail);uint32_t base=S.regs[0x1a2/2]*8;S.rv_pos=SPU_RAM-2;assert(rv_addr(2)==base);assert(rv_addr(-2)==SPU_RAM-4);S.rv_pos=base;assert(rv_addr(-2)==SPU_RAM-2);S.spucnt&=~0x80;uint32_t a=rv_addr(0);uint8_t old=S.ram[a];rv_write(0,12345);assert(S.ram[a]==old);puts("Circular RAM and write-disable PASS");audio_set_sink(NULL,NULL);return 0;}

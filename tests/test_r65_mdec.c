/* Synthetic register/DMA and save validation tests; no retail data. */
#include "mdec.h"
#include <assert.h>
#include <stdlib.h>
int main(void){
 H*h=calloc(1,sizeof *h);assert(h);h->dpcr=0x88;h->dicr=0x00830000;
 assert(mdec_write(h,0x1f801824,0x60000000));
 assert(mdec_write(h,0x1f801820,0x40000001));
 for(unsigned i=0;i<32;i++)assert(mdec_write(h,0x1f801820,0x10101010));
 assert(mdec_write(h,0x1f801820,0x60000000));
 for(unsigned i=0;i<32;i++)assert(mdec_write(h,0x1f801820,0));
 assert(mdec_valid(&h->mdec));
 /* RLE six zero DC blocks, each terminated by FE00. */
 for(unsigned i=0;i<6;i++)writemem(h,0x80180000+4*i,0xfe000000,4);
 assert(mdec_write(h,0x1f801820,0x30000006));
 assert(mdec_write(h,0x1f801080,0x180000));assert(mdec_write(h,0x1f801084,0x00010006));assert(mdec_write(h,0x1f801088,0x01000201));
 assert(!h->stopped&&h->mdec.out_count==768&&h->mdec.blocks==1&&h->mdec.dma_in==1);
 assert(mdec_write(h,0x1f801090,0x181000));assert(mdec_write(h,0x1f801094,0x000100c0));assert(mdec_write(h,0x1f801098,0x01000200));
 assert(!h->stopped&&h->mdec.out_count==0&&h->mdec.dma_out==1);
 for(unsigned i=0;i<192;i++)assert(readmem(h,0x80181000+4*i,4)==0x80808080);
 assert((h->dicr&0x83000000)==0x83000000&&(h->irq_status&8));
 assert(mdec_valid(&h->mdec));h->mdec.kind=2;h->mdec.remaining=5;h->mdec.table_pos=128;assert(!mdec_valid(&h->mdec));
 puts("R65 MDEC quant/scale, zero DC RGB24, DMA0/1, IRQ and snapshot bounds PASS");free(h);return 0;
}

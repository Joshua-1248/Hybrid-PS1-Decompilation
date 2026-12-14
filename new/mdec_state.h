#ifndef HYBRID_MDEC_STATE_H
#define HYBRID_MDEC_STATE_H
#include <stdint.h>
/* A bounded decoded-output reservoir, not a cycle-exact hardware FIFO.
 * The guest still supplies RLE words, quantization and scale tables and drains
 * macroblocks through DMA1. It is part of the machine snapshot. */
#define MDEC_OUT_CAP (512u*1024u)
typedef struct {
 uint32_t dma[2][3],control,command,remaining,kind,table_pos,block,coef,qscale;
 uint8_t quant[2][64]; int16_t scale[64],coeff[6][64];
 uint32_t out_read,out_write,out_count; uint8_t out[MDEC_OUT_CAP];
 uint64_t blocks,dma_in,dma_out;
} MdecState;
#endif

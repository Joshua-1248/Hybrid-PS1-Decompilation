#include "runtime.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
static uint32_t seed=0x36fa54e2;
static uint32_t rng(void){seed=1664525u*seed+1013904223u;return seed;}
int main(int argc,char**argv){assert(argc==2);H*h=calloc(1,sizeof *h);assert(h&&load_exe(h,argv[1]));h->limit=1000000;
 gte_write(h,1,0,0x1234ffff);assert(gte_read(h,1,0)==UINT32_MAX);
 gte_write(h,16,0,UINT32_MAX);assert(gte_read(h,16,0)==65535);
 gte_write(h,26,1,0x12348000);assert(gte_read(h,26,1)==0xffff8000u);
 gte_write(h,31,1,UINT32_MAX);assert(gte_read(h,31,1)==0xfffff000u);
 gte_write(h,12,0,1);gte_write(h,13,0,2);gte_write(h,14,0,3);gte_write(h,15,0,4);assert(gte_read(h,12,0)==2&&gte_read(h,13,0)==3&&gte_read(h,14,0)==4&&gte_read(h,15,0)==4);
 gte_write(h,28,0,0x7c1f);assert(gte_read(h,9,0)==3968&&gte_read(h,10,0)==0&&gte_read(h,11,0)==3968&&gte_read(h,29,0)==0x7c1f);gte_write(h,29,0,0);assert(gte_read(h,29,0)==0x7c1f);
 gte_write(h,30,0,0);assert(gte_read(h,31,0)==32);gte_write(h,30,0,0xff000000);assert(gte_read(h,31,0)==8);gte_write(h,30,0,0x100);assert(gte_read(h,31,0)==23);gte_write(h,31,0,99);assert(gte_read(h,31,0)==23);
 for(unsigned j=0;j<4096;j++){int32_t x[3],y[3];for(unsigned i=0;i<3;i++){uint32_t w=rng();x[i]=(int16_t)w;y[i]=(int16_t)(w>>16);gte_write(h,12+i,0,w);}int64_t v=(int64_t)x[0]*y[1]+(int64_t)x[1]*y[2]+(int64_t)x[2]*y[0]-(int64_t)x[0]*y[2]-(int64_t)x[1]*y[0]-(int64_t)x[2]*y[1];gte_nclip(h);assert(gte_read(h,24,0)==(uint32_t)v);assert(gte_read(h,31,1)==(v>INT32_MAX?0x80010000u:v<INT32_MIN?0x80008000u:0));}
 /* Execute actual R362 InitGeom through AOT, including the platform patch boundary. */
 h->pc=0x8006e2b4;h->r[31]=RETURN_PC;execute(h,0);assert(!h->stopped&&h->pc==RETURN_PC&&h->gte_patch_active&&h->irq_enabled&&(h->cop0_status&0x40000001u)==0x40000001u);assert(readmem(h,0x80097e00,4)==RETURN_PC&&readmem(h,0x8009e704,4)==0x8006e2c4u);assert(gte_read(h,29,1)==341&&gte_read(h,30,1)==256&&gte_read(h,26,1)==1000&&gte_read(h,27,1)==(uint32_t)-4194&&gte_read(h,28,1)==0x01400000&&gte_read(h,24,1)==0&&gte_read(h,25,1)==0);
 writemem(h,0x1f8003fc,0x12345678,4);assert(readmem(h,0x9f8003fc,4)==0x12345678);readmem(h,0x1f800400,4);assert(h->stopped);
 puts("GTE checks passed: register width/sign rules, FLAG, FIFOs, color conversion, leading sign bits, 4096 NCLIP arithmetic cases, real AOT InitGeom, scratchpad aliases and bounds");free(h);return 0;}

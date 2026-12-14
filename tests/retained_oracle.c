#include "runtime.h"
#include <stdint.h>
#include "oracle_offsets.h"
uintptr_t oracle_base;
#define OFN(name,type) ((type)(oracle_base+OFF_##name))
uint32_t readmem(H*h,uint32_t a,unsigned n){return OFN(readmem,uint32_t(*)(H*,uint32_t,unsigned))(h,a,n);}
void writemem(H*h,uint32_t a,uint32_t v,unsigned n){OFN(writemem,void(*)(H*,uint32_t,uint32_t,unsigned))(h,a,v,n);}
void gte_write(H*h,unsigned r,int c,uint32_t v){OFN(gte_write,void(*)(H*,unsigned,int,uint32_t))(h,r,c,v);}
uint32_t gte_read(H*h,unsigned r,int c){return OFN(gte_read,uint32_t(*)(H*,unsigned,int))(h,r,c);}
void gte_cmd(H*h,uint32_t c){OFN(gte_cmd,void(*)(H*,uint32_t))(h,c);}
void pc_store_sxy(H*h,uint32_t a,unsigned r){OFN(pc_store_sxy,void(*)(H*,uint32_t,unsigned))(h,a,r);}
void stop(H*h,const char*s,uint32_t v){OFN(stop,void(*)(H*,const char*,uint32_t))(h,s,v);}
#ifdef FRESH_R100_ORACLE
/* Dispatch defined by r100_fresh_oracle.c. */
#elif defined(RETAINED_MODEL_SEAMS)
/* Shared test seam at original data-dependent calls. Record exact arguments
 * and return a deterministic sentinel, never pretend these callees ran. */
uint32_t seam[2][16],seam_count[2];
int aot_dispatch(H*h){
 if(h->pc==0x8002a304||h->pc==0x8002a1fc){unsigned k=h->pc==0x8002a304?0:1;seam_count[k]++;for(unsigned i=0;i<4;i++)seam[k][i]=h->r[4+i];for(unsigned i=0;i<3;i++)seam[k][4+i]=readmem(h,h->r[29]+16+4*i,4);seam[k][7]=h->r[31];h->r[2]=0x12345678u+k;h->pc=h->r[31];return 1;}
 return OFN(aot_dispatch,int(*)(H*))(h);
}
#else
int aot_dispatch(H*h){return OFN(aot_dispatch,int(*)(H*))(h);}
#endif

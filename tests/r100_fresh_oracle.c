#include "runtime.h"
#include "oracle_offsets.h"
#include <assert.h>
#define OFN(name,type) ((type)(oracle_base+OFF_##name))
extern uintptr_t oracle_base;
void group_13(H*);void group_17(H*);
uint32_t pc_options;
uint32_t seam_trace[40],seam_count;
void tick(H*h,unsigned d,uint32_t v,unsigned l,uint32_t lv){OFN(tick,void(*)(H*,unsigned,uint32_t,unsigned,uint32_t))(h,d,v,l,lv);}
void md(H*h,uint32_t a,uint32_t b,int s,int d){OFN(md,void(*)(H*,uint32_t,uint32_t,int,int))(h,a,b,s,d);}
uint32_t merge_load(H*h,uint32_t a,uint32_t v,unsigned r,int l){return OFN(merge_load,uint32_t(*)(H*,uint32_t,uint32_t,unsigned,int))(h,a,v,r,l);}
void merge_store(H*h,uint32_t a,uint32_t v,int l){OFN(merge_store,void(*)(H*,uint32_t,uint32_t,int))(h,a,v,l);}
/* Explicit I/O/relocator boundaries: no claim these callees ran. */
int aot_dispatch(H*h){
 if(h->pc==0x8001ce9c){assert(seam_count==0);seam_trace[seam_count++]=h->r[4];seam_trace[seam_count++]=h->r[5];seam_trace[seam_count++]=h->r[6];h->r[2]=readmem(h,h->r[5]-4,4);h->pc=h->r[31];return 1;}
 if(h->pc==0x80029df4){assert(seam_count<40);seam_trace[seam_count++]=h->r[4];h->r[2]=0xabc;h->pc=h->r[31];return 1;}
 if(h->pc>=0x8002a0fc&&h->pc<0x8002a1fc){group_13(h);return 1;}
 if(h->pc>=0x8003213c&&h->pc<0x80032dd4){group_17(h);return 1;}
 return 0;
}

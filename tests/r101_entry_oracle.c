#include "runtime.h"
#include "oracle_offsets.h"
#include <assert.h>
#define OFN(name,type) ((type)(oracle_base+OFF_##name))
extern uintptr_t oracle_base;
void group_13(H*);void group_15(H*);void group_16(H*);
uint32_t pc_options;
uint32_t seam_trace[40],seam_count;
void tick(H*h,unsigned d,uint32_t v,unsigned l,uint32_t lv){OFN(tick,void(*)(H*,unsigned,uint32_t,unsigned,uint32_t))(h,d,v,l,lv);}
void md(H*h,uint32_t a,uint32_t b,int s,int d){OFN(md,void(*)(H*,uint32_t,uint32_t,int,int))(h,a,b,s,d);}
uint32_t merge_load(H*h,uint32_t a,uint32_t v,unsigned r,int l){return OFN(merge_load,uint32_t(*)(H*,uint32_t,uint32_t,unsigned,int))(h,a,v,r,l);}
void merge_store(H*h,uint32_t a,uint32_t v,int l){OFN(merge_store,void(*)(H*,uint32_t,uint32_t,int))(h,a,v,l);}
int aot_dispatch(H*h){if(h->pc>=0x8002a304&&h->pc<0x8002b32c){group_13(h);return 1;}if(h->pc==0x8002ffdc){group_15(h);return 1;}if(h->pc>=0x80030004&&h->pc<0x800305c4){group_16(h);return 1;}return 0;}

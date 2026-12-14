/* Shared guest-state utilities for staged ECD and model rendering routines. */
#ifndef RENDERING_DRAFT_SHARED_H
#define RENDERING_DRAFT_SHARED_H
#include "runtime.h"
static inline uint32_t rd(H*h,uint32_t a){return readmem(h,a,4);}
static inline uint32_t u16(H*h,uint32_t a){return readmem(h,a,2);}
static inline int32_t s16(H*h,uint32_t a){return (int16_t)u16(h,a);}
static inline uint32_t u8(H*h,uint32_t a){return readmem(h,a,1);}
static inline void w32(H*h,uint32_t a,uint32_t v){writemem(h,a,v,4);}
static inline void w16(H*h,uint32_t a,uint32_t v){writemem(h,a,v,2);}
static inline void w8(H*h,uint32_t a,uint32_t v){writemem(h,a,v,1);}
static inline int call(H*h,uint32_t target,uint32_t resume){
 h->r[31]=resume;h->pc=target;
 for(unsigned i=0;i<100000&&h->pc!=resume&&!h->stopped;i++)if(!aot_dispatch(h)){stop(h,"model draft dispatch",h->pc);break;}
 if(h->pc!=resume&&!h->stopped)stop(h,"model draft return",h->pc);
 return !h->stopped;
}
static inline void load_light(H*h,uint32_t a){for(unsigned i=0;i<5;i++)gte_write(h,8+i,1,rd(h,a+4*i));}
static inline void background(H*h,const uint32_t rgb[3]){for(unsigned i=0;i<3;i++)gte_write(h,13+i,1,(rgb[i]>>1)<<4);}
static inline uint32_t attenuated(uint32_t scale){return scale*220u;}
static inline uint32_t ecd_uniform_shade(H*h,uint32_t mode){
 if(mode&0x200)return u8(h,0x80101005)+32;
 int32_t s=s16(h,0x8009e748);return s<113?128:(uint32_t)(s+16);
}
#endif

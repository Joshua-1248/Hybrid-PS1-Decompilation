#ifndef RENDERER_ENTRY_SHARED_H
#define RENDERER_ENTRY_SHARED_H
#include "rendering_draft_shared.h"
/* Original packed GTE matrix load, with live register outputs at the continuation. */
static inline void renderer_matrix(H*h,uint32_t p,unsigned words){
 for(unsigned i=0;i<words;i++){
  uint32_t v=rd(h,p+4*i); h->r[12+(i<2?i:i<5?i-2:i==5?0:i==6?1:2)]=v;
  gte_write(h,i,1,v);
 }
}
#endif

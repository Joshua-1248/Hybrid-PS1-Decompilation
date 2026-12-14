#ifndef HYBRID_VERTEX_CACHE_H
#define HYBRID_VERTEX_CACHE_H
#include "runtime.h"
/* Four adjacent hash slots, primary first for compatibility with old saves.
 * All exact-address writes invalidate every candidate; do not infer depth
 * from a matching screen word at a different address. Bounded and no new
 * snapshot fields. Prefer empty/expired entries, otherwise evict oldest. */
#define PC_VERTEX_PROBES 4u
static inline unsigned vertex_hash(uint32_t a){return ((a>>2)*2654435761u)>>(32-15);}
static inline PCVertexTag *vertex_slot(H*h,uint32_t p,unsigned i){return &h->pc_vertex_tags[(vertex_hash(p)+i)&(PC_VERTEX_TAGS-1)];}
static inline void vertex_erase(H*h,uint32_t p){
 for(unsigned i=0;i<PC_VERTEX_PROBES;i++){PCVertexTag*t=vertex_slot(h,p,i);if(t->addr==p)t->v.invz=0;}
}
static inline void vertex_put(H*h,uint32_t p,PCVertex v){
 PCVertexTag*target=NULL,*oldest=NULL;uint32_t maxage=0,now=(uint32_t)h->vblanks;
 for(unsigned i=0;i<PC_VERTEX_PROBES;i++){
  PCVertexTag*t=vertex_slot(h,p,i);uint32_t age=now-t->frame;
  if(t->addr==p&&t->v.invz!=0){target=t;break;}
  if(!target&&(!t->v.invz||age>3))target=t;
  if(!oldest||age>maxage){oldest=t;maxage=age;}
 }
 if(!target)target=oldest;
 *target=(PCVertexTag){v,p,now};
}
static inline PCVertex vertex_get(H*h,uint32_t p,uint32_t raw){
 PCVertex zero={0};
 for(unsigned i=0;i<PC_VERTEX_PROBES;i++){
  PCVertexTag*t=vertex_slot(h,p,i);
  if(t->addr==p&&t->v.invz!=0&&t->v.word==raw&&(uint32_t)h->vblanks-t->frame<=3)return t->v;
 }
 return zero;
}
#endif

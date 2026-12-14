#ifndef HYBRID_VISUAL_ROWS_H
#define HYBRID_VISUAL_ROWS_H
/* Host row operations: stage source before destination, retaining row order. */
static inline unsigned visual_first(unsigned start,unsigned count,unsigned width){unsigned n=width-start;return n<count?n:count;}
static inline void visual_fill16(uint16_t*p,unsigned n,uint16_t v){for(unsigned i=0;i<n;i++)p[i]=v;}
static inline void visual_fill32(uint32_t*p,unsigned n,uint32_t v){for(unsigned i=0;i<n;i++)p[i]=v;}
static inline void visual_read_row(const uint16_t*p,const uint32_t*c,unsigned start,unsigned count,unsigned width,uint16_t*tmp,uint32_t*rgb){
 unsigned a=visual_first(start,count,width);memcpy(tmp,p+start,a*2);if(count>a)memcpy(tmp+a,p,(count-a)*2);
 if(c){memcpy(rgb,c+start,a*4);if(count>a)memcpy(rgb+a,c,(count-a)*4);}
}
static inline void visual_write_span(uint16_t*p,uint32_t*c,const uint16_t*tmp,const uint32_t*rgb,unsigned n,unsigned mask){
 if(!mask){memcpy(p,tmp,n*2);if(c)memcpy(c,rgb,n*4);return;}
 uint16_t bit=(mask&1)?0x8000:0;
 if(!(mask&2)){for(unsigned i=0;i<n;i++)p[i]=tmp[i]|bit;if(c)memcpy(c,rgb,n*4);return;}
 for(unsigned i=0;i<n;i++)if(!(p[i]&0x8000)){p[i]=tmp[i]|bit;if(c)c[i]=rgb[i];}
}
static inline void visual_write_row(uint16_t*p,uint32_t*c,unsigned start,unsigned count,unsigned width,const uint16_t*tmp,const uint32_t*rgb,unsigned mask){
 unsigned a=visual_first(start,count,width);visual_write_span(p+start,c?c+start:NULL,tmp,rgb,a,mask);
 if(count>a)visual_write_span(p,c,tmp+a,rgb+a,count-a,mask);
}
#endif

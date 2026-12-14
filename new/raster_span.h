#ifndef HYBRID_RASTER_SPAN_H
#define HYBRID_RASTER_SPAN_H
#include <stdint.h>
/* Intersection of three exact signed integer edge inequalities with one row.
 * All inputs are in the caller's original sample grid. No floating point,
 * vertex expansion, or changes to edge bias/interpolation. */
static inline int raster_span(const int64_t e[3],const int64_t bias[3],const int64_t step[3],int count,int*first,int*last){
 int a=0,b=count-1;
 for(int i=0;i<3;i++){
  int64_t q=e[i]+bias[i],st=step[i];
  if(st>0&&q<0){int64_t lo=(-q+st-1)/st;if(lo>b)return 0;if(lo>a)a=(int)lo;}
  else if(st<0){if(q<0)return 0;if(q+st*b<0)b=(int)(q/(-st));}
  else if(st==0&&q<0)return 0;
 }
 if(a>b)return 0;*first=a;*last=b;return 1;
}
#endif

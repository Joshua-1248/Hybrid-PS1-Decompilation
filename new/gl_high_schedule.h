#ifndef HYBRID_GL_HIGH_SCHEDULE_H
#define HYBRID_GL_HIGH_SCHEDULE_H
#include <stdint.h>
#include <stddef.h>
/* Original host code: each 64-lane workgroup covers a contiguous row chunk. */
static size_t glh_schedule_rows(const int32_t *rows,int height,int group,int32_t *table,size_t capacity){
 size_t n=0;
 for(int y=0;y<height;y++){
  unsigned groups=((unsigned)rows[3*y+1]+group-1)/group;
  for(unsigned x=0;x<groups;x+=64){
   if(n>=capacity||x>65535u||(unsigned)y>32767u)return 0;
   table[n++]=(int32_t)(((unsigned)y<<16)|x);
  }
 }
 return n;
}
#endif

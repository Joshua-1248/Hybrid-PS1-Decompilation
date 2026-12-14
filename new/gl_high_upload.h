#ifndef HYBRID_GL_HIGH_UPLOAD_H
#define HYBRID_GL_HIGH_UPLOAD_H
#include <stddef.h>
#include <string.h>
/* Exact prefix cache. A shorter request leaves its untouched tail valid. */
typedef struct { size_t first, count; } GLHUploadRange;
static inline GLHUploadRange glh_upload_range(const void *old,const void *now,size_t valid,size_t n){
 const unsigned char *a=old,*b=now;
 size_t common=valid<n?valid:n,lo=0,hi=common;
 enum { BLOCK=1024 };
 if(!common)return (GLHUploadRange){0,n};
 if(!memcmp(a,b,common))return (GLHUploadRange){common,n-common};
 while(lo<common){size_t k=common-lo<BLOCK?common-lo:BLOCK;if(memcmp(a+lo,b+lo,k))break;lo+=k;}
 if(n>common)return (GLHUploadRange){lo,n-lo};
 while(hi>lo){size_t k=hi-lo<BLOCK?hi-lo:BLOCK;if(memcmp(a+hi-k,b+hi-k,k))break;hi-=k;}
 return (GLHUploadRange){lo,hi-lo};
}
#endif

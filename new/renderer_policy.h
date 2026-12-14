#ifndef HYBRID_RENDERER_POLICY_H
#define HYBRID_RENDERER_POLICY_H
#include <ctype.h>
#include <string.h>
/* Presentation selection is host-only, independent of guest snapshots. */
enum { RENDERER_SOFTWARE=0, RENDERER_HARDWARE=1 };
static inline int renderer_contains(const char *s,const char *needle){
 if(!s)return 0;
 for(;*s;s++){const char *a=s,*b=needle;while(*a&&*b&&tolower((unsigned char)*a)==tolower((unsigned char)*b)){a++;b++;}if(!*b)return 1;}
 return 0;
}
static inline int renderer_gl_candidate(const char *name){return name&&(!strcmp(name,"opengl")||!strcmp(name,"opengles2"));}
/* SDL's accelerated flag alone is insufficient (Mesa llvmpipe, etc.).
 * Reject known software implementations; unknown nonempty renderer strings
 * are candidates, not a guarantee of physical hardware acceleration. */
static inline int renderer_gl_candidate_device(const char *name){
 if(!name||!*name)return 0;
 const char *bad[]={"llvmpipe","softpipe","swrast","software","swiftshader","lavapipe","gdi generic","microsoft basic render","mesa offscreen","swr rasterizer"};
 for(unsigned i=0;i<sizeof bad/sizeof *bad;i++)if(renderer_contains(name,bad[i]))return 0;
 return 1;
}
#endif

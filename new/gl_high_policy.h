#ifndef HYBRID_GL_HIGH_POLICY_H
#define HYBRID_GL_HIGH_POLICY_H
/* R57: original host policy. Read once per GL context, not per triangle.
 * Only explicit 0/1 overrides the compiled default. Replay remains opt-in. */
#include <stdlib.h>
#include <string.h>
enum { GLH_POLICY_QUAD=1, GLH_POLICY_SCHEDULE=2, GLH_POLICY_DMA_PAIR=4,
       GLH_POLICY_WARP=8, GLH_POLICY_REPLAY=16,
       GLH_POLICY_DEFAULT=15 };
static inline int glh_policy_value(const char *name,int fallback){
 const char *v=getenv(name);
 if(v&&!strcmp(v,"0"))return 0;
 if(v&&!strcmp(v,"1"))return 1;
 return fallback;
}
static inline unsigned glh_policy_load(void){
 return (glh_policy_value("HYBRID_GL_HIGH_QUAD",1)?GLH_POLICY_QUAD:0u)|
        (glh_policy_value("HYBRID_GL_HIGH_SCHEDULE",1)?GLH_POLICY_SCHEDULE:0u)|
        (glh_policy_value("HYBRID_GL_HIGH_DMA_PAIR",1)?GLH_POLICY_DMA_PAIR:0u)|
        (glh_policy_value("HYBRID_GL_HIGH_WARP",1)?GLH_POLICY_WARP:0u)|
        (glh_policy_value("HYBRID_GL_HIGH_REPLAY",0)?GLH_POLICY_REPLAY:0u);
}
#endif

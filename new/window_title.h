#ifndef HYBRID_WINDOW_TITLE_H
#define HYBRID_WINDOW_TITLE_H
#include "controls.h"
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#define HYBRID_WINDOW_TITLE "Hybrid PC"
static inline void title_append(char *out,size_t n,const char *fmt,...){
 size_t used=strlen(out);if(used>=n-1)return;
 va_list ap;va_start(ap,fmt);vsnprintf(out+used,n-used,fmt,ap);va_end(ap);
}
static inline void hybrid_window_title(char *out,size_t n,uint32_t mask,double fps,int hardware,int compute,int fallback,uint64_t native,uint64_t enhanced,const char *status,const char *stop_reason){
 if(!n)return;
 snprintf(out,n,"%s",HYBRID_WINDOW_TITLE);
 if(mask&TITLE_FPS)title_append(out,n," | %.1f fps",fps);
 if(mask&TITLE_RENDERER)title_append(out,n," | %s",hardware?(compute?"GL compute ready":"GL present/CPU"):fallback?"Software (GL fallback)":"Software");
 if((mask&TITLE_GPU_COMMITS)&&hardware)title_append(out,n," | native %llu / enhanced %llu commits",(unsigned long long)native,(unsigned long long)enhanced);
 if((mask&TITLE_STATUS)&&status&&*status)title_append(out,n," | %s",status);
 if((mask&TITLE_STOP)&&stop_reason&&*stop_reason)title_append(out,n," | stopped: %s",stop_reason);
}
#endif

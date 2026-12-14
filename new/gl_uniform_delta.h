#ifndef HYBRID_GL_UNIFORM_DELTA_H
#define HYBRID_GL_UNIFORM_DELTA_H
/* The shadow stores the largest initialized prefix. Shorter writes leave
 * the tail intact. Return one changed interval including any new words. */
typedef struct {int first,count;} GLUniformDelta;
static inline GLUniformDelta gl_uniform_delta(const int *old,int valid,const int *now,int count){
 int common=valid<count?valid:count,lo=0,hi=count;
 while(lo<common&&old[lo]==now[lo])lo++;
 if(count<=valid)while(hi>lo&&old[hi-1]==now[hi-1])hi--;
 return (GLUniformDelta){lo,hi-lo};
}
#endif

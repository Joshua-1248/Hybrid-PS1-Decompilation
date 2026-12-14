#ifndef HYBRID_QUICK_ACTIONS_H
#define HYBRID_QUICK_ACTIONS_H
#include "controls.h"
/* Host shortcuts are independent of guest input mode and release gate. */
enum { QS_SAVE_PRESS=8u, QS_LOAD_PRESS=16u, QS_PRESS_MASK=24u };
typedef struct { unsigned previous, events, pending, age; } QuickActions;
static inline unsigned qs_binding_press(const Controls *c,int device,int token){
 if(device<0||device>=3||token==-1)return 0;
 return (c->modern[device][19]==token?QS_SAVE_PRESS:0u)|(c->modern[device][20]==token?QS_LOAD_PRESS:0u);
}
static inline unsigned qs_key_press(const Controls*c,int sc){return qs_binding_press(c,CONTROL_KEY,sc);}
static inline void qs_keys_down(QuickActions *a,const Controls*c,int sc,int active){if(active)a->events|=qs_key_press(c,sc);}
static inline void qs_input_suspend(QuickActions*a){a->events&=QS_LOAD_PRESS;a->previous=QS_PRESS_MASK;a->pending&=QS_LOAD_PRESS;if(!a->pending)a->age=0;}
static inline unsigned qs_input_update_context(QuickActions*a,unsigned sample,int active,int menu_open){
 sample&=QS_PRESS_MASK;unsigned events=a->events;unsigned pressed=(sample&~a->previous)|events;a->previous=sample;a->events=0;
 if(!active){if(a->pending!=QS_LOAD_PRESS)a->pending=0;if(events&QS_LOAD_PRESS)a->pending=QS_LOAD_PRESS;return a->pending;}
 if(menu_open){pressed&=QS_LOAD_PRESS;if(a->pending==QS_SAVE_PRESS){a->pending=0;a->age=0;}}
 if(pressed){a->pending=pressed&QS_LOAD_PRESS?QS_LOAD_PRESS:QS_SAVE_PRESS;a->age=0;}
 return a->pending;
}
static inline unsigned qs_input_update(QuickActions*a,unsigned sample,int active){return qs_input_update_context(a,sample,active,0);}
static inline void qs_input_done(QuickActions*a){a->pending=0;a->age=0;}
static inline int qs_save_wait(QuickActions*a,int transient){return a->pending==QS_SAVE_PRESS&&transient&&a->age++<120;}
#endif

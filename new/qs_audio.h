#include "quicksave.h"
#include <stddef.h>
/* R62 appends command/capture state without changing the legacy prefix.
 * Accept the exact old and new section sizes; old saves have no pending
 * commands (writes were immediate) and start with an empty capture cursor. */
int qs_audio(QS*q,H*h){(void)h;
 const size_t legacy=offsetof(struct AudioState,pending_on);
 const size_t r69=offsetof(struct AudioState,gain);
 const size_t r70=offsetof(struct AudioState,gaussian_history);
 const size_t r71=offsetof(struct AudioState,melee_pending_size);
 const size_t r75=offsetof(struct AudioState,adsr_clock);
 if(!q->mode){
  AudioSink sink=S.sink;void*user=S.sink_user;S.sink=NULL;S.sink_user=NULL;
  int ok=qs_field(q,&S,sizeof S);S.sink=sink;S.sink_user=user;return ok;
 }
 uint64_t length=0;
 if(q->pos>q->size||q->size-q->pos<sizeof length){q->ok=0;return 0;}
 memcpy(&length,q->data+q->pos,sizeof length);
 if(length!=legacy&&length!=r69&&length!=r70&&length!=r71&&length!=r75&&length!=sizeof S){q->ok=0;return 0;}
 const unsigned char *payload=qs_block(q,NULL,(size_t)length);
 if(!payload)return 0;
 if(length>=r69){
  uint32_t on,off;uint16_t pos;uint8_t phase;
  memcpy(&on,payload+offsetof(struct AudioState,pending_on),sizeof on);
  memcpy(&off,payload+offsetof(struct AudioState,pending_off),sizeof off);
  memcpy(&pos,payload+offsetof(struct AudioState,capture_pos),sizeof pos);
  memcpy(&phase,payload+offsetof(struct AudioState,key_phase),sizeof phase);
  if((on|off)&0xff000000u||pos>=0x400u||(pos&1u)||phase>1){q->ok=0;return 0;}
 }
 if(length>=r70){
  for(unsigned i=0;i<50;i++){
   SpuGain g;memcpy(&g,payload+r69+i*sizeof g,sizeof g);
   if(g.clock>=32768||g.active>1){q->ok=0;return 0;}
  }
 }
 if(length>=r75){uint32_t pending,active,base;
  memcpy(&pending,payload+offsetof(struct AudioState,melee_pending_size),4);
  memcpy(&active,payload+offsetof(struct AudioState,melee_active_size),4);
  memcpy(&base,payload+offsetof(struct AudioState,melee_base),4);
  if(pending>MELEE_CAP||active>MELEE_CAP||((pending|active|base)&15)||base>=SPU_RAM){q->ok=0;return 0;}
 }
 if(length==sizeof S){
  for(unsigned i=0;i<24;i++){uint16_t clock;memcpy(&clock,payload+r75+2*i,2);if(clock>=32768){q->ok=0;return 0;}}
 }
 if(q->mode==2){
  AudioSink sink=S.sink;void*user=S.sink_user;
  memset(&S,0,sizeof S);memcpy(&S,payload,(size_t)length);
  if(length<r70){
   /* Old revisions represented sweep-mode volume as constant 0x7ffe.
    * Preserve that initial audible gain, then initialize the rate clock. */
   for(unsigned i=0;i<50;i++){
    uint16_t reg=i<48?(i%2?S.v[i/2].vol_r:S.v[i/2].vol_l):S.regs[(0x180+2*(i-48))/2];
    if(reg&0x8000u) S.gain[i].level=0x7ffe;
    spu_gain_write(&S.gain[i],reg);
   }
  }
  if(length<r71){
   /* Old saves retain only the immediate prior sample. Repeat it rather
    * than inventing the missing two historical samples. Next block replaces all three. */
   for(unsigned i=0;i<24;i++)for(unsigned j=0;j<3;j++)
    S.gaussian_history[i][j]=S.v[i].last[1];
  }
  /* Earlier saves have the old integer countdown, not a fractional clock.
   * Keep their phase and level, start a fresh clock without replaying KON. */
  if(length<sizeof S) for(unsigned i=0;i<24;i++)S.v[i].env_wait=0;
  S.sink=sink;S.sink_user=user;
 }
 return q->ok;
}

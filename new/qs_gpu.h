#include "quicksave.h"
typedef struct {int color,high,rgb,sx,sy,tw,th;} QGpu;
int qs_gpu(QS*q,H*h){
 if(q->mode==0&&!glr_sync_cpu())return 0;
 if(!qs_field(q,pkt,sizeof pkt)||!qs_field(q,pkt_vertex,sizeof pkt_vertex)||!qs_field(q,&polyline,sizeof polyline)||!qs_field(q,&pl_prev_xy,sizeof pl_prev_xy)||!qs_field(q,&pl_prev_col,sizeof pl_prev_col)||!qs_field(q,&pl_next_col,sizeof pl_next_col)||!qs_field(q,&pl_count,sizeof pl_count)||!qs_field(q,&pl_phase,sizeof pl_phase))return 0;
 QGpu m={color_owner==h&&color_px,high.owner==h&&high.px,high.owner==h&&high.rgb,high.sx,high.sy,high.tw,high.th};const void*p=qs_block(q,&m,sizeof m);if(!q->ok)return 0;if(q->mode)memcpy(&m,p,sizeof m);
 if(m.color<0||m.color>1||m.high<0||m.high>1||m.rgb<0||m.rgb>1||(m.rgb&&!m.high)||(m.high&&(m.sx<1||m.sx>8||m.sy<1||m.sy>8||m.tw<1||m.tw>4096||m.th<1||m.th>3072)))return 0;
 size_t n=m.high?(size_t)1024*512*m.sx*m.sy:0;
 #define QS_SURFACE(flag,src,stage,bytes) do{if(flag){size_t sz=(bytes);const void*r=qs_block(q,src,sz);if(!q->ok)return 0;if(q->mode==1){q->stage=malloc(sz);if(!q->stage)return 0;memcpy(q->stage,r,sz);}}}while(0)
 QS_SURFACE(m.color,color_px,color_stage,1024u*512u*4u);
 QS_SURFACE(m.high,high.px,high_stage,n*2);
 QS_SURFACE(m.rgb,high.rgb,rgb_stage,n*4);
 #undef QS_SURFACE
 if(q->mode==2){gpu_window_release(h);gpu_color_release(h);if(m.color){color_owner=h;color_px=q->color_stage;q->color_stage=NULL;}if(m.high){high.owner=h;high.px=q->high_stage;high.rgb=q->rgb_stage;q->high_stage=q->rgb_stage=NULL;high.sx=m.sx;high.sy=m.sy;high.w=1024*m.sx;high.ht=512*m.sy;high.tw=m.tw;high.th=m.th;high.suppress=0;}}
 return 1;
}

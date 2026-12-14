#include "pitch_modifier.h"
#include "pc_menu.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
static H*h;
static const uint32_t pitch=0x80156e7c;
static void put(int v){writemem(h,pitch,(uint32_t)v,4);}
static int get(void){return (int32_t)readmem(h,pitch,4);}
static void digital(int dir,int start,int expect){
 h->pc=dir<0?0x80026a68:0x80026aa4;h->r[19]=dir<0?0x1000:0x4000;
 put(start);writemem(h,0x80156e78,1,4);
 for(int i=0;i<8&&h->pc!=0x80026ad4;i++){assert(aot_dispatch(h));assert(!h->stopped);}
 assert(h->pc==0x80026ad4&&get()==expect&&readmem(h,0x80156e78,4)==0);
}
int main(void){
 h=calloc(1,sizeof*h);assert(h);h->limit=UINT64_MAX;
 for(int true3d=0;true3d<=1;true3d++)for(int modifier=0;modifier<=1;modifier++){
  pc_true_3d=true3d;pc_full_vertical_look=modifier;int limit=true3d&&modifier?1024:340;
  assert(pc_pitch_limit()==limit);
  for(int sign=-1;sign<=1;sign+=2){
   digital(sign,sign*(limit-5),sign*limit);digital(sign,sign*limit,sign*limit);digital(-sign,sign*limit,sign*(limit-16));
   put(sign*(limit-2));pc_options=PC_VERTICAL_LOOK;pc_pitch_delta=sign*16;pc_apply_analog_pitch(h);assert(get()==sign*limit);
   pc_options=PC_MODERN;h->pc_modern_scope=1;pc_modern_actions=1u<<(sign<0?10:15);put(sign*(limit-4));pc_apply_analog_pitch(h);assert(get()==sign*limit);
   put(sign*1024);pc_clamp_player_pitch(h);assert(get()==sign*limit);put(sign*100);pc_clamp_player_pitch(h);assert(get()==sign*100);
  }
 }
 pc_true_3d=pc_full_vertical_look=1;put(-1024);pc_full_vertical_look=0;pc_clamp_player_pitch(h);assert(get()==-340);
 pc_full_vertical_look=1;put(1024);pc_true_3d=0;pc_clamp_player_pitch(h);assert(get()==340);
 Controls c;controls_defaults(&c);assert(!c.true_3d&&!c.full_vertical_look);
 assert(c.saved_renderer==RENDERER_HARDWARE&&(c.saved_options&PC_WINDOW_3D)&&(c.saved_options&PC_TRUE_COLOR));
 char path[100];snprintf(path,sizeof path,"/tmp/hybrid-r135-look-%ld.cfg",(long)getpid());
 FILE *legacy=fopen(path,"w");assert(legacy);fputs("deadzone 9000\n",legacy);assert(!fclose(legacy));
 Controls d;assert(controls_load(&d,path)&&!d.true_3d&&!d.full_vertical_look);
 assert(d.saved_renderer==RENDERER_HARDWARE&&(d.saved_options&PC_WINDOW_3D)&&(d.saved_options&PC_TRUE_COLOR));
 PCMenu m={.open=1,.page=MENU_MODIFIERS,.row=8,.renderer=RENDERER_HARDWARE,.true3d_available=1,.options=PC_WINDOW_3D};
 menu_nav(&m,&c,MENU_ACCEPT);assert(!c.full_vertical_look);
 m.page=MENU_VIDEO;m.row=5;menu_nav(&m,&c,MENU_ACCEPT);assert(c.true_3d);
 m.page=MENU_MODIFIERS;m.row=8;menu_nav(&m,&c,MENU_ACCEPT);assert(c.full_vertical_look&&m.dirty);
 menu_nav(&m,&c,MENU_DOWN);assert(m.row==9);menu_nav(&m,&c,MENU_UP);assert(m.row==8);
 c.true_3d=0;menu_nav(&m,&c,MENU_LEFT);assert(!c.full_vertical_look);menu_nav(&m,&c,MENU_RIGHT);assert(!c.full_vertical_look);
 c.true_3d=1;m.true3d_available=0;menu_nav(&m,&c,MENU_RIGHT);assert(!c.full_vertical_look);
 m.true3d_available=1;m.options=0;menu_nav(&m,&c,MENU_RIGHT);assert(!c.full_vertical_look);
 m.options=PC_WINDOW_3D;m.renderer=RENDERER_SOFTWARE;menu_nav(&m,&c,MENU_RIGHT);assert(!c.full_vertical_look);
 m.renderer=RENDERER_HARDWARE;menu_nav(&m,&c,MENU_RIGHT);assert(c.full_vertical_look);
 assert(controls_save(&c,path));assert(controls_load(&d,path)&&d.true_3d&&d.full_vertical_look);
 c.true_3d=0;c.full_vertical_look=0;assert(controls_save(&c,path));assert(controls_load(&d,path)&&!d.true_3d&&!d.full_vertical_look);unlink(path);
 puts("R135 Full Vertical Look: native pad, modern digital, analog, +/-1024 limits, +/-340 restore, menu gates, default Off, legacy config and explicit persistence PASS");free(h);return 0;
}

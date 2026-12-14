#define _POSIX_C_SOURCE 200809L
#include "controls.h"
#include "pc_menu.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
int main(void){
 Controls c,d;controls_defaults(&c);
 /* Exhaust the original signed stick domain with legacy settings. */
 for(int a=-32768;a<=32767;a++)for(int r=0;r<ANALOG_COUNT;r++){
  int base=r==ANALOG_PITCH?controls_pitch_delta(a,c.deadzone):controls_axis_normalize(a,c.deadzone);
  assert(controls_motion(&c,r,a,1)==base&&controls_motion(&c,r,a,0)==base);
 }
 c.deadzone=9000;assert(controls_tuning_value(&c,TUNE_LOOK_ZONE)==9000);
 c.analog_tuning[TUNE_LOOK_ZONE]=5000;c.analog_tuning[TUNE_MOVE_ZONE]=10000;
 c.analog_tuning[TUNE_LOOK]=200;c.analog_tuning[TUNE_MOVE]=50;
 assert(controls_motion(&c,ANALOG_YAW,5000,1)==0);
 assert(controls_motion(&c,ANALOG_FORWARD,6000,1)==0);
 assert(controls_motion(&c,ANALOG_PITCH,-32768,1)==-32);
 assert(controls_motion(&c,ANALOG_YAW,32767,1)==65534);
 assert(controls_motion(&c,ANALOG_STRAFE,32767,1)==16383);
 assert(controls_motion(&c,ANALOG_FORWARD,-32768,1)==-16383);
 assert(controls_motion(&c,ANALOG_YAW,32767,0)==32767);
 c.analog_tuning[TUNE_MOVE]=200;assert(controls_motion(&c,ANALOG_FORWARD,32767,1)==32767);
 PCMenu m={.open=1,.page=MENU_CONTROLS,.row=4,.options=PC_MODERN};menu_nav(&m,&c,MENU_ACCEPT);assert(m.page==MENU_ANALOG);
 m.row=ANALOG_COUNT+TUNE_LOOK;menu_nav(&m,&c,MENU_RIGHT);assert(c.analog_tuning[TUNE_LOOK]==200);menu_nav(&m,&c,MENU_LEFT);assert(c.analog_tuning[TUNE_LOOK]==195&&m.dirty);
 menu_nav(&m,&c,MENU_CLEAR);assert(c.analog_tuning[TUNE_LOOK]==100);menu_nav(&m,&c,MENU_ACCEPT);assert(m.page==MENU_ANALOG&&!m.capture);
 m.row=ANALOG_COUNT+TUNE_MOVE_ZONE;menu_nav(&m,&c,MENU_LEFT);assert(c.analog_tuning[TUNE_MOVE_ZONE]==9000);menu_nav(&m,&c,MENU_CLEAR);assert(c.analog_tuning[TUNE_MOVE_ZONE]==-1);
 m.row=ANALOG_COUNT+TUNE_COUNT;menu_nav(&m,&c,MENU_ACCEPT);assert(m.page==MENU_CONTROLS);
 char f[128];snprintf(f,sizeof f,"/tmp/hybrid-tune-%ld.cfg",(long)getpid());assert(controls_save(&c,f)&&controls_load(&d,f)&&!memcmp(&c,&d,sizeof c));
 FILE*p=fopen(f,"w");assert(p);fputs("deadzone 12000\nanalog_tuning 0 0\nanalog_tuning 1 201\nanalog_tuning 2 32767\nanalog_tuning 3 -2\nanalog_tuning 4 100\n",p);fclose(p);assert(controls_load(&d,f));unlink(f);
 assert(controls_tuning_value(&d,TUNE_LOOK)==100&&controls_tuning_value(&d,TUNE_MOVE)==100&&controls_tuning_value(&d,TUNE_LOOK_ZONE)==12000&&controls_tuning_value(&d,TUNE_MOVE_ZONE)==12000);
 puts("R58 modern controls: 524288 legacy/modern comparisons, sensitivity, independent dead zones, slider bounds, reset, config persistence PASS");return 0;
}

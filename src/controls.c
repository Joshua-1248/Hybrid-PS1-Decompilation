#define _POSIX_C_SOURCE 200809L
#include "controls.h"
#include "pc_options.h"
#include "render_distance.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <unistd.h>
void controls_config_path(char*path,size_t n){const char*override=getenv("HYBRID_CONTROLS_CONFIG");if(override&&*override){snprintf(path,n,"%s",override);return;}ssize_t len=readlink("/proc/self/exe",path,n-1);if(len>0&&(size_t)len<n-1){path[len]=0;char *slash=strrchr(path,'/');if(slash){snprintf(slash+1,n-(size_t)(slash+1-path),"hybrid_controls.cfg");return;}}snprintf(path,n,"hybrid_controls.cfg");}
const char *const control_names[CONTROL_COUNT]={"Select","L3","R3","Start","Up","Right","Down","Left","L2","R2","L1","R1","Triangle","Circle","Cross","Square"};
const char *const modern_names[MODERN_COUNT]={"Automap toggle / Select","Mines","Run","Pause / Start","Move forward","Turn right","Move backward","Turn left","Strafe left","Strafe right","Look up","Select weapon","Jump","Use / Open","Fire","Look down","Quick turn (180)","Next weapon","Previous weapon","Quicksave","Quickload","Automap zoom in","Automap zoom out"};
const char *const analog_names[ANALOG_COUNT]={"Move forward / backward","Strafe right / left","Turn right / left","Look down / up"};
int controls_axis_index(int token){if(token>=-13&&token<=-2)return (-token-2)/2;if(token>=-49&&token<=-30)return 6+(-token-30)/2;return -1;}
int controls_axis_token(int axis,int positive){if(axis<0||axis>=AXIS_COUNT)return -1;return axis<6?-2-2*axis-!!positive:-30-2*(axis-6)-!!positive;}
uint16_t controls_swap_confirm(uint16_t b){return (b&~0x6000u)|((b&0x2000u)<<1)|((b&0x4000u)>>1);}
int controls_analog_valid(int token){return token==-1||controls_axis_index(token)>=0;}
int controls_axis_value(const int16_t axes[6],int token){
 int index=controls_axis_index(token);
 if(!axes||index<0||index>=6)return 0;
 int value=axes[index];
 if(!(-token&1))value=-value;
 if(value>32767)value=32767;
 return value;
}
void controls_defaults(Controls *c){
    memset(c,0,sizeof *c);
    c->draw_distance=c->fog_distance=PC_DISTANCE_DEFAULT;
    c->crosshair=cross_defaults();c->true_3d=0;
    c->analog_tuning[TUNE_LOOK]=c->analog_tuning[TUNE_MOVE]=100;
    c->analog_tuning[TUNE_LOOK_ZONE]=c->analog_tuning[TUNE_MOVE_ZONE]=-1;
    const int analog[ANALOG_COUNT]={-4,-3,-7,-9};
    memcpy(c->analog_axis,analog,sizeof analog);
    static const int keys[]={42,-1,-1,40,82,79,81,80,30,31,20,26,22,27,29,4};
    static const int pad[]={4,7,8,6,11,14,12,13,-11,-13,9,10,3,1,0,2};
    memcpy(c->binding[0],keys,sizeof keys);memcpy(c->binding[1],pad,sizeof pad);
    for(int i=0;i<CONTROL_COUNT;i++)c->binding[2][i]=-1;
    static const int mk[]={16,10,225,40,26,8,22,20,4,7,23,21,44,9,224,28};
    static const int mp[]={4,1,-11,6,11,14,12,13,9,10,7,3,0,2,-13,8};
    memcpy(c->modern[0],mk,sizeof mk);memcpy(c->modern[1],mp,sizeof mp);
    for(int d=0;d<3;d++)for(int i=CONTROL_COUNT;i<MODERN_COUNT;i++)c->modern[d][i]=-1;
    for(int i=0;i<CONTROL_COUNT;i++)c->modern[2][i]=-1;
    c->modern[0][16]=6; /* C */
    c->modern[0][17]=5; /* B */
    c->modern[0][18]=25; /* V */
    c->modern[0][19]=62; /* F5 */
    c->modern[0][20]=66; /* F9 */
    c->modern[0][21]=46; /* Equals / plus */
    c->modern[0][22]=45; /* Minus */
    c->modern[2][14]=1;c->modern[2][13]=3;
    memcpy(c->pad2,pad,sizeof pad);c->deadzone2=16000;c->deadzone=16000;c->joystick=-1;c->joystick2=-2;c->saved_renderer=RENDERER_HARDWARE;c->saved_options=PC_WINDOW_3D|PC_TRUE_COLOR;c->saved_clock=100;
}
int controls_axis_normalize(int16_t axis,int deadzone){
 if(deadzone<0||deadzone>=32767)return 0;
 int mag=axis<0?-(int)axis:axis;
 if(mag<=deadzone)return 0;
 if(mag>32767)mag=32767;
 int value=(mag-deadzone)*32767/(32767-deadzone);
 return axis<0?-value:value;
}
/* Rescale the active stick range to the native +/-16 pitch units per update.
 * Round away from zero so a small intentional deflection is not lost. */
int controls_pitch_delta(int16_t axis,int deadzone){
 if(deadzone<0||deadzone>=32767)return 0;
 int mag=axis<0?-(int)axis:axis;
 if(mag<=deadzone)return 0;
 if(mag>32767)mag=32767;
 int step=((mag-deadzone)*16+32766-deadzone)/(32767-deadzone);
 return axis<0?-step:step;
}
int controls_tuning_valid(int k,int v){
 return k>=0&&k<TUNE_COUNT&&(k<TUNE_LOOK_ZONE?(v>=25&&v<=200):v==-1||(v>=0&&v<=30000));
}
int controls_tuning_value(const Controls*c,int k){
 if(k<0||k>=TUNE_COUNT)return 0;
 int v=c->analog_tuning[k];if(!controls_tuning_valid(k,v))v=k<TUNE_LOOK_ZONE?100:-1;
 return v==-1?c->deadzone:v;
}
void controls_tuning_adjust(Controls*c,int k,int direction){
 if(k<0||k>=TUNE_COUNT)return;
 if(!direction){c->analog_tuning[k]=k<TUNE_LOOK_ZONE?100:-1;return;}
 int sens=k<TUNE_LOOK_ZONE,step=sens?5:1000,lo=sens?25:0,hi=sens?200:30000;
 int v=controls_tuning_value(c,k)+(direction<0?-step:step);
 c->analog_tuning[k]=v<lo?lo:v>hi?hi:v;
}
int controls_motion(const Controls*c,int role,int16_t axis,int modern){
 if(role<0||role>=ANALOG_COUNT)return 0;
 int look=role==ANALOG_YAW||role==ANALOG_PITCH;
 int zone=modern?controls_tuning_value(c,look?TUNE_LOOK_ZONE:TUNE_MOVE_ZONE):c->deadzone;
 int sens=modern?controls_tuning_value(c,look?TUNE_LOOK:TUNE_MOVE):100;
 if(role==ANALOG_PITCH){
  if(zone<0||zone>=32767)return 0;
  int mag=axis<0?-(int)axis:axis;if(mag<=zone)return 0;if(mag>32767)mag=32767;
  /* Preserve exact legacy round-away-from-zero at 100%. */
  int64_t denom=(int64_t)(32767-zone)*100;
  int delta=(int)(((int64_t)(mag-zone)*16*sens+denom-1)/denom);
  return axis<0?-delta:delta;
 }
 int v=controls_axis_normalize(axis,zone)*sens/100;
 /* Movement sensitivity changes the response, never the native speed cap.
  * Look sensitivity may exceed the stock turn rate, as requested. */
 if(!look){if(v>32767)v=32767;if(v<-32767)v=-32767;}
 return v;
}
int controls_valid(int d,int v){return d>=0&&d<3&&(v==-1||(d==CONTROL_KEY?(v>0&&v<512&&v!=69&&v!=41&&v!=43):d==CONTROL_PAD?((v>=0&&v<32)||(v<=-2&&v>=-49)):(v>=1&&v<=8)));}
int controls_load(Controls *c,const char *path){FILE*f=fopen(path,"r");if(!f)return 0;Controls t;controls_defaults(&t);char line[256];while(fgets(line,sizeof line,f)){int d,i,v;unsigned u;if(sscanf(line,"extra_cheats %u",&u)==1)t.extra_cheats=u&PCX_MASK;else if(sscanf(line,"full_vertical_look %d",&v)==1&&(v==0||v==1))t.full_vertical_look=v;else if(sscanf(line,"true_3d %d",&v)==1&&(v==0||v==1))t.true_3d=v;else if(sscanf(line,"skip_intro %d",&v)==1&&(v==0||v==1))t.skip_intro=v;else if(sscanf(line,"title_diagnostics %u",&u)==1)t.title_diagnostics=u&TITLE_DIAGNOSTICS_MASK;else if(sscanf(line,"voice_mute_mask %u",&u)==1)t.voice_mute_mask=u&PC_VOICE_MASK;else if(sscanf(line,"weapon_melee_sound %d",&v)==1&&(v==0||v==1))t.weapon_melee_sound=v;else if(sscanf(line,"draw_distance %d",&v)==1&&pc_distance_valid(v))t.draw_distance=v;else if(sscanf(line,"fog_distance %d",&v)==1&&pc_distance_valid(v))t.fog_distance=v;else if(sscanf(line,"crosshair_enabled %d",&v)==1&&(v==0||v==1))t.crosshair.enabled=v;else if(sscanf(line,"crosshair_slider %d %d",&i,&v)==2&&i>=0&&i<5&&v>=cross_min(i)&&v<=cross_max(i))t.crosshair.value[i]=v;else if(sscanf(line,"no_invincible_pushback %d",&v)==1&&(v==0||v==1))t.no_invincible_pushback=v;else if(sscanf(line,"vertical_autoaim %d",&v)==1&&(v==0||v==1))t.vertical_autoaim=v;else if(sscanf(line,"analog_tuning %d %d",&i,&v)==2&&controls_tuning_valid(i,v))t.analog_tuning[i]=v;else if(sscanf(line,"analog_axis %d %d",&i,&v)==2&&i>=0&&i<ANALOG_COUNT&&v>=-13&&controls_analog_valid(v))t.analog_axis[i]=v;else if(sscanf(line,"native_cheat_mask %u",&u)==1)t.saved_cheat_mask=u&2047u;else if(sscanf(line,"native_cheat_state %u",&u)==1)t.saved_cheat_state=u&2047u;else if(sscanf(line,"renderer %d",&v)==1&&(v==RENDERER_SOFTWARE||v==RENDERER_HARDWARE))t.saved_renderer=v;else if(sscanf(line,"options %u",&u)==1)t.saved_options=u&PC_PERSIST_MASK;else if(sscanf(line,"clock_percent %u",&u)==1&&u>=100&&u<=800&&u%25==0)t.saved_clock=u;else if(sscanf(line,"bind2 %d %d",&i,&v)==2&&i>=0&&i<CONTROL_COUNT&&controls_valid(CONTROL_PAD,v))t.pad2[i]=v;else if(sscanf(line,"deadzone2 %d",&v)==1&&v>=2000&&v<=30000)t.deadzone2=v;else if(sscanf(line,"modern_bind %d %d %d",&d,&i,&v)==3&&i>=0&&i<MODERN_COUNT&&controls_valid(d,v))t.modern[d][i]=v;else if(sscanf(line,"bind %d %d %d",&d,&i,&v)==3&&i>=0&&i<CONTROL_COUNT&&controls_valid(d,v))t.binding[d][i]=v;else if(sscanf(line,"deadzone %d",&v)==1&&v>=2000&&v<=30000)t.deadzone=v;else if(strncmp(line,"joystick ",9)==0&&sscanf(line,"joystick %d",&v)==1&&v>=-2&&v<256)t.joystick=v;else if(sscanf(line,"joystick2 %d",&v)==1&&v>=-2&&v<256)t.joystick2=v;}int ok=!ferror(f);fclose(f);if(ok)*c=t;return ok;}
int controls_save(const Controls*c,const char*path){char tmp[4096];int n=snprintf(tmp,sizeof tmp,"%s.tmp",path);if(n<0||n>=(int)sizeof tmp)return 0;FILE*f=fopen(tmp,"w");if(!f)return 0;fprintf(f,"# Hybrid PC control bindings v8\ndeadzone %d\njoystick %d\njoystick2 %d\n",c->deadzone,c->joystick,c->joystick2);for(int d=0;d<3;d++)for(int i=0;i<CONTROL_COUNT;i++)fprintf(f,"bind %d %d %d\n",d,i,c->binding[d][i]);for(int d=0;d<3;d++)for(int i=0;i<MODERN_COUNT;i++)fprintf(f,"modern_bind %d %d %d\n",d,i,c->modern[d][i]);fprintf(f,"deadzone2 %d\n",c->deadzone2);for(int i=0;i<CONTROL_COUNT;i++)fprintf(f,"bind2 %d %d\n",i,c->pad2[i]);for(int i=0;i<ANALOG_COUNT;i++)fprintf(f,"analog_axis %d %d\n",i,c->analog_axis[i]);for(int i=0;i<TUNE_COUNT;i++)fprintf(f,"analog_tuning %d %d\n",i,c->analog_tuning[i]);fprintf(f,"crosshair_enabled %d\nvertical_autoaim %d\n",!!c->crosshair.enabled,!!c->vertical_autoaim);fprintf(f,"no_invincible_pushback %d\nvoice_mute_mask %u\nweapon_melee_sound %d\n",!!c->no_invincible_pushback,c->voice_mute_mask&PC_VOICE_MASK,!!c->weapon_melee_sound);fprintf(f,"extra_cheats %u\n",c->extra_cheats&PCX_MASK);fprintf(f,"true_3d %d\nfull_vertical_look %d\n",!!c->true_3d,!!c->full_vertical_look);fprintf(f,"title_diagnostics %u\nskip_intro %d\n",c->title_diagnostics&TITLE_DIAGNOSTICS_MASK,!!c->skip_intro);fprintf(f,"draw_distance %d\nfog_distance %d\n",pc_distance_valid(c->draw_distance)?c->draw_distance:1,pc_distance_valid(c->fog_distance)?c->fog_distance:1);for(int i=0;i<5;i++)fprintf(f,"crosshair_slider %d %d\n",i,cross_clamp(i,c->crosshair.value[i]));fprintf(f,"renderer %d\n",c->saved_renderer==RENDERER_HARDWARE?RENDERER_HARDWARE:RENDERER_SOFTWARE);fprintf(f,"options %u\nclock_percent %u\nnative_cheat_mask %u\nnative_cheat_state %u\n",c->saved_options&PC_PERSIST_MASK,c->saved_clock,c->saved_cheat_mask&2047u,c->saved_cheat_state&2047u);int ok=!ferror(f);if(fclose(f)!=0)ok=0;if(ok&&rename(tmp,path)==0)return 1;remove(tmp);return 0;}
uint16_t controls_sample_hats_ex(const Controls*c,const uint8_t*k,int n,uint32_t pb,const int16_t *ax,int na,uint32_t mouse,const uint8_t *hats){uint16_t b=0;for(int i=0;i<CONTROL_COUNT;i++){int key=c->binding[0][i],p=c->binding[1][i],m=c->binding[2][i];int on=k&&key>=0&&key<n&&k[key];if(p>=0&&p<32)on|=(pb>>p)&1;else if(p<=-14&&p>=-29&&hats){unsigned token=(unsigned)(-p-14);on|=(hats[token/4]>>(token%4))&1;}else if(p<=-2&&ax){/* Adapted from AVP pc_joybinding.h: signed axis token, overflow-safe decode. */int a=controls_axis_index(p);if(a>=0&&a<na){int v=ax[a];on|=((-p&1)?v:-v)>=c->deadzone;}}if(m>0&&m<=8)on|=(mouse>>(m-1))&1;if(on)b|=(uint16_t)(1u<<i);}return b;}

uint16_t controls_sample_hats(const Controls*c,const uint8_t*k,int n,uint32_t pb,const int16_t ax[6],uint32_t mouse,const uint8_t hats[4]){return controls_sample_hats_ex(c,k,n,pb,ax,6,mouse,hats);}
uint16_t controls_sample(const Controls*c,const uint8_t*k,int n,uint32_t pb,const int16_t ax[6],uint32_t mouse){return controls_sample_hats(c,k,n,pb,ax,mouse,NULL);}

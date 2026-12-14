#include "render_distance.h"
#include "pc_menu.h"
#include "menu_glyphs.h"
#include <stdio.h>
#include <string.h>
const uint32_t cheat_address[CHEAT_COUNT]={0x800ed0e8,0x800ed0ec,0x800ed0fc,0x800ed100,0x800ed0f8,0x8009e7e0,0x8009e7ec,0x800ed110,0x8009e830,0x800ed0e0,0x800ed0e4};
static const char *cheat_names[]={"Invincibility","Infinite ammo","No clipping through doors","Freeze gameplay","Debug display","Unlock load menu","Unlock pause menu","Unlock sound menu","Unlock AI editor","Enemies/items (native debug)","Show whole map (experimental)"};
static int binding_count(const PCMenu*m){return m->page>=MENU_KEY&&m->page<=MENU_MOUSE&&(m->options&PC_MODERN)?MODERN_COUNT:CONTROL_COUNT;}
/* Native Sound Test XA channel order (JP 8008AE2C), displayed alphabetically. */
static const struct {const char *name; unsigned channel;} dialogue[] = {
 {"Ammo Collect",11},{"Custom",15},{"Game Complete",8},{"Gun Collect",12},
 {"Haha",4},{"Health Collect",13},{"Intrigued",6},{"Item Collect",14},
 {"Level Complete",7},{"Start Level",0},{"Taunt",9},{"Too Easy",5},
 {"Unexpected",2},{"Yes",3}
};
enum { DIALOGUE_COUNT=sizeof dialogue/sizeof *dialogue };
static const char *const voice_names[]={"Player Voice","Character Dialogue","Health Low","Minor damage (Uh!)","Moderate damage (Ow!)","Major damage (Aii!)","Heavy damage (Argh!)","Death Screams","Back"};
static uint32_t voice_row_bit(int p,int i){
 if(p==MENU_DIALOGUE&&i>=0&&i<DIALOGUE_COUNT)return UINT32_C(1)<<dialogue[i].channel;
 if(p==MENU_VOICE){if(i==2)return PC_VOICE_HEALTH_LOW;if(i>=3&&i<=6)return PC_VOICE_PAIN(i-3);if(i==7)return PC_VOICE_DEATH;}
 return 0;
}
static const char *const give_weapons[]={"Makenhoff MP-6","Dynacorp Viper","Arasako VRFm","Arasako Shurnin","Makenhoff C1","Arasako DF2","Dynacorp Cobra","Gleck FZ-K","Gleck FZ320","Eastern Digital PF1","Eastern Digital FF3","Makenhoff Plasma Cannon","Gleck FZ425","Arasako RP-2","Dynacorp Python","Dragonfire","George starting firearm","Akiko starting firearm","Eye starting firearm","Brad starting firearm"};
static const char *const give_keys[]={"Red","Blue","Green","Yellow"};
static const char *const give_ammo[]={"Ammo Clip","Armor Piercing","Flechette","Energy","Micro Missiles","Dragonfire Missile"};
static const char *const give_items[]={"Elder Sign","Radio Jammer","Computer Passcard","Computer","Chemical Sample 1","Chemical Sample 2","Chemical Sample 3","Chemical Sample 4","Chemical Sample 5","Chemical Sample 6","Antimatter Bomb","Alien Artifact 1","Alien Artifact 2","Alien Artifact 3","Smart Bomb","First Lock Component","Second Lock Component","Third Lock Component"};
static const char *const give_powers[]={"Image Intensifier","Respirator","Motion Tracker","Sigma Field Protection","Smart Sight","Poison","Tainted Medical Supplies","Poison Antidote","Motion Tracker Battery","Med Injector"};
static const char *const give_root[]={"Weapons","Keys","Ammo","Inventory Items","Powerups / Powerdowns","Mines","Health","Shield Generator"};
static const char *const give_mines[]={"Mines"},*const give_health[]={"Full Health","Stimpak","Biopak","Medikit","Med Injector"},*const give_shield[]={"Shield Generator"};
static const struct {const char *const *names;int count;} give_pages[]={
 {give_root,8},{give_weapons,20},{give_keys,4},{give_ammo,6},{give_items,18},{give_powers,10},{give_mines,1},{give_health,5},{give_shield,1}};
/* Only the actual deferred command is marked queued. Other commands remain
 * individually identifiable; when a non-gameplay grant is pending, wait for
 * the next live frame instead of silently replacing it. */
const char *menu_give_status(const PCMenu*m,unsigned command,const char*ready){
 unsigned active=m->give_pending?m->give_pending:m->give_queued;
 return active==command?"Queued":active?"Wait":ready;
}
static uint32_t extra_bit(int p,int i){if(p==MENU_MODIFIERS&&i>=9&&i<=10)return 1u<<(i-9);if(p==MENU_CHEATS&&i==15)return PCX_FREEZE_TIMER;if(p==MENU_CHEATS&&i==17)return PCX_INFINITE_MINES;return 0;}
static int rows(const PCMenu*m){int p=m->page;int bc=binding_count(m);return p>=MENU_GIVE_ROOT?give_pages[p-MENU_GIVE_ROOT].count+(p==MENU_GIVE_ROOT?1:2):p==MENU_VOICE?9:p==MENU_DIALOGUE?DIALOGUE_COUNT+1:p==MENU_DIAGNOSTICS?6:p==MENU_MISC?2:p==MENU_ROOT?9:p==MENU_CHEATS?20:p==MENU_DEBUG?7:p==MENU_CONTROLS?8:p==MENU_ANALOG?ANALOG_COUNT+1+((m->options&PC_MODERN)?TUNE_COUNT:0):p==MENU_CROSSHAIR?7:p==MENU_MODIFIERS?12:p==MENU_ENHANCE?12:p==MENU_PREF?11:p==MENU_VIDEO?7:(p>=MENU_ENHANCE&&p<=MENU_PREF)?2:(p==MENU_PAD||p==MENU_PAD2)?bc+3:bc+1;}
static uint32_t opt_bit(int p,int i){
 if(p==MENU_CHEATS){if(i==6)return PC_CANNOT_DIE;if(i==7)return PC_RAPID_FIRE;if(i==8)return PC_NO_RELOAD;if(i==11)return PC_MOON_JUMP;if(i==13)return PC_FULL_NOCLIP;}
 if(p==MENU_ENHANCE&&i==0)return PC_FPS;
 if(p==MENU_ENHANCE&&i==2)return PC_VERTICAL_LOOK;
 if(p==MENU_ENHANCE&&i==3)return PC_ANALOG_MOVE;
 if(p==MENU_ENHANCE&&i==4)return PC_WINDOW_3D;
 if(p==MENU_ENHANCE&&i==5)return PC_VERTICAL_RAY;
 if(p==MENU_ENHANCE&&i==6)return PC_GEOMETRY_CRACK_FIX;
 if(p==MENU_ENHANCE&&i==7)return PC_MICRO_OPT;
 if(p==MENU_VIDEO&&i==0)return PC_NO_DITHER;
 if(p==MENU_VIDEO&&i==1)return PC_NO_AFFINE;
 if(p==MENU_VIDEO&&i==2)return PC_NO_WARP;
 if(p==MENU_VIDEO&&i==3)return PC_TRUE_COLOR;
 if(p==MENU_PREF&&i==0)return PC_NO_LOOKAHEAD;
 if(p==MENU_PREF&&i==1)return PC_NO_TURN_ACCEL;
 if(p==MENU_PREF&&i==2)return PC_NO_VERTICAL_AIM;
 if(p==MENU_PREF&&i==3)return PC_NO_AUTO_CENTER;
 if(p==MENU_PREF&&i==4)return PC_NO_TARGET_LOCK;
 if(p==MENU_PREF&&i==5)return PC_ALWAYS_RUN;
 if(p==MENU_PREF&&i==7)return PC_ENGLISH;
 if(p==MENU_MODIFIERS&&i==2)return PC_AIR_CONTROL;
 if(p==MENU_MODIFIERS&&i==3)return PC_SWAP_CONFIRM;
 if(p==MENU_MODIFIERS&&i==4)return PC_HIDE_INVINCIBLE_DAMAGE;
 if(p==MENU_MODIFIERS&&i==5)return PC_STRAFE_BACK;
 if(p==MENU_MODIFIERS&&i==6)return PC_STRAFE_FORWARD;
 if(p==MENU_MODIFIERS&&i<2)return i==0?PC_PANT10:PC_PAIN13;
 return 0;
}
static const char* opt_name(int p,int i){
 if(p==MENU_CHEATS&&i==13)return "Full no-clipping (experimental)";
 if(p==MENU_CHEATS)return i==6?"Cannot die":i==7?"Rapid fire":i==11?"Moon jump (experimental)":"Infinite ammo - no reload";
 if(p==MENU_ENHANCE&&i==4)return "Window-resolution 3D (experimental)";
 if(p==MENU_ENHANCE&&i==5)return "Vertical aiming ray (experimental)";
 if(p==MENU_ENHANCE&&i==6)return "Geometry crack fix";
 if(p==MENU_ENHANCE&&i==7)return "Micro-Optimizations";
 if(p==MENU_ENHANCE)return i==0?"60 FPS (experimental paired hack)":i==2?"Vertical analog look (experimental)":"Analog movement / turn (experimental)";
 if(p==MENU_VIDEO&&i==3)return "True Color (Full)";
 if(p==MENU_VIDEO)return i==0?"Dithering":i==1?"Affine texture mapping (experimental)":"PSX geometry warping (experimental)";
 if(p==MENU_PREF&&i==4)return "Auto-aim / target acquisition";
 if(p==MENU_PREF&&i==5)return "Always run";
 if(p==MENU_PREF&&i==6)return "Player voice";
 if(p==MENU_PREF&&i==7)return "Language (next screen load)";
 if(p==MENU_MODIFIERS&&i==2)return "Mid-air movement";
 if(p==MENU_MODIFIERS&&i==3)return "Swap Circle / Cross";
 if(p==MENU_MODIFIERS&&i==4)return "Hide damage indicators when invincible";
 if(p==MENU_MODIFIERS&&i==5)return "Strafe speed = backpedal speed";
 if(p==MENU_MODIFIERS&&i==6)return "Strafe speed = forward speed";
 if(p==MENU_PREF)return i==0?"Auto-lookahead (combined override)":i==1?"Turn acceleration (experimental)":i==2?"Vertical camera tracking":"Auto-center view";
 return i==0?"Heavy panting at 10 health or less":"High pain threshold (13)";
}
void menu_toggle(PCMenu*m){m->open=!m->open;m->page=MENU_ROOT;m->row=0;m->capture=0;}
void menu_nav(PCMenu*m,Controls*c,int a){if(!m->open)return;int p=m->page,i=m->row,bc=binding_count(m),d=p==MENU_PAD2?CONTROL_PAD:p-MENU_KEY;uint32_t xb=extra_bit(p,i);
 if(xb&&(a==MENU_ACCEPT||a==MENU_LEFT||a==MENU_RIGHT||a==MENU_CLEAR)){if(a==MENU_LEFT||a==MENU_CLEAR)c->extra_cheats&=~xb;else if(a==MENU_RIGHT)c->extra_cheats|=xb;else c->extra_cheats^=xb;m->dirty=1;return;}
 if(p==MENU_CHEATS&&a==MENU_ACCEPT&&i==16){if(!m->give_queued&&!m->give_pending)m->give_pending=GIVE_CURE;return;}
 if(p==MENU_CHEATS&&a==MENU_ACCEPT&&i==18){m->page=MENU_GIVE_ROOT;m->row=0;return;}
 if(p>=MENU_GIVE_ROOT){int n=rows(m),g=p-MENU_GIVE_ROOT;if(a==MENU_UP)m->row=(i+n-1)%n;else if(a==MENU_DOWN)m->row=(i+1)%n;else if(a==MENU_BACK||(a==MENU_ACCEPT&&i==n-1)){m->page=g?MENU_GIVE_ROOT:MENU_CHEATS;m->row=g?g-1:18;}else if(a==MENU_ACCEPT){if(!g){m->page=MENU_GIVE_WEAPONS+i;m->row=0;}else if(!m->give_queued&&!m->give_pending)m->give_pending=GIVE_COMMAND(g,i==n-2?GIVE_ALL:i+1);}return;}
 int *bindings=p==MENU_PAD2?c->pad2:(d>=0&&d<3?((m->options&PC_MODERN)?c->modern[d]:c->binding[d]):NULL);if(p==MENU_MODIFIERS&&i==8&&(a==MENU_ACCEPT||a==MENU_LEFT||a==MENU_RIGHT||a==MENU_CLEAR)){
 int available=c->true_3d&&m->true3d_available&&m->renderer==RENDERER_HARDWARE&&(m->options&PC_WINDOW_3D);
 if(a==MENU_LEFT||a==MENU_CLEAR)c->full_vertical_look=0;
 else if(available)c->full_vertical_look=a==MENU_RIGHT?1:!c->full_vertical_look;
 m->dirty=1;return;
}if(p==MENU_MISC){
 if(a==MENU_UP||a==MENU_DOWN)m->row=1-i;
 else if(a==MENU_BACK||(a==MENU_ACCEPT&&i==1)){m->page=MENU_ROOT;m->row=7;}
 else if(i==0&&(a==MENU_ACCEPT||a==MENU_LEFT||a==MENU_RIGHT||a==MENU_CLEAR)){
  c->skip_intro=a==MENU_RIGHT?1:(a==MENU_LEFT||a==MENU_CLEAR)?0:!c->skip_intro;m->dirty=1;
 }return;
}if(p==MENU_DIAGNOSTICS){
 if(a==MENU_UP)m->row=(i+5)%6;
 else if(a==MENU_DOWN)m->row=(i+1)%6;
 else if(a==MENU_BACK||(a==MENU_ACCEPT&&i==5)){m->page=MENU_ROOT;m->row=6;}
 else if(i>=0&&i<5&&(a==MENU_ACCEPT||a==MENU_LEFT||a==MENU_RIGHT||a==MENU_CLEAR)){
  uint32_t b=1u<<i;if(a==MENU_LEFT||a==MENU_CLEAR)c->title_diagnostics&=~b;else if(a==MENU_RIGHT)c->title_diagnostics|=b;else c->title_diagnostics^=b;m->dirty=1;
 }return;
}if(p==MENU_PREF&&i==6&&(a==MENU_LEFT||a==MENU_RIGHT)){if(a==MENU_LEFT)m->options|=PC_NO_PLAYER_VOICE;else m->options&=~PC_NO_PLAYER_VOICE;m->dirty=1;return;}if(p==MENU_VOICE||p==MENU_DIALOGUE){
 if(a==MENU_UP)m->row=(i+rows(m)-1)%rows(m);
 else if(a==MENU_DOWN)m->row=(i+1)%rows(m);
 else if(a==MENU_BACK||(a==MENU_ACCEPT&&i==rows(m)-1)){m->page=p==MENU_DIALOGUE?MENU_VOICE:MENU_PREF;m->row=p==MENU_DIALOGUE?1:6;}
 else if(p==MENU_VOICE&&i==1&&a==MENU_ACCEPT){m->page=MENU_DIALOGUE;m->row=0;}
 else if(a==MENU_ACCEPT||a==MENU_LEFT||a==MENU_RIGHT){
  uint32_t bit=voice_row_bit(p,i);
  if(bit){if(a==MENU_LEFT)c->voice_mute_mask|=bit;else if(a==MENU_RIGHT)c->voice_mute_mask&=~bit;else c->voice_mute_mask^=bit;m->dirty=1;}
  else if(p==MENU_VOICE&&i==0){if(a==MENU_LEFT)m->options|=PC_NO_PLAYER_VOICE;else if(a==MENU_RIGHT)m->options&=~PC_NO_PLAYER_VOICE;else m->options^=PC_NO_PLAYER_VOICE;m->dirty=1;}
 }
 return;
}if(p==MENU_ENHANCE&&(i==9||i==10)&&(a==MENU_LEFT||a==MENU_RIGHT||a==MENU_ACCEPT||a==MENU_CLEAR)){int *v=i==9?&c->draw_distance:&c->fog_distance;*v=a==MENU_CLEAR?PC_DISTANCE_DEFAULT:pc_distance_cycle(*v,a==MENU_LEFT?-1:1);m->dirty=1;return;}if(m->capture){if(a==MENU_CLEAR&&p==MENU_ANALOG&&i<ANALOG_COUNT){c->analog_axis[i]=-1;m->capture=0;m->dirty=1;}else if(a==MENU_BACK)m->capture=0;else if(a==MENU_CLEAR&&d>=0&&d<3&&i<binding_count(m)){bindings[i]=-1;m->capture=0;m->dirty=1;}return;}if(p==MENU_CROSSHAIR&&(a==MENU_LEFT||a==MENU_RIGHT||a==MENU_ACCEPT)&&i<6){if(i==0)c->crosshair.enabled=a==MENU_LEFT?0:a==MENU_RIGHT?1:!c->crosshair.enabled;else {int k=i-1;c->crosshair.value[k]=cross_clamp(k,c->crosshair.value[k]+(a==MENU_LEFT?-1:1)*cross_step(k));}m->dirty=1;return;}if(p==MENU_ANALOG&&(m->options&PC_MODERN)&&i>=ANALOG_COUNT&&i<ANALOG_COUNT+TUNE_COUNT&&(a==MENU_LEFT||a==MENU_RIGHT||a==MENU_CLEAR||a==MENU_ACCEPT)){if(a!=MENU_ACCEPT){controls_tuning_adjust(c,i-ANALOG_COUNT,a==MENU_CLEAR?0:a==MENU_LEFT?-1:1);m->dirty=1;}return;}if(a==MENU_UP)m->row=(i+rows(m)-1)%rows(m);else if(a==MENU_DOWN)m->row=(i+1)%rows(m);else if(a==MENU_BACK){if(p==MENU_ROOT)menu_toggle(m);else {if(p==MENU_CROSSHAIR){m->page=MENU_PREF;m->row=9;return;}m->page=p==MENU_ANALOG?MENU_CONTROLS:p==MENU_DEBUG?MENU_CHEATS:(p==MENU_CONTROLS||p==MENU_CHEATS||p>=MENU_ENHANCE)?MENU_ROOT:MENU_CONTROLS;m->row=0;}}else if((a==MENU_LEFT||a==MENU_RIGHT||a==MENU_ACCEPT)&&p==MENU_VIDEO&&i==5){c->true_3d=a==MENU_LEFT?0:a==MENU_RIGHT?1:!c->true_3d;m->dirty=1;}else if((a==MENU_LEFT||a==MENU_RIGHT||a==MENU_ACCEPT)&&p==MENU_VIDEO&&i==4){m->renderer=a==MENU_LEFT?RENDERER_SOFTWARE:a==MENU_RIGHT?RENDERER_HARDWARE:!m->renderer;m->renderer_fallback=0;}else if((a==MENU_LEFT||a==MENU_RIGHT)&&p==MENU_ENHANCE&&i==1){int v=(m->clock_percent?m->clock_percent:100)+(a==MENU_RIGHT?25:-25);if(v>=100&&v<=800)m->clock_percent=v;}else if((a==MENU_LEFT||a==MENU_RIGHT)&&(p==MENU_PAD||p==MENU_PAD2)&&i==binding_count(m)+1){int *choice=p==MENU_PAD?&c->joystick:&c->joystick2;int v=*choice+(a==MENU_RIGHT?1:-1);if(a==MENU_LEFT&&v>=m->devices)v=m->devices-1;if(v>=-2&&v<m->devices&&v<256){*choice=v;m->dirty=1;}}else if((a==MENU_LEFT||a==MENU_RIGHT)&&(p==MENU_PAD||p==MENU_PAD2)&&i==binding_count(m)){int *zone=p==MENU_PAD2?&c->deadzone2:&c->deadzone;int z=*zone+(a==MENU_RIGHT?1000:-1000);if(z>=2000&&z<=30000){*zone=z;m->dirty=1;}}else if(a==MENU_CLEAR&&p==MENU_ANALOG&&i<ANALOG_COUNT){c->analog_axis[i]=-1;m->dirty=1;}else if(a==MENU_CLEAR&&d>=0&&d<3&&i<binding_count(m)){bindings[i]=-1;m->dirty=1;}else if(a==MENU_ACCEPT){if(p==MENU_ROOT){if(i<8){static const int pages[]={MENU_CONTROLS,MENU_CHEATS,MENU_ENHANCE,MENU_VIDEO,MENU_PREF,MENU_MODIFIERS,MENU_DIAGNOSTICS,MENU_MISC};m->page=pages[i];m->row=0;}else menu_toggle(m);}else if(p==MENU_CROSSHAIR){m->page=MENU_PREF;m->row=9;}else if(p==MENU_MODIFIERS&&i==7){c->no_invincible_pushback=!c->no_invincible_pushback;m->dirty=1;}else if(p==MENU_PREF&&i==6){m->page=MENU_VOICE;m->row=0;}else if(p==MENU_ENHANCE&&i==8){c->weapon_melee_sound=!c->weapon_melee_sound;m->dirty=1;}else if(p==MENU_PREF&&i==8){c->vertical_autoaim=!c->vertical_autoaim;m->dirty=1;}else if(p==MENU_PREF&&i==9){m->page=MENU_CROSSHAIR;m->row=0;}else if(opt_bit(p,i)){uint32_t b=opt_bit(p,i);m->options^=b;if((m->options&b)&&b==PC_STRAFE_BACK)m->options&=~PC_STRAFE_FORWARD;if((m->options&b)&&b==PC_STRAFE_FORWARD)m->options&=~PC_STRAFE_BACK;}else if(p==MENU_ENHANCE&&i==1){unsigned v=m->clock_percent?m->clock_percent:100;m->clock_percent=v==800?100:v+25;}else if(p==MENU_ANALOG){if(i<ANALOG_COUNT)m->capture=1;else{m->page=MENU_CONTROLS;m->row=4;}}else if(p>=MENU_ENHANCE){m->page=MENU_ROOT;m->row=0;}else if(p==MENU_CHEATS||p==MENU_DEBUG){if(p==MENU_CHEATS&&i==12){if(!m->give_queued&&!m->give_pending)m->give_pending=GIVE_LEGACY;}else if(p==MENU_CHEATS&&i==14){m->kill_pending=1;}else if(p==MENU_CHEATS&&i==5){m->page=MENU_DEBUG;m->row=0;}else if(p==MENU_DEBUG&&(i==4||i==5)){unsigned req=i==4?PC_DEBUG_AI:PC_DEBUG_SCREEN;m->debug_request=m->debug_queued==req?PC_DEBUG_CANCEL:req;m->debug_queued=m->debug_request==PC_DEBUG_CANCEL?0u:req;if(m->debug_queued)menu_toggle(m);}
else if((p==MENU_CHEATS&&i==19)||(p==MENU_DEBUG&&i==6)){m->page=p==MENU_DEBUG?MENU_CHEATS:MENU_ROOT;m->row=0;}else {unsigned bit=1u<<(p==MENU_DEBUG?i+5:i);m->cheat_pending^=bit;m->cheat_state^=bit;}}else if(p==MENU_CONTROLS){if(i<3){m->page=MENU_KEY+i;m->row=0;}else if(i==3){m->page=MENU_PAD2;m->row=0;}else if(i==4){m->page=MENU_ANALOG;m->row=0;}else if(i==6){m->options^=PC_MODERN;}else if(i==5){uint32_t saved=c->saved_options;unsigned clock=c->saved_clock,cm=c->saved_cheat_mask,cs=c->saved_cheat_state;int renderer=c->saved_renderer,aim=c->vertical_autoaim,pushback=c->no_invincible_pushback,melee=c->weapon_melee_sound,draw=c->draw_distance,fog=c->fog_distance,skip=c->skip_intro,true3d=c->true_3d,full_look=c->full_vertical_look;uint32_t voice=c->voice_mute_mask,title=c->title_diagnostics,extra=c->extra_cheats;CrosshairSettings cross=c->crosshair;controls_defaults(c);c->extra_cheats=extra;c->skip_intro=skip;c->true_3d=true3d;c->full_vertical_look=full_look;c->title_diagnostics=title;c->weapon_melee_sound=melee;c->draw_distance=draw;c->fog_distance=fog;c->voice_mute_mask=voice;c->vertical_autoaim=aim;c->no_invincible_pushback=pushback;c->crosshair=cross;c->saved_renderer=renderer;c->saved_options=saved;c->saved_clock=clock;c->saved_cheat_mask=cm;c->saved_cheat_state=cs;m->dirty=1;}else {m->page=MENU_ROOT;m->row=0;}}else if(i<binding_count(m))m->capture=1;else if((p!=MENU_PAD&&p!=MENU_PAD2)||i==bc+2){m->page=MENU_CONTROLS;m->row=0;}}}
int menu_bind(PCMenu*m,Controls*c,int d,int v){if(m->open&&m->capture&&m->page==MENU_ANALOG){if(d!=CONTROL_PAD||m->row>=ANALOG_COUNT||v==-1||v< -13||!controls_analog_valid(v))return 0;c->analog_axis[m->row]=v;m->dirty=1;m->capture=0;return 1;}if(!m->open||!m->capture||(m->page!=MENU_KEY+d&&!(m->page==MENU_PAD2&&d==CONTROL_PAD))||m->row>=binding_count(m)||!controls_valid(d,v)||v==-1)return 0;(m->page==MENU_PAD2?c->pad2:((m->options&PC_MODERN)?c->modern[d]:c->binding[d]))[m->row]=v;m->dirty=1;m->capture=0;return 1;}
/* 640x480 host canvas. Layout is independent of guest display modes. */
enum { MENU_W=640, MENU_H=480, LABEL_X=24, VALUE_X=392, RIGHT_X=616,
       FOOT_Y=432, ROW_LIMIT=410, LINE_H=14, ROW_PAD=6 };
static void box(uint32_t*p,int x,int y,int w,int h,uint32_t color){for(int j=y;j<y+h&&j<MENU_H;j++)for(int i=x;i<x+w&&i<MENU_W;i++)if(i>=0&&j>=0)p[j*MENU_W+i]=color;}
static void text(uint32_t*p,int x,int y,const char*s,uint32_t color,int scale){for(;*s&&x+8*scale<=MENU_W;s++,x+=8*scale){unsigned n=(unsigned char)*s;if(n<32||n>126)n='?';for(int j=0;j<12;j++)for(int i=0;i<8;i++)if(menu_glyphs[n-32][j]&(1u<<i))box(p,x+i*scale,y+j*scale,scale,scale,color);}}
/* Wrap at spaces when possible; split long unbroken device identifiers.
 * The measurement pass uses the exact same algorithm as the drawing pass. */
static int wrap(uint32_t*p,int x,int y,const char*s,int cols,uint32_t color){
 int lines=0;char line[80];
 while(*s){while(*s==' ')s++;if(!*s)break;
  int len=0,last=-1;while(s[len]&&len<cols){if(s[len]==' ')last=len;len++;}
  if(s[len]&&s[len]!=' '&&last>0)len=last;
  memcpy(line,s,(size_t)len);line[len]=0;
  if(p)text(p,x,y+lines*LINE_H,line,color,1);
  lines++;s+=len;
 }
 return lines?lines:1;
}
typedef struct { char label[96], value[272]; int height; } MenuRow;
static void row_content(const PCMenu*m,const Controls*c,int i,MenuRow*r,const char*(*name)(int,int),const char*device){
 const char *label="Back",*value="";char tmp[272];
 static const char*root[]={"Controls","Cheats","Enhancements","Video","Preferences","Modifiers","Diagnostics","Miscellaneous","Resume game"};
 static const char*con[]={"Keyboard","Player 1 Gamepad / Joystick","Mouse","Player 2 Gamepad / Joystick","Analog axis bindings (Player 1)","Reset all bindings to defaults","Control type","Back"};
 int p=m->page;uint32_t bit=opt_bit(p,i);
 if(p>=MENU_GIVE_ROOT){int g=p-MENU_GIVE_ROOT,n=give_pages[g].count;if(i<n)label=give_pages[g].names[i];else if(g&&i==n)label="All";if(g&&i<rows(m)-1)value=menu_give_status(m,GIVE_COMMAND(g,i==n?GIVE_ALL:i+1),"Give");}
 else if(extra_bit(p,i)){label=p==MENU_MODIFIERS?(i==9?"Remove Poison Pickups":"Remove Tainted Medical Supplies Pickups"):(i==15?"Freeze Countdown Timer":"Infinite Mines");value=c->extra_cheats&extra_bit(p,i)?"On":"Off";}
 else if(p==MENU_CHEATS&&i==16){label="Cure Tainted Medical Supplies Poison Effect";value=menu_give_status(m,GIVE_CURE,"Cure");}
 else if(p==MENU_CHEATS&&i==18)label="Give...";
 else if(p==MENU_ROOT)label=root[i];
 else if(p==MENU_MISC&&i==0){label="Skip Intro";value=c->skip_intro?"On":"Off";}
 else if(p==MENU_MISC)label="Back";
 else if(p==MENU_DIAGNOSTICS&&i<5){static const char*labels[]={"Window title: FPS","Window title: Renderer","Window title: GPU commit counts","Window title: Game status / Quicksave","Window title: Development stop reason"};label=labels[i];value=c->title_diagnostics&(1u<<i)?"On":"Off";}
 else if(p==MENU_DIAGNOSTICS)label="Back";
 else if(p==MENU_CONTROLS){label=con[i];if(i==6)value=m->options&PC_MODERN?"Modern":"Classic";if(i==4&&(m->options&PC_MODERN))label="Modern analog controls / sensitivity";}
 else if(p==MENU_PREF&&i==6){label="Player Voice";value=m->options&PC_NO_PLAYER_VOICE?"Off >":"On >";}
 else if(p==MENU_ENHANCE&&i==8){label="Weapon-specific melee sounds";value=c->weapon_melee_sound?"On":"Off";}
 else if(p==MENU_ENHANCE&&(i==9||i==10)){int n=i==9?c->draw_distance:c->fog_distance;label=i==9?"Draw Distance":"Fog Distance";if(n==PC_DISTANCE_UNLIMITED)value="Unlimited";else{snprintf(tmp,sizeof tmp,"%dx",pc_distance_valid(n)?n:1);value=tmp;}}
 else if(p==MENU_VOICE){label=voice_names[i];uint32_t mask=voice_row_bit(p,i);if(i==0)value=m->options&PC_NO_PLAYER_VOICE?"Off":"On";else if(i==1)value="Configure";else if(mask)value=c->voice_mute_mask&mask?"Off":"On";}
 else if(p==MENU_DIALOGUE){if(i<DIALOGUE_COUNT){label=dialogue[i].name;value=c->voice_mute_mask&voice_row_bit(p,i)?"Off":"On";}}
 else if(bit){label=opt_name(p,i);value=bit==PC_ENGLISH?((m->options&bit)?"English":"Japanese"):(((m->options&bit)!=0)^((bit==PC_NO_DITHER)||(bit==PC_NO_AFFINE)||(bit==PC_NO_WARP)||(bit==PC_NO_LOOKAHEAD)||(bit==PC_NO_TURN_ACCEL)||(bit==PC_NO_VERTICAL_AIM)||(bit==PC_NO_AUTO_CENTER)||(bit==PC_NO_TARGET_LOCK)||(bit==PC_NO_PLAYER_VOICE)))?"On":"Off";}
 else if(p==MENU_VIDEO&&i==5){label="True 3D Rendering";value=c->true_3d?"On":"Off";}
 else if(p==MENU_VIDEO&&i==4){label="Renderer";value=m->renderer==RENDERER_HARDWARE?"Hardware (OpenGL)":m->renderer_fallback?"Software (OpenGL unavailable)":"Software";}
 else if(p==MENU_ENHANCE&&i==1){label="PSX CPU overclock (Left/Right)";snprintf(tmp,sizeof tmp,"%u%%",m->clock_percent?m->clock_percent:100);value=tmp;}
 else if(p==MENU_ANALOG){if(i<ANALOG_COUNT){label=analog_names[i];value=i==m->row&&m->capture?"Move axis in named direction...":name(CONTROL_PAD,c->analog_axis[i]);}else if((m->options&PC_MODERN)&&i<ANALOG_COUNT+TUNE_COUNT){static const char*labels[]={"Look sensitivity (Left/Right)","Move sensitivity (Left/Right)","Look dead zone (Left/Right)","Move dead zone (Left/Right)"};int k=i-ANALOG_COUNT,v=controls_tuning_value(c,k),sense=k<TUNE_LOOK_ZONE;int n=sense?(v-25)*12/175:v*12/30000;char bar[13];for(int j=0;j<12;j++)bar[j]=j<n?'=':j==n?'|':'-';bar[12]=0;label=labels[k];snprintf(tmp,sizeof tmp,"[%s] %d%%",bar,sense?v:(v*100+16383)/32767);value=tmp;}}
 else if(p==MENU_MODIFIERS&&i==8){label="Full Vertical Look";value=!(c->true_3d&&m->true3d_available&&m->renderer==RENDERER_HARDWARE&&(m->options&PC_WINDOW_3D))?"Requires True 3D":c->full_vertical_look?"On":"Off";}
 else if(p==MENU_MODIFIERS&&i==7){label="No damage pushback when invincible";value=c->no_invincible_pushback?"On":"Off";}
 else if(p==MENU_PREF&&i==8){label="Vertical Auto-Aim (shots)";value=c->vertical_autoaim?"On":"Off";}
 else if(p==MENU_PREF&&i==9){label="Crosshair";value=c->crosshair.enabled?"On - configure":"Off - configure";}
 else if(p==MENU_CROSSHAIR&&i==0){label="Crosshair";value=c->crosshair.enabled?"On":"Off";}
 else if(p==MENU_CROSSHAIR&&i<6){static const char*names[]={"Red (Left/Right)","Green (Left/Right)","Blue (Left/Right)","Transparency (Left/Right)","Size (Left/Right)"};int k=i-1,v=cross_clamp(k,c->crosshair.value[k]),n=(v-cross_min(k))*12/(cross_max(k)-cross_min(k));char bar[13];for(int j=0;j<12;j++)bar[j]=j<n?'=':j==n?'|':'-';bar[12]=0;label=names[k];snprintf(tmp,sizeof tmp,"[%s] %d%s",bar,v,k>=3?"%":"");value=tmp;}
 else if(p>=MENU_ENHANCE){}
 else if(p==MENU_CHEATS||p==MENU_DEBUG){
  if(p==MENU_CHEATS&&i==14)label=(m->kill_pending||m->kill_queued)?"Kill all enemies (queued)":"Kill all enemies (experimental)";
  else if(p==MENU_CHEATS&&i==12){label="Give everything";value=menu_give_status(m,GIVE_LEGACY,"Give");}
  else if(p==MENU_CHEATS&&i==5)label="Debug menus";
  else if(p==MENU_DEBUG&&(i==4||i==5)){unsigned req=i==4?PC_DEBUG_AI:PC_DEBUG_SCREEN;label=i==4?"Open native AI editor":"Open native sound / debug menu";value=m->debug_queued==req?"Queued - cancel":"Open";}
  else if(!((p==MENU_CHEATS&&i==19)||(p==MENU_DEBUG&&i==6))){int n=i+(p==MENU_DEBUG?5:0);label=cheat_names[n];value=m->cheat_state&(1u<<n)?"On":"Off";}
 }else if(i<binding_count(m)){label=(p!=MENU_PAD2&&(m->options&PC_MODERN))?modern_names[i]:control_names[i];value=i==m->row&&m->capture?"Press new input...":name(p==MENU_PAD2?CONTROL_PAD:p-MENU_KEY,p==MENU_PAD2?c->pad2[i]:((m->options&PC_MODERN)?c->modern[p-MENU_KEY][i]:c->binding[p-MENU_KEY][i]));}
 else if((p==MENU_PAD||p==MENU_PAD2)&&i==binding_count(m)){label="Axis threshold (Left/Right)";snprintf(tmp,sizeof tmp,"%d",p==MENU_PAD2?c->deadzone2:c->deadzone);value=tmp;}
 else if((p==MENU_PAD||p==MENU_PAD2)&&i==binding_count(m)+1){label="Joystick (Left/Right)";value=p==MENU_PAD2?m->device2:device;}
 snprintf(r->label,sizeof r->label,"%s",label);snprintf(r->value,sizeof r->value,"%s",value?value:"");
 int a=wrap(NULL,0,0,r->label,(*r->value?VALUE_X-LABEL_X-16:RIGHT_X-LABEL_X)/8,0);
 int b=*r->value?wrap(NULL,0,0,r->value,(RIGHT_X-VALUE_X)/8,0):0;
 r->height=(a>b?a:b)*LINE_H+ROW_PAD;
}
void menu_draw(const PCMenu*m,const Controls*c,uint32_t*p,const char*(*name)(int,int),const char*device,int save_error){
 const uint32_t white=0xf1f5f7,muted=0x9baab8,green=0x8ce0b4;
 box(p,0,0,MENU_W,MENU_H,0x101820);box(p,0,0,MENU_W,4,0x52bca6);
 text(p,24,12,"HYBRID PC OPTIONS",white,2);
 const char* titles[]={"Main menu","Controls","Keyboard bindings","Player 1 joystick bindings","Mouse button bindings","Cheats","Debug menus","Player 2 joystick bindings","Enhancements","Video","Preferences","Modifiers","Player 1 analog axes","Crosshair","Player Voice","Character Dialogue","Diagnostics","Miscellaneous","Give","Give Weapons","Give Keys","Give Ammo","Give Inventory Items","Give Powerups","Give Mines","Give Health","Give Shield Generator"};
 text(p,24,42,titles[m->page],green,1);text(p,24,58,m->page==MENU_MISC?"Next launch - scrolling text intro retained":m->page==MENU_DIAGNOSTICS?"All Off = fixed Hybrid PC window title":(m->page==MENU_VOICE||m->page==MENU_DIALOGUE)?((m->options&PC_NO_PLAYER_VOICE)?"Player Voice Off - selections saved":"Only sounds set to On can play"):"Game paused",muted,1);
 MenuRow r[32];int n=rows(m),first=0,last=0,used=0;
 const int top=80,capacity=ROW_LIMIT-top;
 for(int i=0;i<n;i++)row_content(m,c,i,&r[i],name,device);
 /* Keep selected row fully visible, even when a long value expands it. */
 for(int i=0;i<=m->row&&i<n;i++){used+=r[i].height;while(used>capacity&&first<i)used-=r[first++].height;}
 int y=top;for(int i=first;i<n&&y+r[i].height<=ROW_LIMIT;i++){
  int selected=i==m->row;if(selected)box(p,16,y,608,r[i].height-1,0x284b4a);
  uint32_t col=selected?white:muted;
  wrap(p,LABEL_X,y+3,r[i].label,(*r[i].value?VALUE_X-LABEL_X-16:RIGHT_X-LABEL_X)/8,col);
  if(*r[i].value)wrap(p,VALUE_X,y+3,r[i].value,(RIGHT_X-VALUE_X)/8,col);
  y+=r[i].height;last=i+1;
 }
 if(m->page==MENU_CROSSHAIR){CrosshairSettings preview=c->crosshair;preview.enabled=1;box(p,448,280,168,120,0x26303a);text(p,456,284,"Preview",muted,1);if(m->reticle.ready)cross_draw_at(p,MENU_W,MENU_H,532,348,240,&preview,&m->reticle);else text(p,456,328,"Load a level",muted,1);}
 char status[80];snprintf(status,sizeof status,"%s%d-%d of %d%s",first?"^  ":"",first+1,last,n,last<n?"  v":"");
 text(p,24,414,status,green,1);
 text(p,24,FOOT_Y,m->capture?"Esc/Backspace cancel  |  Delete clears":"Arrows navigate  |  Enter select/bind  |  Delete clears",muted,1);
 text(p,24,452,save_error?"Settings could not be saved":"F12 close  |  Esc/Backspace back",save_error?0xff8888:green,1);
}

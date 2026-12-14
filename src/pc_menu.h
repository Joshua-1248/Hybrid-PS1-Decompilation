#ifndef HYBRID_PC_MENU_H
#define HYBRID_PC_MENU_H
#include "controls.h"
#include "pc_options.h"
/* Menu hierarchy and capture are host-only. No guest memory writes. */
typedef struct { int open,page,row,capture,dirty,devices; char device2[256]; uint32_t cheat_state,cheat_pending,options; unsigned clock_percent; int give_pending,give_queued,kill_pending,kill_queued; unsigned debug_request,debug_queued; int renderer,renderer_fallback,true3d_available; CrosshairSprite reticle; } PCMenu;
enum { MENU_ROOT, MENU_CONTROLS, MENU_KEY, MENU_PAD, MENU_MOUSE, MENU_CHEATS, MENU_DEBUG, MENU_PAD2, MENU_ENHANCE, MENU_VIDEO, MENU_PREF, MENU_MODIFIERS, MENU_ANALOG, MENU_CROSSHAIR, MENU_VOICE, MENU_DIALOGUE, MENU_DIAGNOSTICS, MENU_MISC, MENU_GIVE_ROOT, MENU_GIVE_WEAPONS, MENU_GIVE_KEYS, MENU_GIVE_AMMO, MENU_GIVE_ITEMS, MENU_GIVE_POWERS, MENU_GIVE_MINES, MENU_GIVE_HEALTH, MENU_GIVE_SHIELD };
enum { MENU_UP, MENU_DOWN, MENU_LEFT, MENU_RIGHT, MENU_ACCEPT, MENU_BACK, MENU_CLEAR };
enum { CHEAT_COUNT=11 };
extern const uint32_t cheat_address[CHEAT_COUNT];
const char *menu_give_status(const PCMenu*m,unsigned command,const char*ready);
void menu_toggle(PCMenu*m);
void menu_nav(PCMenu*m,Controls*c,int action);
int menu_bind(PCMenu*m,Controls*c,int device,int value);
void menu_draw(const PCMenu*m,const Controls*c,uint32_t*px,const char*(*name)(int,int),const char*device,int save_error);
#endif

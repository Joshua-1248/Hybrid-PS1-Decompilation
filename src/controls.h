#ifndef HYBRID_CONTROLS_H
#define HYBRID_CONTROLS_H
#include <stdint.h>
#include <stddef.h>
#include "renderer_policy.h"
#include "crosshair.h"
/* PC-only binding model; guest always sees the original digital pad. */
enum { CONTROL_COUNT=16, MODERN_COUNT=23, AXIS_COUNT=16, CONTROL_KEY=0, CONTROL_PAD=1, CONTROL_MOUSE=2 };
/* SDL scancodes, standardized pad buttons (0..31), signed axes (-2..-13, AVP token encoding), mouse button numbers (1..8). -1 = unbound. */
typedef struct { int binding[3][CONTROL_COUNT]; int modern[3][MODERN_COUNT]; int deadzone; int joystick; int joystick2; int pad2[CONTROL_COUNT]; int deadzone2; uint32_t saved_options,saved_cheat_mask,saved_cheat_state; unsigned saved_clock; int analog_axis[4]; int saved_renderer; int vertical_autoaim; int no_invincible_pushback; CrosshairSettings crosshair; int analog_tuning[4]; uint32_t voice_mute_mask; int weapon_melee_sound; int draw_distance, fog_distance; uint32_t title_diagnostics; int skip_intro; int true_3d; int full_vertical_look; uint32_t extra_cheats; } Controls;
enum { TITLE_FPS=1u, TITLE_RENDERER=2u, TITLE_GPU_COMMITS=4u, TITLE_STATUS=8u, TITLE_STOP=16u, TITLE_DIAGNOSTICS_MASK=31u };
/* Signed axis tokens -2..-13; hat directions -14..-29 (four hats).
 * Analog roles: forward, strafe, yaw, pitch. Token sign defines positive motion. */
enum { ANALOG_FORWARD, ANALOG_STRAFE, ANALOG_YAW, ANALOG_PITCH, ANALOG_COUNT };
extern const char *const analog_names[ANALOG_COUNT];
/* Independent modern stick tuning. Zones are raw SDL units; -1 inherits
 * the existing Player 1 axis threshold for exact older-config behavior. */
enum { TUNE_LOOK, TUNE_MOVE, TUNE_LOOK_ZONE, TUNE_MOVE_ZONE, TUNE_COUNT };
int controls_tuning_valid(int k,int value);
int controls_tuning_value(const Controls*c,int k);
void controls_tuning_adjust(Controls*c,int k,int direction);
int controls_motion(const Controls*c,int role,int16_t axis,int modern);
int controls_analog_valid(int token);
uint16_t controls_swap_confirm(uint16_t buttons);
int controls_axis_token(int axis,int positive);
int controls_axis_index(int token);
uint16_t controls_sample_hats_ex(const Controls*,const uint8_t*,int,uint32_t,const int16_t*,int,uint32_t,const uint8_t*);
int controls_axis_value(const int16_t axes[6],int token);
uint16_t controls_sample_hats(const Controls *c,const uint8_t *keys,int n,uint32_t pad_buttons,const int16_t axes[6],uint32_t mouse,const uint8_t hats[4]);
extern const char *const modern_names[MODERN_COUNT];
extern const char *const control_names[CONTROL_COUNT];
void controls_defaults(Controls *c);
int controls_valid(int device,int value);
int controls_pitch_delta(int16_t axis,int deadzone);
int controls_axis_normalize(int16_t axis,int deadzone);
void controls_config_path(char *path,size_t n);
int controls_load(Controls *c,const char *path);
int controls_save(const Controls *c,const char *path);
uint16_t controls_sample(const Controls *c,const uint8_t *keys,int n,uint32_t pad_buttons,const int16_t axes[6],uint32_t mouse);
#endif

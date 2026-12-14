/* Small SDL2 stable ABI subset for dynamic loading on Linux when dev headers
 * are unavailable. Prefer official SDL2 headers when installed. */
#ifndef HYBRID_SDL2_ABI_H
#define HYBRID_SDL2_ABI_H
#include <stdint.h>
typedef uint8_t Uint8; typedef uint16_t Uint16; typedef uint32_t Uint32; typedef int16_t Sint16; typedef int32_t Sint32;
typedef int SDL_bool; typedef int SDL_Scancode; typedef int SDL_GameControllerButton; typedef int SDL_GameControllerAxis;
typedef struct SDL_Joystick SDL_Joystick;
typedef struct SDL_Window SDL_Window; typedef struct SDL_Renderer SDL_Renderer; typedef struct SDL_Texture SDL_Texture; typedef struct SDL_GameController SDL_GameController;
typedef Uint32 SDL_AudioDeviceID;
typedef struct { int x,y,w,h; } SDL_Rect;
typedef struct { const char *name; Uint32 flags,num_texture_formats,texture_formats[16]; int max_texture_width,max_texture_height; } SDL_RendererInfo;
typedef struct { SDL_Scancode scancode; Sint32 sym; Uint16 mod; Uint32 unused; } SDL_Keysym;
typedef struct { Uint32 type,timestamp,windowID; Uint8 state,repeat,padding2,padding3; SDL_Keysym keysym; } SDL_KeyboardEvent;
typedef struct { Uint32 type,timestamp; Sint32 which; } SDL_ControllerDeviceEvent;
typedef struct { Uint32 type,timestamp; Sint32 which; Uint8 button,state,padding1,padding2; } SDL_ControllerButtonEvent;
typedef struct { Uint32 type,timestamp; Sint32 which; Uint8 hat,value,padding1,padding2; } SDL_JoyHatEvent;
typedef struct { Uint32 type,timestamp; Sint32 which; Uint8 axis,padding1,padding2,padding3; Sint16 value; Uint16 padding4; } SDL_ControllerAxisEvent;
typedef struct { Uint32 type,timestamp,windowID,which; Uint8 button,state,clicks,padding1; Sint32 x,y; } SDL_MouseButtonEvent;
typedef struct { Uint32 type,timestamp,windowID; Uint8 event,pad1,pad2,pad3; Sint32 data1,data2; } SDL_WindowEvent;
typedef union { Uint32 type; SDL_KeyboardEvent key; SDL_ControllerDeviceEvent cdevice; SDL_ControllerButtonEvent cbutton; SDL_ControllerAxisEvent caxis; SDL_JoyHatEvent jhat; SDL_MouseButtonEvent button; SDL_WindowEvent window; uint64_t align; Uint8 padding[56]; } SDL_Event;
typedef struct { int freq; Uint16 format; Uint8 channels,silence; Uint16 samples,padding; Uint32 size; void (*callback)(void*,Uint8*,int); void *userdata; } SDL_AudioSpec;
#define SDL_INIT_VIDEO 0x20u
#define SDL_INIT_AUDIO 0x10u
#define SDL_INIT_GAMECONTROLLER 0x2000u
#define SDL_WINDOWPOS_CENTERED 0x2fff0000u
#define SDL_WINDOW_RESIZABLE 0x20u
#define SDL_RENDERER_SOFTWARE 1u
#define SDL_RENDERER_ACCELERATED 2u
#define SDL_PIXELFORMAT_XRGB8888 0x16161804u
#define SDL_TEXTUREACCESS_STREAMING 1
#define AUDIO_S16SYS 0x8010u
#define SDL_RENDER_TARGETS_RESET 0x2000
#define SDL_RENDER_DEVICE_RESET 0x2001
#define SDL_QUIT 0x100
#define SDL_WINDOWEVENT 0x200
#define SDL_WINDOWEVENT_FOCUS_LOST 13
#define SDL_WINDOWEVENT_FOCUS_GAINED 12
#define SDL_KEYDOWN 0x300
#define SDL_KEYUP 0x301
#define SDL_MOUSEBUTTONDOWN 0x401
#define SDL_JOYAXISMOTION 0x600
#define SDL_JOYHATMOTION 0x602
#define SDL_JOYBUTTONDOWN 0x603
#define SDL_CONTROLLERAXISMOTION 0x650
#define SDL_CONTROLLERBUTTONDOWN 0x651
#define SDL_CONTROLLERDEVICEADDED 0x653
#define SDL_CONTROLLERDEVICEREMOVED 0x654
#define SDL_SCANCODE_A 4
#define SDL_SCANCODE_Q 20
#define SDL_SCANCODE_S 22
#define SDL_SCANCODE_W 26
#define SDL_SCANCODE_X 27
#define SDL_SCANCODE_Z 29
#define SDL_SCANCODE_1 30
#define SDL_SCANCODE_2 31
#define SDL_SCANCODE_RETURN 40
#define SDL_SCANCODE_ESCAPE 41
#define SDL_SCANCODE_BACKSPACE 42
#define SDL_SCANCODE_TAB 43
#define SDL_SCANCODE_F12 69
#define SDL_SCANCODE_DELETE 76
#define SDL_SCANCODE_RIGHT 79
#define SDL_SCANCODE_LEFT 80
#define SDL_SCANCODE_DOWN 81
#define SDL_SCANCODE_UP 82
#define SDL_SCANCODE_RSHIFT 229
#define SDL_CONTROLLER_BUTTON_A 0
#define SDL_CONTROLLER_BUTTON_B 1
#define SDL_CONTROLLER_BUTTON_X 2
#define SDL_CONTROLLER_BUTTON_Y 3
#define SDL_CONTROLLER_BUTTON_BACK 4
#define SDL_CONTROLLER_BUTTON_START 6
#define SDL_CONTROLLER_BUTTON_LEFTSTICK 7
#define SDL_CONTROLLER_BUTTON_RIGHTSTICK 8
#define SDL_CONTROLLER_BUTTON_LEFTSHOULDER 9
#define SDL_CONTROLLER_BUTTON_RIGHTSHOULDER 10
#define SDL_CONTROLLER_BUTTON_DPAD_UP 11
#define SDL_CONTROLLER_BUTTON_DPAD_DOWN 12
#define SDL_CONTROLLER_BUTTON_DPAD_LEFT 13
#define SDL_CONTROLLER_BUTTON_DPAD_RIGHT 14
#define SDL_CONTROLLER_AXIS_LEFTX 0
#define SDL_CONTROLLER_AXIS_LEFTY 1
#define SDL_CONTROLLER_AXIS_TRIGGERLEFT 4
#define SDL_CONTROLLER_AXIS_TRIGGERRIGHT 5
#endif

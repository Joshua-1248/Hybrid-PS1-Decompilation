/* Real-time SDL2 frontend: window, controller input and audio output.
 *
 * SDL2 is loaded at run time with dlopen("libSDL2-2.0.so.0"), so the same
 * executable still runs headless (boot/call modes and the tests) on a
 * machine without SDL2. Official SDL2 headers are preferred; a small stable SDL2 ABI subset
 * supports builds on Linux without development headers.
 *
 * Pacing: the guest runs one NTSC video frame (263 lines x 1073 steps) per
 * host frame, then the display area is presented and the host waits for
 * the next 59.94 Hz tick. Guest timing stays in guest steps; the host only
 * decides when each frame is allowed to start.
 */
#define _POSIX_C_SOURCE 200809L
#include "render_distance.h"
#include "runtime.h"
#include "pitch_modifier.h"
#include "player_preferences.h"
#include "audio.h"
#include "voice_preferences.h"
#include "pad.h"
#include <stdlib.h>
#include <string.h>

int frontend_play(H *h, int use_c, int scale);

#if defined(__has_include)
#if __has_include(<SDL2/SDL.h>)
#define HAVE_SDL_HEADERS 1
#endif
#endif

#ifdef HAVE_SDL_HEADERS
#include <SDL2/SDL.h>
#else
#include "sdl2_abi.h"
#endif
#include "controls.h"
#include "window_title.h"
#include "pc_menu.h"
#include "quicksave.h"
#include "quick_actions.h"
#include "audio_queue.h"
#include "gpu_window.h"
#include <unistd.h>
#include <dlfcn.h>
#include <time.h>

#define SDL_FUNCS(X)                                                        \
    X(int, SDL_Init, (Uint32))                                              \
    X(void, SDL_Quit, (void))                                               \
    X(const char *, SDL_GetError, (void))                                   \
    X(SDL_bool, SDL_SetHint, (const char *, const char *))                  \
    X(SDL_Window *, SDL_CreateWindow, (const char *, int, int, int, int, Uint32)) \
    X(void, SDL_DestroyWindow, (SDL_Window *))                              \
    X(void, SDL_SetWindowTitle, (SDL_Window *, const char *))               \
    X(int, SDL_GetNumRenderDrivers, (void)) \
    X(int, SDL_GetRenderDriverInfo, (int, SDL_RendererInfo *)) \
    X(int, SDL_GetRendererInfo, (SDL_Renderer *, SDL_RendererInfo *)) \
    X(void *, SDL_GL_GetProcAddress, (const char *)) \
    X(void *, SDL_GL_GetCurrentContext, (void)) \
    X(void, SDL_GL_SwapWindow, (SDL_Window *)) \
    X(SDL_Renderer *, SDL_CreateRenderer, (SDL_Window *, int, Uint32))      \
    X(int, SDL_GetRendererOutputSize, (SDL_Renderer *, int *, int *)) \
    X(void, SDL_DestroyRenderer, (SDL_Renderer *))                          \
    X(int, SDL_RenderSetLogicalSize, (SDL_Renderer *, int, int))            \
    X(SDL_Texture *, SDL_CreateTexture, (SDL_Renderer *, Uint32, int, int, int)) \
    X(void, SDL_DestroyTexture, (SDL_Texture *))                            \
    X(int, SDL_UpdateTexture, (SDL_Texture *, const SDL_Rect *, const void *, int)) \
    X(int, SDL_RenderClear, (SDL_Renderer *))                               \
    X(int, SDL_RenderCopy, (SDL_Renderer *, SDL_Texture *, const SDL_Rect *, const SDL_Rect *)) \
    X(void, SDL_RenderPresent, (SDL_Renderer *))                            \
    X(int, SDL_PollEvent, (SDL_Event *))                                    \
    X(const Uint8 *, SDL_GetKeyboardState, (int *))                         \
    X(Uint32, SDL_GetMouseState, (int *, int *))                             \
    X(const char *, SDL_GetScancodeName, (SDL_Scancode))                     \
    X(SDL_bool, SDL_GameControllerGetAttached, (SDL_GameController *))                         \
    X(SDL_AudioDeviceID, SDL_OpenAudioDevice, (const char *, int, const SDL_AudioSpec *, SDL_AudioSpec *, int)) \
    X(void, SDL_PauseAudioDevice, (SDL_AudioDeviceID, int))                 \
    X(void, SDL_ClearQueuedAudio, (SDL_AudioDeviceID)) \
    X(int, SDL_QueueAudio, (SDL_AudioDeviceID, const void *, Uint32))       \
    X(Uint32, SDL_GetQueuedAudioSize, (SDL_AudioDeviceID))                  \
    X(void, SDL_CloseAudioDevice, (SDL_AudioDeviceID))                      \
    X(SDL_Joystick *, SDL_JoystickOpen, (int)) \
    X(void, SDL_JoystickClose, (SDL_Joystick *)) \
    X(SDL_bool, SDL_JoystickGetAttached, (SDL_Joystick *)) \
    X(Sint32, SDL_JoystickInstanceID, (SDL_Joystick *)) \
    X(Sint32, SDL_JoystickGetDeviceInstanceID, (int)) \
    X(SDL_Joystick *, SDL_GameControllerGetJoystick, (SDL_GameController *)) \
    X(const char *, SDL_JoystickNameForIndex, (int)) \
    X(int, SDL_JoystickNumButtons, (SDL_Joystick *)) \
    X(int, SDL_JoystickNumAxes, (SDL_Joystick *)) \
    X(int, SDL_JoystickNumHats, (SDL_Joystick *)) \
    X(Uint8, SDL_JoystickGetHat, (SDL_Joystick *, int)) \
    X(Uint8, SDL_JoystickGetButton, (SDL_Joystick *, int)) \
    X(Sint16, SDL_JoystickGetAxis, (SDL_Joystick *, int)) \
    X(int, SDL_NumJoysticks, (void))                                        \
    X(SDL_bool, SDL_IsGameController, (int))                                \
    X(SDL_GameController *, SDL_GameControllerOpen, (int))                  \
    X(void, SDL_GameControllerClose, (SDL_GameController *))                \
    X(Uint8, SDL_GameControllerGetButton, (SDL_GameController *, SDL_GameControllerButton)) \
    X(Sint16, SDL_GameControllerGetAxis, (SDL_GameController *, SDL_GameControllerAxis))

#define DECL(ret, name, args) static ret(*p_##name) args;
SDL_FUNCS(DECL)
#undef DECL
#include "renderer_sdl.h"
#include "gl_primitives.h"
#include "gl_surface.h"
#include "raster_audit.h"
#include "native_geometry_blocks.h"
#ifdef HYBRID_PROFILE_BUILD
#include "performance_capture.h"
#endif

static void *sdl_lib;
static int sdl_load(void)
{
    static const char *names[] = {"libSDL2-2.0.so.0", "libSDL2-2.0.so", "libSDL2.so"};
    for (size_t i = 0; i < sizeof names / sizeof names[0] && !sdl_lib; i++)
        sdl_lib = dlopen(names[i], RTLD_NOW | RTLD_LOCAL);
    if (!sdl_lib) {
        fprintf(stderr, "SDL2 runtime library not found (libSDL2-2.0.so.0). Install SDL2 (e.g. libsdl2-2.0-0).\n");
        return 0;
    }
#define LOAD(ret, name, args)                                              \
    *(void **)(&p_##name) = dlsym(sdl_lib, #name);                         \
    if (!p_##name) {                                                       \
        fprintf(stderr, "SDL2 library lacks %s\n", #name);                 \
        return 0;                                                          \
    }
    SDL_FUNCS(LOAD)
#undef LOAD
    return 1;
}

/* ------------------------------------------------------------------ */

static SDL_AudioDeviceID audio_dev;
static int host_audit_audio;static uint64_t audio_wait_calls;static double audio_wait_seconds;
static double now_s(void);
static uint32_t host_audio_queued(void *u){(void)u;return p_SDL_GetQueuedAudioSize(audio_dev);}
static void host_audio_wait(void *u){(void)u;struct timespec ts={0,1000000};double start=host_audit_audio?now_s():0;nanosleep(&ts,NULL);if(host_audit_audio){audio_wait_calls++;audio_wait_seconds+=now_s()-start;}}

static void sdl_audio_sink(const int16_t *frames, unsigned count, void *user)
{
    if (!audio_dev)
        return;
    /* Pace ordinary playback instead of immediately losing audible samples. */
    if (!audio_queue_room(host_audio_queued,host_audio_wait,NULL,user && *(const int *)user)) {
        audio_audit_host(count,1);
        return;
    }
    audio_audit_host(count,p_SDL_QueueAudio(audio_dev,frames,count*4u)==0?0:2);
}

static void read_axes(SDL_GameController *pad,SDL_Joystick *raw,int16_t axes[AXIS_COUNT]){
    memset(axes,0,AXIS_COUNT*sizeof *axes);
    if(pad)for(int i=0;i<6;i++)axes[i]=p_SDL_GameControllerGetAxis(pad,i);
    else if(raw){int n=p_SDL_JoystickNumAxes(raw);for(int i=0;i<AXIS_COUNT&&i<n;i++)axes[i]=p_SDL_JoystickGetAxis(raw,i);}
}
static uint16_t read_input(SDL_GameController *pad,SDL_Joystick *raw,const Controls *controls,int keyboard)
{
    int n=0;const Uint8*k=p_SDL_GetKeyboardState(&n);uint32_t buttons=0;int16_t axes[AXIS_COUNT]={0};uint8_t hats[4]={0};read_axes(pad,raw,axes);
    if(pad){for(int i=0;i<21;i++)if(p_SDL_GameControllerGetButton(pad,i))buttons|=1u<<i;}
    if(raw){for(int i=0;i<32&&i<p_SDL_JoystickNumButtons(raw);i++)if(p_SDL_JoystickGetButton(raw,i))buttons|=1u<<i;for(int i=0;i<4&&i<p_SDL_JoystickNumHats(raw);i++)hats[i]=p_SDL_JoystickGetHat(raw,i);}
    uint16_t b=controls_sample_hats_ex(controls,keyboard?k:NULL,n,buttons,axes,AXIS_COUNT,keyboard?p_SDL_GetMouseState(NULL,NULL):0,hats);
    /* Left stick mirrors the standard d-pad mappings by default. Custom axis bindings can be added separately. */
    if(keyboard&&k&&n>SDL_SCANCODE_RSHIFT&&controls->binding[0][0]==SDL_SCANCODE_BACKSPACE&&k[SDL_SCANCODE_RSHIFT])b|=PAD_SELECT;
    if(pad&&!(keyboard&&(pc_options&PC_ANALOG_MOVE))){if(axes[0]<-controls->deadzone&&controls->binding[1][7]==SDL_CONTROLLER_BUTTON_DPAD_LEFT)b|=PAD_LEFT;if(axes[0]>controls->deadzone&&controls->binding[1][5]==SDL_CONTROLLER_BUTTON_DPAD_RIGHT)b|=PAD_RIGHT;if(axes[1]<-controls->deadzone&&controls->binding[1][4]==SDL_CONTROLLER_BUTTON_DPAD_UP)b|=PAD_UP;if(axes[1]>controls->deadzone&&controls->binding[1][6]==SDL_CONTROLLER_BUTTON_DPAD_DOWN)b|=PAD_DOWN;}
    return b;
}
static int raw_mode;
static const char *binding_name(int d,int v){static char out[48];static const char*buttons[]={"A","B","X","Y","Back","Guide","Start","Left stick","Right stick","Left shoulder","Right shoulder","D-pad up","D-pad down","D-pad left","D-pad right"};static const char*axes[]={"Left X","Left Y","Right X","Right Y","Left trigger","Right trigger"};if(v==-1)return "Unbound";if(d==CONTROL_PAD&&v<=-14&&v>=-29){static const char*dirs[]={"Up","Right","Down","Left"};snprintf(out,sizeof out,"Hat %d %s",(-v-14)/4+1,dirs[(-v-14)%4]);return out;}if(d==CONTROL_KEY){const char*s=p_SDL_GetScancodeName(v);return s&&*s?s:"Unknown key";}if(!raw_mode&&d==CONTROL_PAD&&v>=0&&v<15)return buttons[v];if(d==CONTROL_PAD&&controls_axis_index(v)>=6){snprintf(out,sizeof out,"Axis %d %c",controls_axis_index(v),(-v&1)?'+':'-');return out;}if(d==CONTROL_PAD&&v<=-2&&v>=-13){if(raw_mode)snprintf(out,sizeof out,"Axis %d %c",(-v-2)/2,(-v-2)&1?'+':'-');else snprintf(out,sizeof out,"%s %c",axes[(-v-2)/2],(-v-2)&1?'+':'-');return out;}snprintf(out,sizeof out,"%s button %d",d==CONTROL_MOUSE?"Mouse":"Pad",v);return out;}
static int nav_key(int sc){switch(sc){case SDL_SCANCODE_UP:return MENU_UP;case SDL_SCANCODE_DOWN:return MENU_DOWN;case SDL_SCANCODE_LEFT:return MENU_LEFT;case SDL_SCANCODE_RIGHT:return MENU_RIGHT;case SDL_SCANCODE_RETURN:return MENU_ACCEPT;case SDL_SCANCODE_ESCAPE:case SDL_SCANCODE_BACKSPACE:return MENU_BACK;case SDL_SCANCODE_DELETE:return MENU_CLEAR;default:return -1;}}


static double now_s(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + ts.tv_nsec * 1e-9;
}
static void sleep_s(double s)
{
    if (s <= 0)
        return;
    struct timespec ts = {(time_t)s, (long)((s - (double)(time_t)s) * 1e9)};
    nanosleep(&ts, NULL);
}

int frontend_play(H *h, int use_c, int scale)
{
#ifdef HYBRID_PROFILE_BUILD
    setenv("HYBRID_GL_AUDIT","1",1);
#endif
    if (!sdl_load())
        return 2;
    p_SDL_SetHint("SDL_RENDER_SCALE_QUALITY", "0");
    if (p_SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMECONTROLLER) != 0) {
        fprintf(stderr, "SDL_Init failed: %s\n", p_SDL_GetError());
        return 2;
    }
    if (scale < 1 || scale > 8)
        scale = 3;
    SDL_Window *win = p_SDL_CreateWindow(HYBRID_WINDOW_TITLE, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                         320 * scale, 240 * scale, SDL_WINDOW_RESIZABLE);
    Controls controls;controls_defaults(&controls);char cfg[4096];controls_config_path(cfg,sizeof cfg);controls_load(&controls,cfg);PCMenu menu={0};menu.options=controls.saved_options;if(menu.options&PC_STRAFE_FORWARD)menu.options&=~PC_STRAFE_BACK;menu.clock_percent=controls.saved_clock;pc_saved_cheat_mask=controls.saved_cheat_mask;pc_saved_cheat_state=controls.saved_cheat_state;menu.cheat_pending=pc_saved_cheat_mask;menu.cheat_state=pc_saved_cheat_state;int save_error=0,focused=1,release_gate=0;
    int active_renderer=RENDERER_SOFTWARE;
    SDL_Renderer *ren=win?renderer_create(win,controls.saved_renderer,&active_renderer,&menu.renderer_fallback):NULL;
    if (!win || !ren) {
        fprintf(stderr,"SDL window/renderer creation failed: %s\n",p_SDL_GetError());
        if(win)p_SDL_DestroyWindow(win);
        p_SDL_Quit();return 2;
    }
    if(active_renderer==RENDERER_HARDWARE&&!glp_start(p_SDL_GL_GetProcAddress,p_SDL_GL_GetCurrentContext))
        fprintf(stderr,"OpenGL 4.3 compute unavailable; keeping native CPU primitives with OpenGL presentation.\n");
    glr_enable(active_renderer==RENDERER_HARDWARE&&glp_available());
    menu.renderer=active_renderer;menu.true3d_available=glp_available();
    if(controls.saved_renderer!=active_renderer){controls.saved_renderer=active_renderer;menu.dirty=1;}
    SDL_Texture *tex=NULL,*menu_tex=NULL;
    uint32_t *overlay=malloc(640*480*4);
    int tex_w = 0, tex_h = 0, logical_h = 0;

    int fast=0;
    SDL_AudioSpec want, have;
    memset(&want, 0, sizeof want);
    want.freq = 44100;
    want.format = AUDIO_S16SYS;
    want.channels = 2;
    want.samples = 512;
    audio_dev = p_SDL_OpenAudioDevice(NULL, 0, &want, &have, 0);
    if (audio_dev) {
        audio_set_sink(sdl_audio_sink, &fast);
        p_SDL_PauseAudioDevice(audio_dev, 0);
    } else
        fprintf(stderr, "Audio disabled: %s\n", p_SDL_GetError());

    SDL_GameController *pad = NULL;
    SDL_GameController *pad2=NULL; SDL_Joystick *raw2=NULL; Sint32 id2=-1; int choice2=-99, gate2=1;
    SDL_Joystick *raw=NULL; int previous_choice=-99; Sint32 selected_id=-1;

    uint32_t *frame = malloc(640 * 480 * 4);size_t frame_capacity=640u*480u;
    const uint64_t frame_steps = 263u * 1073u;
    const double frame_time = 1.0 / 59.94;
    double next = now_s();
    int running = 1, renderer_failed=0;
    uint64_t frames = 0;
    double title_t = now_s();
    uint64_t title_frames = 0;
    char last_title[256]=HYBRID_WINDOW_TITLE;
    uint32_t last_title_mask=~0u;
    double title_fps=0;
    h->limit = UINT64_MAX;
    /* HYBRID_MAX_FRAMES=N quits after N frames (automated checks). */
    const char *mf = getenv("HYBRID_MAX_FRAMES");
    uint64_t max_frames = mf ? strtoull(mf, NULL, 10) : 0;
    double start_t = now_s();
    const char *audit_env=getenv("HYBRID_GL_AUDIT");int audit_timing=audit_env&&!strcmp(audit_env,"1");
    gpu_raster_audit_start(audit_timing);host_audit_audio=audit_timing;audio_wait_calls=0;audio_wait_seconds=0;
    double guest_seconds=0,extract_seconds=0,present_seconds=0,pace_seconds=0,phase_start=0;uint64_t guest_frames=0,direct_frames=0,cpu_frames=0,menu_frames=0;
    QuickActions quick={0};char qs_path[4096],qs_message[160]={0};double qs_until=0;
    int qs_path_ok=snprintf(qs_path,sizeof qs_path,"%s.quicksave",cfg)<(int)sizeof qs_path;
#ifdef HYBRID_PROFILE_BUILD
    PerfCapture profile={0};perf_open(&profile);
#endif
    while (running && frame) {
        if (max_frames && frames >= max_frames)
            break;
#ifdef HYBRID_PROFILE_BUILD
        perf_begin(&profile,h,guest_seconds,extract_seconds,present_seconds,pace_seconds,audio_wait_seconds);
#endif
        SDL_Event ev;
        int qs_capture_frame=menu.open&&menu.capture;
        menu.devices=p_SDL_NumJoysticks();if(menu.devices<0)menu.devices=0;
        if(previous_choice!=controls.joystick){if(pad)p_SDL_GameControllerClose(pad);if(raw)p_SDL_JoystickClose(raw);pad=NULL;raw=NULL;selected_id=-1;previous_choice=controls.joystick;release_gate=1;}
        if(pad&&!p_SDL_GameControllerGetAttached(pad)){p_SDL_GameControllerClose(pad);pad=NULL;selected_id=-1;release_gate=1;}
        if(raw&&!p_SDL_JoystickGetAttached(raw)){p_SDL_JoystickClose(raw);raw=NULL;selected_id=-1;release_gate=1;}
        int index=-1;
        if(controls.joystick==-1&&menu.devices>0){index=0;if(pad||raw)for(int i=0;i<menu.devices;i++)if(p_SDL_JoystickGetDeviceInstanceID(i)==selected_id)index=i;}
        else if(controls.joystick>=0){if(selected_id<0&&controls.joystick<menu.devices)index=controls.joystick;else for(int i=0;i<menu.devices;i++)if(p_SDL_JoystickGetDeviceInstanceID(i)==selected_id)index=i;}
        if(!pad&&!raw&&index>=0){if(p_SDL_IsGameController(index))pad=p_SDL_GameControllerOpen(index);else raw=p_SDL_JoystickOpen(index);if(pad||raw)selected_id=p_SDL_JoystickInstanceID(raw?raw:p_SDL_GameControllerGetJoystick(pad));}
        
        int index2=-1;
        if(controls.joystick2==-1){for(int i=0;i<menu.devices;i++)if(p_SDL_JoystickGetDeviceInstanceID(i)!=selected_id){index2=i;break;}}
        else if(controls.joystick2>=0&&controls.joystick2<menu.devices&&p_SDL_JoystickGetDeviceInstanceID(controls.joystick2)!=selected_id)index2=controls.joystick2;
        Sint32 wanted2=index2>=0?p_SDL_JoystickGetDeviceInstanceID(index2):-1;
        if(choice2!=controls.joystick2||wanted2!=id2||(pad2&&!p_SDL_GameControllerGetAttached(pad2))||(raw2&&!p_SDL_JoystickGetAttached(raw2))){if(pad2)p_SDL_GameControllerClose(pad2);if(raw2)p_SDL_JoystickClose(raw2);pad2=NULL;raw2=NULL;id2=-1;choice2=controls.joystick2;gate2=1;}
        if(index2>=0&&!pad2&&!raw2){if(p_SDL_IsGameController(index2))pad2=p_SDL_GameControllerOpen(index2);else raw2=p_SDL_JoystickOpen(index2);if(pad2||raw2)id2=wanted2;}
        const char *name2=index2>=0?p_SDL_JoystickNameForIndex(index2):NULL;
        snprintf(menu.device2,sizeof menu.device2,"%s %s",controls.joystick2==-2?"Disabled":controls.joystick2==-1?"Auto":"Selected",name2?name2:controls.joystick2==-2?"":"(unavailable or P1)");
        char device[256];const char *dn=index>=0?p_SDL_JoystickNameForIndex(index):NULL;
        char choice[32];snprintf(choice,sizeof choice,"Device %d",controls.joystick+1);
        snprintf(device,sizeof device,"%s%s%s",controls.joystick==-2?"Disabled":controls.joystick==-1?"Auto":choice,dn?": ":"",dn?dn:controls.joystick==-2?"":" (not connected)");
        while (p_SDL_PollEvent(&ev)) {
            if(menu.open&&menu.capture)qs_capture_frame=1;
            /* Button-down events retain short taps even if the button has
             * already been released by the time SDL input is sampled. */
            if(focused&&!qs_capture_frame){
                unsigned shortcut=0;
                if(ev.type==SDL_MOUSEBUTTONDOWN)shortcut=qs_binding_press(&controls,CONTROL_MOUSE,ev.button.button);
                else if(((pad&&ev.type==SDL_CONTROLLERBUTTONDOWN)||(raw&&ev.type==SDL_JOYBUTTONDOWN))&&ev.cbutton.which==selected_id)
                    shortcut=qs_binding_press(&controls,CONTROL_PAD,ev.cbutton.button);
                if(menu.open)shortcut&=QS_LOAD_PRESS;
                if(shortcut){quick.events|=shortcut;continue;}
            }
            if(ev.type==SDL_QUIT)running=0;
            else if(ev.type==SDL_RENDER_DEVICE_RESET||ev.type==SDL_RENDER_TARGETS_RESET){
#ifdef HYBRID_PROFILE_BUILD
                perf_gpu_reset(&profile,0);
#endif
                gpu_window_release(h); /* Enhanced GPU data may be lost on a context reset. */
                glp_stop(); /* Never retain compute objects after a context reset. */
                if(active_renderer==RENDERER_HARDWARE)renderer_failed=1;
                if(tex)p_SDL_DestroyTexture(tex);
                if(menu_tex)p_SDL_DestroyTexture(menu_tex);
                tex=menu_tex=NULL;tex_w=tex_h=logical_h=0;
            }
            else if(ev.type==SDL_WINDOWEVENT){if(ev.window.event==SDL_WINDOWEVENT_FOCUS_LOST){focused=0;fast=0;qs_input_suspend(&quick);}else if(ev.window.event==SDL_WINDOWEVENT_FOCUS_GAINED){focused=1;release_gate=1;qs_input_suspend(&quick);}}
            else if(ev.type==SDL_KEYDOWN){int sc=ev.key.keysym.scancode;if(!qs_capture_frame){unsigned shortcut=qs_key_press(&controls,sc);if(menu.open||!focused)shortcut&=QS_LOAD_PRESS;if(shortcut){if(!ev.key.repeat)quick.events|=shortcut;continue;}}if(sc==SDL_SCANCODE_F12&&!ev.key.repeat){menu_toggle(&menu);release_gate=1;fast=0;}
                else if(menu.open){if(menu.capture&&menu.page==MENU_KEY&&sc!=SDL_SCANCODE_ESCAPE&&sc!=SDL_SCANCODE_BACKSPACE&&sc!=SDL_SCANCODE_DELETE){if(!ev.key.repeat)menu_bind(&menu,&controls,CONTROL_KEY,sc);}else{int a=nav_key(sc);if(a>=0&&(!ev.key.repeat||a<=MENU_RIGHT))menu_nav(&menu,&controls,a);}}
                else if(sc==SDL_SCANCODE_ESCAPE)running=0;else if(sc==SDL_SCANCODE_TAB)fast=1;
            }else if(ev.type==SDL_KEYUP&&ev.key.keysym.scancode==SDL_SCANCODE_TAB)fast=0;
            else if(menu.open&&pad&&ev.cbutton.which==selected_id&&ev.type==SDL_CONTROLLERBUTTONDOWN){if(menu.capture){if(menu.page!=MENU_PAD2)menu_bind(&menu,&controls,CONTROL_PAD,ev.cbutton.button);}else{int b=ev.cbutton.button,a=b==SDL_CONTROLLER_BUTTON_DPAD_UP?MENU_UP:b==SDL_CONTROLLER_BUTTON_DPAD_DOWN?MENU_DOWN:b==SDL_CONTROLLER_BUTTON_DPAD_LEFT?MENU_LEFT:b==SDL_CONTROLLER_BUTTON_DPAD_RIGHT?MENU_RIGHT:b==SDL_CONTROLLER_BUTTON_A?MENU_ACCEPT:b==SDL_CONTROLLER_BUTTON_B?MENU_BACK:-1;if(a>=0)menu_nav(&menu,&controls,a);}}
            else if(menu.open&&menu.capture&&menu.page!=MENU_PAD2&&pad&&ev.caxis.which==selected_id&&ev.type==SDL_CONTROLLERAXISMOTION&&abs(ev.caxis.value)>22000&&ev.caxis.axis<(ev.type==SDL_JOYAXISMOTION?AXIS_COUNT:6))menu_bind(&menu,&controls,CONTROL_PAD,controls_axis_token(ev.caxis.axis,ev.caxis.value>0));
            else if(menu.open&&menu.capture&&menu.page!=MENU_PAD2&&raw&&ev.cbutton.which==selected_id&&ev.type==SDL_JOYBUTTONDOWN)menu_bind(&menu,&controls,CONTROL_PAD,ev.cbutton.button);
            else if(menu.open&&menu.capture&&menu.page!=MENU_PAD2&&raw&&ev.caxis.which==selected_id&&ev.type==SDL_JOYAXISMOTION&&abs(ev.caxis.value)>22000&&ev.caxis.axis<(ev.type==SDL_JOYAXISMOTION?AXIS_COUNT:6))menu_bind(&menu,&controls,CONTROL_PAD,controls_axis_token(ev.caxis.axis,ev.caxis.value>0));
            else if(menu.open&&menu.capture&&menu.page==MENU_PAD2&&((pad2&&ev.type==SDL_CONTROLLERBUTTONDOWN)||(raw2&&ev.type==SDL_JOYBUTTONDOWN))&&ev.cbutton.which==id2)menu_bind(&menu,&controls,CONTROL_PAD,ev.cbutton.button);
            else if(menu.open&&menu.capture&&menu.page==MENU_PAD2&&((pad2&&ev.type==SDL_CONTROLLERAXISMOTION)||(raw2&&ev.type==SDL_JOYAXISMOTION))&&ev.caxis.which==id2&&abs(ev.caxis.value)>22000&&ev.caxis.axis<(ev.type==SDL_JOYAXISMOTION?AXIS_COUNT:6))menu_bind(&menu,&controls,CONTROL_PAD,controls_axis_token(ev.caxis.axis,ev.caxis.value>0));
            else if(menu.open&&menu.capture&&ev.type==SDL_JOYHATMOTION&&ev.jhat.hat<4&&((raw&&menu.page==MENU_PAD&&ev.jhat.which==selected_id)||(raw2&&menu.page==MENU_PAD2&&ev.jhat.which==id2))){for(int dir=0;dir<4;dir++)if(ev.jhat.value==(1u<<dir)){menu_bind(&menu,&controls,CONTROL_PAD,-14-4*ev.jhat.hat-dir);break;}}
            else if(menu.open&&menu.capture&&ev.type==SDL_MOUSEBUTTONDOWN)menu_bind(&menu,&controls,CONTROL_MOUSE,ev.button.button);
        }
        if(menu.renderer!=active_renderer||renderer_failed){
            if(tex)p_SDL_DestroyTexture(tex);
            if(menu_tex)p_SDL_DestroyTexture(menu_tex);
            tex=menu_tex=NULL;tex_w=tex_h=logical_h=0;
#ifdef HYBRID_PROFILE_BUILD
            perf_gpu_poll(&profile);perf_gpu_reset(&profile,1);
#endif
            gpu_native_sync(h);glp_stop();
            p_SDL_DestroyRenderer(ren);
            ren=renderer_create(win,renderer_failed?RENDERER_SOFTWARE:menu.renderer,&active_renderer,&menu.renderer_fallback);
            if(renderer_failed)menu.renderer_fallback=1;
            renderer_failed=0;
            if(!ren){fprintf(stderr,"Renderer switch failed: %s\n",p_SDL_GetError());running=0;break;}
            if(active_renderer==RENDERER_HARDWARE&&!glp_start(p_SDL_GL_GetProcAddress,p_SDL_GL_GetCurrentContext))
        fprintf(stderr,"OpenGL 4.3 compute unavailable; keeping native CPU primitives with OpenGL presentation.\n");
            glr_enable(active_renderer==RENDERER_HARDWARE&&glp_available());
            menu.renderer=active_renderer;menu.true3d_available=glp_available();
            controls.saved_renderer=active_renderer;menu.dirty=1;
        }
        raw_mode=menu.page==MENU_PAD2?raw2!=NULL:raw!=NULL;
        menu.true3d_available=glp_available();
        int true3d=controls.true_3d&&active_renderer==RENDERER_HARDWARE&&menu.true3d_available&&(menu.options&PC_WINDOW_3D);
        if(pc_true_3d!=true3d||((pc_options^menu.options)&(PC_NO_AFFINE|PC_NO_WARP|PC_GEOMETRY_CRACK_FIX))){memset(h->pc_sxy,0,sizeof h->pc_sxy);memset(h->pc_vertex_tags,0,sizeof h->pc_vertex_tags);}
        int voice_changed=((pc_options^menu.options)&PC_NO_PLAYER_VOICE)||pc_voice_mute_mask!=controls.voice_mute_mask;
        int old_pitch_limit=pc_pitch_limit();
        pc_true_3d=true3d;pc_full_vertical_look=controls.full_vertical_look;
        if(pc_pitch_limit()<old_pitch_limit)pc_clamp_player_pitch(h);
        pc_extra_cheats=controls.extra_cheats;pc_options=menu.options;pc_vertical_autoaim=controls.vertical_autoaim;pc_no_invincible_pushback=controls.no_invincible_pushback;pc_voice_mute_mask=controls.voice_mute_mask;pc_weapon_melee_sound=controls.weapon_melee_sound;pc_draw_distance=controls.draw_distance;pc_fog_distance=controls.fog_distance;
        if(voice_changed)cdrom_apply_voice_preferences(h);
        if(!h->boot_phase){pc_confirm_prompts(h);pc_language_menu(h);}
        clock_set_percent(h,menu.clock_percent?menu.clock_percent:100);
        if(menu.cheat_pending){pc_saved_cheat_mask|=menu.cheat_pending;pc_saved_cheat_state=(pc_saved_cheat_state&~menu.cheat_pending)|(menu.cheat_state&menu.cheat_pending);controls.saved_cheat_mask=pc_saved_cheat_mask;controls.saved_cheat_state=pc_saved_cheat_state;menu.dirty=1;for(unsigned i=0;i<CHEAT_COUNT;i++)if(menu.cheat_pending&(1u<<i))writemem(h,cheat_address[i],(menu.cheat_state>>i)&1u,4);menu.cheat_pending=0;}
        pc_enforce_invincibility(h);menu.cheat_state=0;for(unsigned i=0;i<CHEAT_COUNT;i++)if(readmem(h,cheat_address[i],4))menu.cheat_state|=1u<<i;menu.cheat_state|=pc_saved_cheat_mask&pc_saved_cheat_state&1u;
        if(controls.saved_options!=(menu.options&PC_PERSIST_MASK)||controls.saved_clock!=menu.clock_percent){controls.saved_options=menu.options&PC_PERSIST_MASK;controls.saved_clock=menu.clock_percent;menu.dirty=1;}
        if(menu.give_pending&&!h->give_pending){h->give_pending=menu.give_pending;menu.give_pending=0;}
        pc_grant_inventory_if_live(h);
        menu.give_queued=h->give_pending;
        if(menu.kill_pending){h->kill_pending=1;menu.kill_pending=0;}
        menu.kill_queued=h->kill_pending!=0;
        if(menu.debug_request){pc_debug_request=menu.debug_request==PC_DEBUG_CANCEL?PC_DEBUG_NONE:menu.debug_request;menu.debug_request=0;release_gate=1;}
        menu.debug_queued=pc_debug_request;
        if(menu.dirty){save_error=!controls_save(&controls,cfg);menu.dirty=0;}
        uint16_t input=focused?read_input(pad,raw,&controls,1):0;
        Controls modern=controls;for(int d=0;d<3;d++)memcpy(modern.binding[d],controls.modern[d],sizeof modern.binding[d]);
        uint16_t actions=focused&&(pc_options&PC_MODERN)?read_input(pad,raw,&modern,1):0;
        for(int d=0;d<3;d++){for(int i=0;i<CONTROL_COUNT;i++)modern.binding[d][i]=-1;for(int i=0;i<MODERN_COUNT-CONTROL_COUNT;i++)modern.binding[d][i]=controls.modern[d][CONTROL_COUNT+i];}
        unsigned host_extra=focused?read_input(pad,raw,&modern,1):0;
        unsigned extra=(pc_options&PC_MODERN)?((host_extra&0x67u)|((actions&1u)?PC_MAP_TOGGLE:0)):0;
        int pitch=0,forward=0,strafe=0,turn=0;
        int16_t motion_axes[AXIS_COUNT];read_axes(pad,raw,motion_axes);
        if(focused&&(menu.options&PC_VERTICAL_LOOK)&&(pad||raw))
            pitch=controls_motion(&controls,ANALOG_PITCH,controls_axis_value(motion_axes,controls.analog_axis[ANALOG_PITCH]),!!(menu.options&PC_MODERN));
        if(focused&&(menu.options&PC_ANALOG_MOVE)&&(pad||raw)){
            forward=controls_motion(&controls,ANALOG_FORWARD,controls_axis_value(motion_axes,controls.analog_axis[ANALOG_FORWARD]),!!(menu.options&PC_MODERN));
            strafe=controls_motion(&controls,ANALOG_STRAFE,controls_axis_value(motion_axes,controls.analog_axis[ANALOG_STRAFE]),!!(menu.options&PC_MODERN));
            turn=controls_motion(&controls,ANALOG_YAW,controls_axis_value(motion_axes,controls.analog_axis[ANALOG_YAW]),!!(menu.options&PC_MODERN));
        }
        if(release_gate&&!input&&!actions&&!extra&&!pitch&&!forward&&!strafe&&!turn)release_gate=0;
        unsigned qs_pressed=qs_input_update_context(&quick,host_extra,focused&&!qs_capture_frame&&!(menu.open&&menu.capture),menu.open);
        int loaded=0;
        if(qs_pressed&&!(qs_pressed==QS_LOAD_PRESS&&h->exec_depth)&&!qs_save_wait(&quick,!h->stopped&&(h->irq_active||h->exec_depth||h->reset_request))){
            qs_input_done(&quick);
            if(!qs_path_ok)snprintf(qs_message,sizeof qs_message,"Quicksave path too long");
            else if(qs_pressed&QS_LOAD_PRESS)loaded=quicksave_load(h,qs_path,qs_message,sizeof qs_message);
            else quicksave_write(h,qs_path,qs_message,sizeof qs_message);
            fprintf(stderr,"%s [%s]\n",qs_message,qs_path_ok?qs_path:"invalid path");qs_until=now_s()+3.0;next=now_s();
            if(loaded){pc_clamp_player_pitch(h);cdrom_apply_voice_preferences(h);if(menu.open)menu_toggle(&menu);fast=0;menu.reticle.ready=0;pc_crosshair_reset();if(audio_dev)p_SDL_ClearQueuedAudio(audio_dev);release_gate=1;gate2=1;menu.give_queued=h->give_pending;menu.kill_queued=h->kill_pending!=0;menu.debug_queued=pc_debug_request;clock_set_percent(h,menu.clock_percent?menu.clock_percent:100);}
        }
        pc_modern_actions=menu.open||release_gate?0:actions;
        pc_extra_actions=menu.open||release_gate?0:extra;
        pc_pitch_delta=menu.open||release_gate?0:pitch;
        pc_move_forward=menu.open||release_gate?0:forward;
        pc_move_strafe=menu.open||release_gate?0:strafe;
        pc_move_turn=menu.open||release_gate?0:turn;
        uint16_t wire=(uint16_t)(input|(actions&0x0009u));
        if(pc_options&PC_SWAP_CONFIRM)wire=controls_swap_confirm(wire);
        pad_host_set(0,1,menu.open||release_gate?0:wire);
        Controls second=controls;memcpy(second.binding[CONTROL_PAD],controls.pad2,sizeof controls.pad2);second.deadzone=controls.deadzone2;
        uint16_t input2=focused?read_input(pad2,raw2,&second,0):0;
        if(menu.open||!focused)gate2=1;else if(!input2)gate2=0;
        pad_host_set(1,pad2||raw2,menu.open||gate2?0:input2);
#ifdef HYBRID_PROFILE_BUILD
        perf_gpu_begin(&profile,frames+1,active_renderer==RENDERER_HARDWARE);
        profile.prep_start=now_s();
#endif
        gpu_color_prepare(h);
        if(pc_options&PC_WINDOW_3D){
            int rw=0,rh=0;if(!p_SDL_GetRendererOutputSize(ren,&rw,&rh)&&rw>0&&rh>0){
              if(rw>4096)rw=4096;
              if(rh>3072)rh=3072;
              if((int64_t)rw*3>(int64_t)rh*4)rw=rh*4/3;else rh=rw*3/4;
              size_t needed=(size_t)rw*rh;
              if(needed>frame_capacity){uint32_t*tmp=realloc(frame,needed*4);if(tmp){frame=tmp;frame_capacity=needed;}}
              if(needed<=frame_capacity)gpu_window_prepare(h,rw,rh);else gpu_window_release(h);
            }else gpu_window_release(h);
        }else gpu_window_release(h);
#ifdef HYBRID_PROFILE_BUILD
        profile.prep_ms=(now_s()-profile.prep_start)*1000;
#endif
        if(!menu.open&&!h->stopped&&!loaded) {
            if(!h->boot_phase&&(pc_options & PC_RAPID_FIRE)){writemem(h,0x80156d70u,0,1);writemem(h,0x80156e64u,0,1);}
            h->yield_at = h->steps + clock_frame_budget(h,frame_steps);
            if(audit_timing)phase_start=now_s();
            execute(h, use_c);
            if(audit_timing){guest_seconds+=now_s()-phase_start;guest_frames++;}
            if (h->stopped && h->reset_request) {
                fprintf(stderr, "Soft reset.\n");
                pc_debug_request=PC_DEBUG_NONE;menu.debug_queued=0;
                menu.reticle.ready=0;pc_crosshair_reset();
                if (!machine_reset(h))
                    stop(h, "soft reset failed: executable could not be reloaded", 0);
            }
            if (h->stopped) {
                fprintf(stderr, "Hybrid PC: development stop: %s\n", h->reason);

            }
        }
        /* Submit the generated tail before presenting the matching frame. */
        if(audio_dev) audio_submit_pending();
        int w, ht;
        if(audit_timing)phase_start=now_s();
        int direct=0,drawable_w=0,drawable_h=0;
        int cross_live=(controls.crosshair.enabled||menu.page==MENU_CROSSHAIR)&&pc_crosshair_live(h);
        if(cross_live){gpu_native_crosshair_sync(h,h->ram+CROSS_SPRITE_RAM);cross_capture(&menu.reticle,h->ram+CROSS_SPRITE_RAM,h->vram);}
        glr_crosshair(&controls.crosshair,&menu.reticle,cross_live);
        if(active_renderer==RENDERER_HARDWARE&&!menu.open&&!p_SDL_GetRendererOutputSize(ren,&drawable_w,&drawable_h))direct=gpu_window_present(h,drawable_w,drawable_h);
        if(direct){
            direct_frames++;
            if(audit_timing){extract_seconds+=now_s()-phase_start;phase_start=now_s();}
#ifdef HYBRID_PROFILE_BUILD
            perf_gpu_end(&profile);
#endif
            p_SDL_GL_SwapWindow(win);
        }else{
        /* The options screen is opaque; do not download a GPU game frame
         * merely to cover it completely with the menu. */
        int menu_only=menu.open&&overlay;
        if(menu_only){w=640;ht=480;}
        else{gpu_window_frame(h, frame, &w, &ht);if(cross_live&&!menu.open)cross_draw(frame,w,ht,&controls.crosshair,&menu.reticle);}
        if(audit_timing){extract_seconds+=now_s()-phase_start;phase_start=now_s();}
        if (!menu_only&&(!tex || w != tex_w || ht != tex_h)) {
            if (tex)
                p_SDL_DestroyTexture(tex);
            tex = p_SDL_CreateTexture(ren, SDL_PIXELFORMAT_XRGB8888, SDL_TEXTUREACCESS_STREAMING, w, ht);
            tex_w = w;
            tex_h = ht;

        }
        int wanted_h = menu.open ? 480 : ht > 240 ? 480 : 240;
        int render_ok=menu_only||tex!=NULL;
        if (wanted_h != logical_h) {
            if(p_SDL_RenderSetLogicalSize(ren, wanted_h * 4 / 3, wanted_h))render_ok=0;
            else logical_h = wanted_h;
        }
        if(render_ok)render_ok=menu_only?!p_SDL_RenderClear(ren):!p_SDL_UpdateTexture(tex,NULL,frame,w*4)&&!p_SDL_RenderClear(ren)&&!p_SDL_RenderCopy(ren,tex,NULL,NULL);
        if(render_ok&&menu.open&&overlay){
            if(!menu_tex)menu_tex=p_SDL_CreateTexture(ren,SDL_PIXELFORMAT_XRGB8888,SDL_TEXTUREACCESS_STREAMING,640,480);
            if(menu_tex){menu_draw(&menu,&controls,overlay,binding_name,device,save_error);render_ok=!p_SDL_UpdateTexture(menu_tex,NULL,overlay,640*4)&&!p_SDL_RenderCopy(ren,menu_tex,NULL,NULL);}
            else render_ok=0;
        }
#ifdef HYBRID_PROFILE_BUILD
        perf_gpu_end(&profile);
#endif
        if(render_ok){p_SDL_RenderPresent(ren);if(menu_only)menu_frames++;else cpu_frames++;}
        else if(active_renderer==RENDERER_HARDWARE){
            fprintf(stderr,"OpenGL presentation failed: %s; restoring Software.\n",p_SDL_GetError());renderer_failed=1;
        }else{
            /* Try again next frame (e.g. transient resize or device reset). */
            if(tex)p_SDL_DestroyTexture(tex);
            if(menu_tex)p_SDL_DestroyTexture(menu_tex);
            tex=menu_tex=NULL;tex_w=tex_h=logical_h=0;
        }
        }
        if(audit_timing)present_seconds+=now_s()-phase_start;
        frames++;
        title_frames++;
        double t = now_s();
        int title_tick=t-title_t>=1.0;
        if(title_tick){title_fps=title_frames/(t-title_t);title_t=t;title_frames=0;}
        uint32_t mask=controls.title_diagnostics&TITLE_DIAGNOSTICS_MASK;if(t<qs_until)mask|=TITLE_STATUS;
        if(title_tick||mask!=last_title_mask||((mask&TITLE_STATUS)&&t<qs_until)||((mask&TITLE_STOP)&&h->stopped)){
            char title[256];uint64_t native=0,enhanced=0;
            if((mask&TITLE_GPU_COMMITS)&&active_renderer==RENDERER_HARDWARE){glp_stats(&native,NULL,NULL);glh_stats(&enhanced,NULL,NULL,NULL);}
            hybrid_window_title(title,sizeof title,mask,title_fps,active_renderer==RENDERER_HARDWARE,glp_available(),menu.renderer_fallback,native,enhanced,t<qs_until?qs_message:menu.open?"Options":fast?"Fast forward":"",h->stopped?h->reason:NULL);
            if(strcmp(last_title,title)){p_SDL_SetWindowTitle(win,title);snprintf(last_title,sizeof last_title,"%s",title);}
            last_title_mask=mask;
        }
        if(audit_timing)phase_start=now_s();
        next += frame_time;
        if (fast || h->stopped) {
            if (h->stopped)
                sleep_s(frame_time);
            next = now_s();
        } else if (next > t)
            sleep_s(next - t);
        else if (t - next > 0.25)
            next = t; /* host fell behind: resynchronise instead of racing */
        if(audit_timing)pace_seconds+=now_s()-phase_start;
#ifdef HYBRID_PROFILE_BUILD
        perf_gpu_end(&profile);
        int pw=0,ph=0;if(ren)p_SDL_GetRendererOutputSize(ren,&pw,&ph);
        perf_end(&profile,h,frames,guest_seconds,extract_seconds,present_seconds,pace_seconds,audio_wait_seconds,pw,ph,active_renderer==RENDERER_HARDWARE,direct,menu.open,!!(pc_options&PC_RAPID_FIRE),pc_true_3d,!!(pc_options&PC_WINDOW_3D));
#endif
    }
#ifdef HYBRID_PROFILE_BUILD
    perf_close(&profile);
#endif
    if(audit_timing){uint64_t g[30];native_room_grid_stats(g);fprintf(stderr,"R123 native room grid:");for(unsigned i=0;i<30;i++)fprintf(stderr," %llu",(unsigned long long)g[i]);fputc('\n',stderr);}
    if(audit_timing){uint64_t g[57];native_room_lighting_stats(g);fprintf(stderr,"R124 native room lighting and traversal:");for(unsigned i=0;i<57;i++)fprintf(stderr," %llu",(unsigned long long)g[i]);fputc('\n',stderr);}
    if(audit_timing){uint64_t g[21];native_room_stats(g);fprintf(stderr,"R122 native room blocks:");for(unsigned i=0;i<21;i++)fprintf(stderr," %llu",(unsigned long long)g[i]);fputc('\n',stderr);}
    if(audit_timing){uint64_t g[19];native_model_setup_stats(g);fprintf(stderr,"R121 native model setup:");for(unsigned i=0;i<19;i++)fprintf(stderr," %llu",(unsigned long long)g[i]);fputc('\n',stderr);}
    if(audit_timing){uint64_t g[6];native_model_traversal_stats(g);fprintf(stderr,"R120 native model traversal: %llu %llu %llu %llu %llu %llu\n",(unsigned long long)g[0],(unsigned long long)g[1],(unsigned long long)g[2],(unsigned long long)g[3],(unsigned long long)g[4],(unsigned long long)g[5]);}
    if(audit_timing){uint64_t g[4];native_gouraud_stats(g);fprintf(stderr,"R119 native Gouraud G3 G4 GT3 GT4: %llu %llu %llu %llu\n",(unsigned long long)g[0],(unsigned long long)g[1],(unsigned long long)g[2],(unsigned long long)g[3]);}
    if(audit_timing){uint64_t flat[4],face[4];native_flat_stats(flat);native_model_face_stats(face);fprintf(stderr,"R118 native flat subdivision: %llu %llu %llu %llu; model face F3 F4 FT3 FT4: %llu %llu %llu %llu\n",(unsigned long long)flat[0],(unsigned long long)flat[1],(unsigned long long)flat[2],(unsigned long long)flat[3],(unsigned long long)face[0],(unsigned long long)face[1],(unsigned long long)face[2],(unsigned long long)face[3]);}
    if(audit_timing){uint64_t sub[4];native_subdivision_stats(sub);fprintf(stderr,"R117 native textured subdivision: child0=%llu child1=%llu child2=%llu child3=%llu\n",(unsigned long long)sub[0],(unsigned long long)sub[1],(unsigned long long)sub[2],(unsigned long long)sub[3]);}
    if(audit_timing){uint64_t g[5];native_geometry_stats(g);fprintf(stderr,"R118 native geometry: model_transform=%llu model_project=%llu room_corner=%llu gt4_project=%llu gt4_shade=%llu\n",(unsigned long long)g[0],(unsigned long long)g[1],(unsigned long long)g[2],(unsigned long long)g[3],(unsigned long long)g[4]);}
    if(audit_timing){uint64_t tc,ts,ti;glr_texture_scope_stats(&tc,&ts,&ti);fprintf(stderr,"R111 texture scope: compared_bytes=%llu skipped_bytes=%llu invalidations=%llu\n",(unsigned long long)tc,(unsigned long long)ts,(unsigned long long)ti);}
    if(audit_timing){uint64_t sd,sr,ss;glr_scope_stats(&sd,&sr,&ss);fprintf(stderr,"R110 resident DMA state: draws=%llu runs=%llu program_switches=%llu\n",(unsigned long long)sd,(unsigned long long)sr,(unsigned long long)ss);}
    if(audit_timing){uint64_t b,s,u,v,d,t;glr_submission_stats(&b,&s,&u,&v);glr_rect_stats(&d,&t);fprintf(stderr,"R112 submissions: compute_barriers=%llu barriers_saved=%llu uniform_updates=%llu uniform_saved=%llu rect_batches=%llu rect_triangles=%llu\n",(unsigned long long)b,(unsigned long long)s,(unsigned long long)u,(unsigned long long)v,(unsigned long long)d,(unsigned long long)t);}
    gpu_native_sync(h);glp_stop();gpu_window_release(h);gpu_color_release(h);free(frame);free(overlay);if(menu_tex)p_SDL_DestroyTexture(menu_tex);
    audio_audit_report();
    audio_set_sink(NULL, NULL);
    if (audio_dev)
        p_SDL_CloseAudioDevice(audio_dev);
    if (pad)
        p_SDL_GameControllerClose(pad);
    if(raw)p_SDL_JoystickClose(raw);
    if(pad2)p_SDL_GameControllerClose(pad2);
    if(raw2)p_SDL_JoystickClose(raw2);
    if (tex)
        p_SDL_DestroyTexture(tex);
    if(ren)p_SDL_DestroyRenderer(ren);
    p_SDL_DestroyWindow(win);
    p_SDL_Quit();
    double el = now_s() - start_t;
    fprintf(stderr, "Frames presented: %llu in %.2f s (%.2f fps), guest vblanks %llu, audio samples %llu\n",
            (unsigned long long)frames, el, el > 0 ? frames / el : 0.0, (unsigned long long)h->vblanks,
            (unsigned long long)audio_samples_generated());
    if(audit_timing)fprintf(stderr,"Host phase audit: frames=%llu guest_frames=%llu guest_ms=%.3f extraction_ms=%.3f presentation_ms=%.3f pacing_ms=%.3f (totals; guest includes GPU readbacks)\n",(unsigned long long)frames,(unsigned long long)guest_frames,guest_seconds*1000,extract_seconds*1000,present_seconds*1000,pace_seconds*1000);
    if(audit_timing){RasterAudit r=gpu_raster_audit_get();fprintf(stderr,"CPU polygon audit: native_loops=%llu native_box_pixels=%llu precise_loops=%llu precise_box_pixels=%llu enhanced_loops=%llu enhanced_box_pixels=%llu native_mirror_loops=%llu native_mirror_gpu_batches=%llu native_mirror_gpu_triangles=%llu (includes verification/replay; excludes non-triangle commands)\n",(unsigned long long)r.native_loops,(unsigned long long)r.native_box_pixels,(unsigned long long)r.precise_loops,(unsigned long long)r.precise_box_pixels,(unsigned long long)r.enhanced_loops,(unsigned long long)r.enhanced_box_pixels,(unsigned long long)r.enhanced_mirror_loops,(unsigned long long)r.native_mirror_gpu_batches,(unsigned long long)r.native_mirror_gpu_triangles);}
    if(audit_timing)fprintf(stderr,"R110 presentation audit: GPU_direct=%llu CPU_upload=%llu menu_only=%llu audio_wait_calls=%llu audio_wait_ms=%.3f (audio wait may be inside guest time)\n",(unsigned long long)direct_frames,(unsigned long long)cpu_frames,(unsigned long long)menu_frames,(unsigned long long)audio_wait_calls,audio_wait_seconds*1000);
    host_audit_audio=0;gpu_raster_audit_start(0);
    return h->stopped ? 1 : 0;
}

/* Exercise the actual SDL polling adapter using an unmapped virtual joystick.
 * SDL 2.0.14+ provides this API; no real controller is required. */
#include "../src/frontend.c"
#include <assert.h>
int main(void){
 assert(sdl_load());assert(p_SDL_Init(SDL_INIT_GAMECONTROLLER)==0);
 int (*attach)(int,int,int,int)=NULL;int (*detach)(int)=NULL;
 int (*set_axis)(SDL_Joystick*,int,Sint16)=NULL;
 int (*set_hat)(SDL_Joystick*,int,Uint8)=NULL;
 int (*set_button)(SDL_Joystick*,int,Uint8)=NULL;
 void (*update)(void)=NULL;
 *(void**)(&attach)=dlsym(sdl_lib,"SDL_JoystickAttachVirtual");
 *(void**)(&detach)=dlsym(sdl_lib,"SDL_JoystickDetachVirtual");
 *(void**)(&set_axis)=dlsym(sdl_lib,"SDL_JoystickSetVirtualAxis");
 *(void**)(&set_hat)=dlsym(sdl_lib,"SDL_JoystickSetVirtualHat");
 *(void**)(&set_button)=dlsym(sdl_lib,"SDL_JoystickSetVirtualButton");
 *(void**)(&update)=dlsym(sdl_lib,"SDL_JoystickUpdate");
 assert(attach&&detach&&set_axis&&set_hat&&set_button&&update);
 int n=attach(0,AXIS_COUNT,32,4);assert(n>=0&&!p_SDL_IsGameController(n));
 SDL_Joystick *raw=p_SDL_JoystickOpen(n);assert(raw);
 Controls c;controls_defaults(&c);for(int i=0;i<CONTROL_COUNT;i++)c.binding[CONTROL_PAD][i]=-1;
 c.binding[CONTROL_PAD][4]=-14;c.binding[CONTROL_PAD][5]=-15;c.binding[CONTROL_PAD][14]=31;
 assert(set_axis(raw,1,-24000)==0);assert(set_axis(raw,3,25000)==0);
 assert(set_hat(raw,0,3)==0);assert(set_button(raw,31,1)==0);update();
 int16_t axes[AXIS_COUNT];read_axes(NULL,raw,axes);
 assert(axes[1]==-24000&&axes[3]==25000);
 assert(set_axis(raw,6,24000)==0);assert(set_axis(raw,7,-25000)==0);update();read_axes(NULL,raw,axes);assert(axes[6]==24000&&axes[7]==-25000);
 c.binding[CONTROL_PAD][0]=controls_axis_token(6,1);c.binding[CONTROL_PAD][1]=controls_axis_token(7,0);assert((read_input(NULL,raw,&c,0)&3)==3);assert(set_axis(raw,6,0)==0);assert(set_axis(raw,7,0)==0);update();
 assert(controls_axis_value(axes,c.analog_axis[ANALOG_FORWARD])==24000);
 assert(controls_pitch_delta(controls_axis_value(axes,c.analog_axis[ANALOG_PITCH]),c.deadzone)>0);
 assert(read_input(NULL,raw,&c,0)==0x4030);
 assert(set_hat(raw,0,0)==0);assert(set_button(raw,31,0)==0);assert(set_axis(raw,1,0)==0);assert(set_axis(raw,3,0)==0);update();
 assert(read_input(NULL,raw,&c,0)==0);read_axes(NULL,raw,axes);assert(!axes[1]&&!axes[3]);
 assert(detach(n)==0);assert(!p_SDL_JoystickGetAttached(raw));p_SDL_JoystickClose(raw);p_SDL_Quit();
 puts("SDL virtual unmapped joystick: analog axes, POV diagonal, button 31, neutral and detach PASS");return 0;
}

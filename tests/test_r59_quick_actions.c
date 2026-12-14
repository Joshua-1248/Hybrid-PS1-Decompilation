#include "quick_actions.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 Controls c;controls_defaults(&c);QuickActions a={0};
 assert(qs_key_press(&c,62)==QS_SAVE_PRESS&&qs_key_press(&c,66)==QS_LOAD_PRESS);
 /* A complete short tap between samples is still an action. */
 qs_keys_down(&a,&c,62,1);assert(qs_input_update(&a,0,1)==QS_SAVE_PRESS);
 for(int i=0;i<120;i++){assert(qs_save_wait(&a,1));assert(qs_input_update(&a,0,1)==QS_SAVE_PRESS);}
 assert(!qs_save_wait(&a,1));qs_input_done(&a);
 /* Load wins over save and never waits for IRQ completion. */
 qs_keys_down(&a,&c,62,1);qs_keys_down(&a,&c,66,1);assert(qs_input_update(&a,24,1)==QS_LOAD_PRESS);assert(!qs_save_wait(&a,1));qs_input_done(&a);
 assert(!qs_input_update(&a,24,1));assert(!qs_input_update(&a,0,1));
 assert(qs_input_update(&a,16,1)==QS_LOAD_PRESS);qs_input_done(&a);assert(!qs_input_update(&a,16,1));
 /* Menu/focus changes suppress held buttons, but a fresh keyboard event works. */
 qs_input_suspend(&a);assert(!qs_input_update(&a,16,0));assert(!qs_input_update(&a,16,1));assert(!qs_input_update(&a,0,1));
 qs_keys_down(&a,&c,66,0);assert(!qs_input_update(&a,0,1));
 qs_input_suspend(&a);qs_keys_down(&a,&c,66,1);assert(qs_input_update(&a,0,1)==QS_LOAD_PRESS);qs_input_done(&a);
 c.modern[CONTROL_KEY][20]=63;assert(!qs_key_press(&c,66));assert(qs_key_press(&c,63)==QS_LOAD_PRESS);
 /* Later load cancels a deferred save. */
 qs_keys_down(&a,&c,62,1);assert(qs_input_update(&a,0,1)==QS_SAVE_PRESS);assert(qs_save_wait(&a,1));
 qs_keys_down(&a,&c,63,1);assert(qs_input_update(&a,0,1)==QS_LOAD_PRESS);qs_input_done(&a);
 /* Native guest screens cannot gate host input; the F12 overlay only gates save. */
 qs_keys_down(&a,&c,63,1);assert(qs_input_update_context(&a,0,1,1)==QS_LOAD_PRESS);qs_input_done(&a);
 qs_keys_down(&a,&c,62,1);assert(!qs_input_update_context(&a,0,1,1));
 assert(qs_input_update_context(&a,16,1,1)==QS_LOAD_PRESS);qs_input_done(&a);
 assert(!qs_input_update_context(&a,16,1,0));assert(!qs_input_update_context(&a,0,1,0));
 qs_keys_down(&a,&c,62,1);assert(qs_input_update_context(&a,0,1,0)==QS_SAVE_PRESS);
 assert(!qs_input_update_context(&a,0,1,1));
 c.modern[CONTROL_PAD][20]=4;c.modern[CONTROL_MOUSE][20]=4;
 assert(qs_binding_press(&c,CONTROL_PAD,4)==QS_LOAD_PRESS&&qs_binding_press(&c,CONTROL_MOUSE,4)==QS_LOAD_PRESS);
 assert(!qs_binding_press(&c,CONTROL_PAD,-1));
 a.events=qs_binding_press(&c,CONTROL_MOUSE,4);assert(qs_input_update_context(&a,0,1,1)==QS_LOAD_PRESS);qs_input_done(&a);
 /* Capture suppresses shortcuts and does not fire the held button afterward. */
 assert(!qs_input_update_context(&a,16,0,1));assert(!qs_input_update_context(&a,16,1,1));
 qs_keys_down(&a,&c,63,1);qs_input_suspend(&a);assert(qs_input_update_context(&a,0,0,0)==QS_LOAD_PRESS);qs_input_done(&a);
 puts("Quick actions: short taps, held edges, rebinding, priority, safe-boundary retry, focus and menu PASS");
}

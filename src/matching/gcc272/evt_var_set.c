#include "game/event.h"
extern s16 g_event_vars[];
void evt_var_set(HybridEvent *event) { g_event_vars[event->action] = (s16)event->data; }

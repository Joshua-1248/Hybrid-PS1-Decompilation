#include "quicksave.h"
int qs_runtime(QS*q,H*h){
 uint32_t owners[2]={language_owner==h,text_mode_owner==h};
 if(q->mode==1){const void*p=qs_block(q,NULL,sizeof owners);if(!p)return 0;memcpy(owners,p,sizeof owners);if(owners[0]>1||owners[1]>1)return 0;}else if(!qs_field(q,owners,sizeof owners))return 0;
 if(!qs_field(q,&pc_last_extra,sizeof pc_last_extra)||!qs_field(q,&pc_quick_left,sizeof pc_quick_left)||!qs_field(q,&pc_weapon_queue,sizeof pc_weapon_queue)||!qs_field(q,&pc_quick_reset,sizeof pc_quick_reset)||!qs_field(q,&pc_weapon_hold,sizeof pc_weapon_hold)||!qs_field(q,&pc_weapon_target,sizeof pc_weapon_target)||!qs_field(q,&pc_debug_request,sizeof pc_debug_request))return 0;
 if(!qs_field(q,&language_addr,sizeof language_addr)||!qs_field(q,language_original,sizeof language_original)||!qs_field(q,&language_length,sizeof language_length)||!qs_field(q,&text_mode_return,sizeof text_mode_return)||!qs_field(q,&text_mode_saved,sizeof text_mode_saved)||!qs_field(q,&text_mode_sp,sizeof text_mode_sp))return 0;
 if(q->mode==2){language_owner=owners[0]?h:NULL;text_mode_owner=owners[1]?h:NULL;pc_modern_actions=0;pc_extra_actions=0;pc_pitch_delta=pc_move_forward=pc_move_strafe=pc_move_turn=0;}return 1;
}

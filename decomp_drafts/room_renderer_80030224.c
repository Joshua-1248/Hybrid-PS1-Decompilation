/* JP [80030224,8003207c): complete staged room-renderer composition.
 * All internal room-renderer paths use the semantic stages; external
 * helpers retain the original guest ABI and dispatch through the engine.
 * Not installed in production or verified by historical compiler matching. */
#include "renderer_entry_shared.h"
uint32_t room_renderer_entry_draft(H*),room_renderer_geometry_setup_draft(H*),room_renderer_revisit_draft(H*),room_renderer_texture_grid_draft(H*),room_renderer_horizontal_draft(H*),room_renderer_wall_draft(H*),room_renderer_tail_draft(H*);
uint32_t room_renderer_draft(H*h){
 uint32_t exit=h->r[31];
 for(unsigned i=0;i<100000&&!h->stopped;i++){
  if(h->pc==exit)return exit;
  switch(h->pc){
   case 0x80030224:case 0x800302d0:room_renderer_entry_draft(h);break;
   case 0x800305c4:room_renderer_geometry_setup_draft(h);break;
   case 0x80030884:room_renderer_revisit_draft(h);break;
   case 0x80030bb8:room_renderer_texture_grid_draft(h);break;
   case 0x80030f4c:room_renderer_horizontal_draft(h);break;
   case 0x800314bc:room_renderer_wall_draft(h);break;
   case 0x80031f84:case 0x80031ff0:case 0x80032018:room_renderer_tail_draft(h);break;
   case 0x8002f748:if(!call(h,0x8002f748,0x800305c4))return h->pc;break;
   default:stop(h,"unexpected room renderer stage",h->pc);return h->pc;
  }
 }
 if(!h->stopped&&h->pc!=exit)stop(h,"room renderer stage budget",h->pc);
 return h->pc;
}

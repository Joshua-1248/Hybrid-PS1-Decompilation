/* JP 5.877 room_render_gte_setup, 292 ASM bytes. Semantic draft of the
 * caller. RotMatrix remains the original translated library routine;
 * no claim of historical compiler match or native dispatch integration. */
#include "runtime.h"
static void rot_matrix(H*h,uint32_t angles,uint32_t matrix){
 uint32_t pc=h->pc,ra=h->r[31];
 h->r[4]=angles;h->r[5]=matrix;h->r[31]=RETURN_PC;h->pc=0x8006e8acu;
 h->exec_depth++;execute(h,0);h->exec_depth--;
 h->pc=pc;h->r[31]=ra;
}
uint32_t room_render_gte_setup_draft(H*h){
 uint32_t sp=h->r[29]-56,angles=sp+16,view=0x801014c8u,yaw=0x80101838u;
 h->r[29]=sp;
 writemem(h,sp+44,h->r[17],4);writemem(h,sp+52,h->r[31],4);
 writemem(h,sp+48,h->r[18],4);writemem(h,sp+40,h->r[16],4);
 writemem(h,angles+4,0,2);writemem(h,angles,readmem(h,0x8009e7b8u,4),2);
 writemem(h,angles+2,0u-readmem(h,0x8009e826u,2),2);
 rot_matrix(h,angles,view);
 writemem(h,angles,0,2);writemem(h,angles+4,0,2);
 writemem(h,angles+2,0u-readmem(h,0x8009e826u,2),2);
 rot_matrix(h,angles,yaw);
 for(unsigned i=0;i<3;i++)writemem(h,sp+24+4*i,0,4);
 for(unsigned i=0;i<3;i++)writemem(h,view+20+4*i,0,4);
 for(unsigned i=0;i<3;i++)writemem(h,yaw+20+4*i,0,4);
 for(unsigned i=0;i<8;i++)gte_write(h,i,1,readmem(h,view+4*i,4));
 uint32_t focal=readmem(h,0x8009d308u,4);
 writemem(h,h->r[28]+0x1540u,focal,4);gte_write(h,26,1,focal);
 /* Inlined semantic equivalent of SetFogNear(1000, focal). Keep its
  * observed stack return-address store and signed DIV results. */
 if(!focal){stop(h,"unsupported trap",0x0007000du);return 0;}
 int32_t numerator=-320000,den=(int32_t)focal;
 h->lo=(uint32_t)(numerator/den);h->hi=(uint32_t)(numerator%den);
 writemem(h,sp-8,0x8002f8ecu,4);
 gte_write(h,27,1,h->lo);gte_write(h,28,1,0x01400000u);
 for(unsigned i=21;i<=23;i++)gte_write(h,i,1,0);
 h->r[29]=sp+56;
 return (uint32_t)numerator;
}

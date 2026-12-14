/* Partial semantic reconstruction: [80030224,800305c4).
 * Includes the 800303c0 capped-list branch.
 * Stops at entity rendering, room geometry entry, or the original epilogue. */
#include "renderer_entry_shared.h"
uint32_t room_renderer_entry_draft(H*h){
 uint32_t *r=h->r,sp=r[29],gp=r[28];
 if(h->pc!=0x800302d0){sp-=168;r[29]=sp;
 w32(h,sp+164,r[31]);w32(h,sp+160,r[30]);for(unsigned i=16;i<=23;i++)w32(h,sp+128+4*(i-16),r[i]);
 w32(h,sp+72,0);w32(h,gp+0x1728,0);w32(h,gp+0x181c,0);
 if(rd(h,0x80156d9c)&&((int32_t)rd(h,0x80156da4)>=481||(rd(h,0x8009e980)&16)))w32(h,sp+72,32);
 w32(h,sp+88,0x80151348);r[15]=0x801010c8;w32(h,sp+80,r[15]);r[4]=u16(h,r[15]);r[2]=(int32_t)(int16_t)r[4];
 if((int32_t)r[2]<0)return h->pc=0x80032018;
 r[22]=0x1f800094;}r[3]=rd(h,0x8009e860);r[2]=rd(h,0x8009e888)<r[3];if(!r[2])return h->pc=0x80032018;
 renderer_matrix(h,0x801014c8,5);r[4]=(int32_t)(int16_t)r[4];r[3]=0x801575a0;r[18]=r[3]+104*r[4];
 r[15]=rd(h,sp+80)+2;w32(h,sp+80,r[15]);r[2]=u16(h,r[18]+70)&0x1000;
 uint32_t room=r[18];
 if(r[2]){r[5]=room;if(!call(h,0x8002ffdc,0x80030368))return h->pc;}else r[2]=u8(h,room+56);
 w16(h,gp+0x16f4,r[2]);r[3]=(int8_t)u8(h,room+47);r[2]=r[3];r[4]=room+60;
 if(r[3]){w8(h,room+47,r[3]-1);r[3]=u8(h,room+46);r[2]=s16(h,gp+0x16f4)<(int32_t)r[3];if(r[2]){w16(h,gp+0x16f4,r[3]);r[4]=0x8009d0dc;}}
 else {r[2]=u16(h,gp+0x16f4);w8(h,room+46,r[2]);}
 r[3]=u16(h,gp+0x16f4)+rd(h,sp+72);w16(h,gp+0x16f4,r[3]);r[3]=(int16_t)r[3];
 for(unsigned i=0;i<3;i++){md(h,r[3],u8(h,r[4]+i),1,0);r[15]=h->lo;r[2]=(int32_t)r[15]>>8;w8(h,i?0x8009e84c+i:gp+0x17f8,r[2]);}
 r[1]=0x800a0000;if((r[2]&255)<24)w8(h,0x8009e84e,16);
 r[3]=rd(h,0x8009e860);r[2]=rd(h,0x8009e888)<r[3];if(!r[2])return h->pc=0x80032018;
 /* Visibility-list marker suppresses duplicate entity enumeration. */
 r[15]=rd(h,sp+88);r[2]=(int8_t)u8(h,r[15]);r[12]=0;if(r[2])return h->pc=0x800305c4;
 const uint32_t entries=0x800a05c0;
 r[3]=rd(h,room+100);r[10]=0;
 if(r[3]){
  r[8]=128;r[4]=entries;r[7]=s16(h,0x8009e8c4);r[6]=s16(h,0x8009e8ca);
  do{
   uint32_t dx=s16(h,r[3]+20)-r[7],dz=s16(h,r[3]+22)-r[6];md(h,dx,dx,1,0);r[5]=h->lo;md(h,dz,dz,1,0);r[9]=h->lo;r[2]=r[5]+r[9];
   r[10]++;w32(h,r[4],r[3]);w32(h,r[4]+4,r[2]);r[4]+=8;
   if(r[10]==128){r[12]=rd(h,r[3]);break;}r[3]=rd(h,r[3]);
  }while(r[3]);
 }
 /* Stable ascending distance sort with the original last-swap bound. */
 r[17]=r[10]-1;r[4]=UINT32_MAX;
 if((int32_t)r[17]>=0){r[11]=entries+8;do{
  r[8]=0;for(unsigned i=0;i<r[17];i++){
   r[6]=i*8;r[15]=entries;r[7]=entries+r[6];r[9]=i+1;uint32_t right=r[7]+8;
   r[3]=rd(h,r[7]+4);r[2]=(int32_t)rd(h,right+4)<(int32_t)r[3];
   if(r[2]){uint32_t ptr=rd(h,r[7]),dist=rd(h,r[7]+4);w32(h,gp+0x1544,ptr);w32(h,gp+0x1548,dist);w32(h,r[7],rd(h,right));w32(h,r[7]+4,rd(h,right+4));w32(h,right,ptr);w32(h,right+4,dist);r[3]=ptr;r[4]=i;}
   r[8]=r[9];r[2]=r[9]<r[17];r[6]=r[8]*8;
  }r[17]=r[4];r[4]=UINT32_MAX;
 }while((int32_t)r[17]>=0);}
 r[4]=entries;r[5]=r[10];r[6]=r[12];r[31]=0x800305c4;return h->pc=0x8002f748;
}

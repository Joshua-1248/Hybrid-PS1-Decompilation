/* JP model rendering setup, [8002dc44,8002e0ac), 1128 bytes.
 * Guest ABI includes stack arguments; original shared model renderer remains
 * an AOT call. Staged semantic C, not MIPS byte matching. */
#include "rendering_draft_shared.h"
uint32_t model_render_setup_draft(H*h,uint32_t model,uint32_t frame,uint32_t x,uint32_t y){
 uint32_t sp=h->r[29]-296,gp=h->r[28],saved[10];
 for(unsigned i=0;i<8;i++){saved[i]=h->r[16+i];w32(h,sp+256+4*i,saved[i]);}
 saved[8]=h->r[30];saved[9]=h->r[31];w32(h,sp+288,saved[8]);w32(h,sp+292,saved[9]);h->r[29]=sp;
 w16(h,sp+0xb0,model);w16(h,sp+0xb8,frame);
 uint32_t z=u16(h,sp+0x138),angle=u16(h,sp+0x13c),rgb[3],accent[3],outer[3];
 h->r[17]=rd(h,sp+0x168);h->r[30]=z;h->r[18]=x;h->r[19]=y;
 w16(h,sp+0xc0,angle);
 for(unsigned i=0;i<3;i++){rgb[i]=u8(h,sp+0x140+4*i);w8(h,sp+0xc8+8*i,rgb[i]);accent[i]=u8(h,sp+0x14c+4*i);h->r[20+i]=accent[i];outer[i]=u8(h,sp+0x158+4*i);w8(h,sp+0xe0+8*i,outer[i]);}
 w32(h,gp+0x80,rd(h,gp+0x80)+129);h->r[4]=rd(h,0x8009d308);if(!call(h,0x8006e89c,0x8002dcec))goto done;
 uint32_t base_matrix=0x801014c8;h->r[16]=base_matrix;
 for(unsigned i=0;i<3;i++)w16(h,sp+32+2*i,0);
 h->r[4]=sp+32;h->r[5]=base_matrix;if(!call(h,0x8006e8ac,0x8002dd0c))goto done;
 for(unsigned i=0;i<3;i++)w32(h,sp+40+4*i,0);
 h->r[4]=base_matrix;h->r[5]=sp+40;if(!call(h,0x8006e69c,0x8002dd24))goto done;
 h->r[4]=base_matrix;if(!call(h,0x8006e6cc,0x8002dd2c))goto done;
 h->r[4]=base_matrix;if(!call(h,0x8006e72c,0x8002dd34))goto done;
 h->r[4]=160;if(!call(h,0x8006e89c,0x8002dd3c))goto done;
 h->r[17]=(int16_t)h->r[17];uint32_t ot=rd(h,0x8009e78c);h->r[4]=(int32_t)rd(h,ot+0x98)>>1;h->r[5]=h->r[17]+128;if(!call(h,0x8006e87c,0x8002dd5c))goto done;
 w16(h,sp+56,x);w16(h,sp+58,y);w16(h,sp+60,z);
 gte_write(h,0,0,rd(h,sp+56));gte_write(h,1,0,rd(h,sp+60));gte_cmd(h,0x00180001);w32(h,sp+0xa8,gte_read(h,19,0));
 uint32_t rotation=sp+64,translation=sp+72,matrix=sp+88,light=0x800a04e0,colors=0x800a0500,scale_matrix=0x800a0520;
 h->r[23]=rotation;h->r[19]=matrix;w16(h,rotation,0);w16(h,rotation+4,0);w16(h,rotation+2,angle);w32(h,sp+0xa8,rd(h,sp+0xa8)*2);
 for(unsigned i=0;i<3;i++)w32(h,translation+4*i,s16(h,sp+56+2*i));
 h->r[4]=rotation;h->r[5]=matrix;h->r[6]=s16(h,sp+58);h->r[7]=s16(h,sp+60);if(!call(h,0x8006e8ac,0x8002ddd0))goto done;
 h->r[30]=translation;h->r[4]=matrix;h->r[5]=translation;if(!call(h,0x8006e69c,0x8002dde0))goto done;
 h->r[20]=accent[0]<<5;if(!call(h,0x8006e44c,0x8002dde8))goto done;
 h->r[18]=rgb[0];h->r[17]=rgb[1];h->r[16]=rgb[2];h->r[21]=accent[1]<<5;h->r[22]=accent[2]<<5;
 for(unsigned i=0;i<3;i++){w32(h,sp+0x98+4*i,rgb[i]<<5);w16(h,colors+6*i,rgb[i]<<5);w16(h,colors+6*i+2,accent[i]<<5);w16(h,colors+6*i+4,outer[i]<<5);}
 w32(h,sp+0xf8,outer[0]<<5);h->r[18]>>=1;h->r[4]=colors;if(!call(h,0x8006e6fc,0x8002de88))goto done;
 h->r[17]>>=1;h->r[16]>>=1;background(h,rgb);h->r[4]=0x800a04c0;h->r[5]=matrix;h->r[17]=light;h->r[6]=light;
 if(!call(h,0x8006e33c,0x8002dec4))goto done;
 h->r[16]=sp+120;for(unsigned i=0;i<3;i++)w32(h,translation+4*i,0);w16(h,rotation,0);w16(h,rotation+4,0);w16(h,rotation+2,(-rd(h,gp+0x80))&4095);
 h->r[4]=rotation;h->r[5]=h->r[16];if(!call(h,0x8006e8ac,0x8002def8))goto done;
 h->r[4]=h->r[16];h->r[5]=translation;if(!call(h,0x8006e69c,0x8002df04))goto done;
 h->r[4]=light;h->r[5]=h->r[16];if(!call(h,0x8006e58c,0x8002df10))goto done;
 load_light(h,light);uint32_t scale=rd(h,sp+0x164);w16(h,scale_matrix,(int32_t)scale>>4);w16(h,scale_matrix+16,(int32_t)scale>>5);
 uint32_t scaled=s16(h,0x8009e74a)?scale:(uint32_t)((int32_t)attenuated(scale)>>8);h->r[18]=scaled;w16(h,scale_matrix+8,(int32_t)scaled>>5);
 h->r[17]=matrix;h->r[4]=matrix;h->r[5]=scale_matrix;if(!call(h,0x8006e58c,0x8002dfb0))goto done;
 h->r[16]=s16(h,sp+0xc0)/1024;if(!call(h,0x8006e4ec,0x8002dfd4))goto done;
 for(unsigned i=0;i<3;i++)gte_write(h,21+i,1,(rgb[i]>>2)<<4);
 h->r[4]=s16(h,sp+0xb0);h->r[5]=s16(h,sp+0xb8);h->r[6]=h->r[16];h->r[7]=s16(h,sp+0xa8);w32(h,sp+16,scaled);w32(h,sp+20,sp+0x98);w32(h,sp+24,matrix);
 if(!call(h,0x8002a304,0x8002e044))goto done;
 ot=rd(h,0x8009e78c);h->r[2]=1;for(unsigned i=0;i<3;i++)w16(h,colors+4+6*i,1);
 h->r[4]=(int32_t)rd(h,ot+0x98)>>1;h->r[5]=rd(h,ot+0x9c);call(h,0x8006e87c,0x8002e078);
 done:for(unsigned i=0;i<8;i++)h->r[16+i]=saved[i];h->r[30]=saved[8];h->r[31]=saved[9];h->r[29]=sp+296;return h->r[2];
}

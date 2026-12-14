/* JP ECD model rendering wrapper, [8002e0ac,8002e4f8), 1100 bytes.
 * Reconstructs setup, directional lighting, scaling, frame selection and the
 * original common model renderer call. Staged semantic C, not MIPS matching. */
#include "rendering_draft_shared.h"
uint32_t ecd_render_model_draft(H*h,uint32_t e,uint32_t d,uint32_t frame){
 uint32_t sp=h->r[29]-80,gp=h->r[28],saved[6];
 for(unsigned i=0;i<5;i++){saved[i]=h->r[16+i];w32(h,sp+56+4*i,saved[i]);}
 saved[5]=h->r[31];w32(h,sp+76,saved[5]);h->r[29]=sp;
 h->r[18]=e;h->r[19]=d;h->r[20]=frame;
 h->r[2]=0;if(rd(h,0x8009e888)>=rd(h,0x8009e860))goto done;
 w16(h,gp+0x1510,u16(h,e+0x14)-u16(h,0x8009e8c4));
 w16(h,gp+0x1512,u16(h,e+0x18)-u16(h,0x8009e8c6));
 w16(h,gp+0x1514,u16(h,e+0x16)-u16(h,0x8009e8ca));
 gte_write(h,0,0,rd(h,0x8009e564));gte_write(h,1,0,rd(h,0x8009e568));gte_cmd(h,0x00180001);
 w32(h,0x8009e574,gte_read(h,19,0));uint32_t depth=rd(h,gp+0x1520);
 h->r[2]=(int32_t)depth<81;if(h->r[2])goto done;
 uint32_t matrix=0x800a04a0,translation=0x800a0490,light=0x800a04e0,colors=0x800a0500,scale_matrix=0x800a0520;
 h->r[17]=matrix;h->r[16]=translation;
 w16(h,gp+0x1518,0);for(unsigned i=0;i<3;i++)w32(h,translation+4*i,s16(h,gp+0x1510+2*i));
 w32(h,gp+0x1520,depth*2);w16(h,gp+0x151c,0);w16(h,gp+0x151a,u16(h,e+0x1e));
 h->r[4]=0x8009e56c;h->r[5]=matrix;h->r[6]=(uint32_t)s16(h,gp+0x1514);h->r[7]=depth;
 if(!call(h,0x8006eb3c,0x8002e1c4))goto done;
 h->r[4]=matrix;h->r[5]=translation;if(!call(h,0x8006e69c,0x8002e1d0))goto done;
 if(!call(h,0x8006e44c,0x8002e1d8))goto done;
 h->r[4]=(uint32_t)(s16(h,e+0x14)-s16(h,0x8009e8c4));h->r[5]=(uint32_t)(s16(h,e+0x16)-s16(h,0x8009e8ca));
 if(!call(h,0x8009d5b4,0x8002e1fc))goto done;
 uint32_t quadrant=(u16(h,e+0x1e)-h->r[2])&4095;w16(h,gp+0x1504,quadrant);w16(h,gp+0x1504,quadrant>>10);
 uint32_t mode=u16(h,d),rgb[3];for(unsigned i=0;i<3;i++)rgb[i]=u8(h,0x8009e84c+i);
 if(mode&0x300){uint32_t shade=ecd_uniform_shade(h,mode);for(unsigned i=0;i<3;i++)w8(h,gp+0x1526-i,shade);}
 else for(unsigned i=0;i<3;i++)w8(h,gp+0x1524+i,rgb[i]);
 for(unsigned i=0;i<3;i++){uint32_t c=u8(h,gp+0x1524+i)<<5;w32(h,sp+32+i*4,c);for(unsigned j=0;j<3;j++)w16(h,colors+6*i+4-2*j,c);}
 if(rd(h,sp+40)<1536)w16(h,colors+14,1536);
 h->r[4]=colors;h->r[5]=colors;if(!call(h,0x8006e6fc,0x8002e33c))goto done;
 background(h,rgb);h->r[4]=0x800a04c0;h->r[5]=matrix;h->r[16]=light;h->r[6]=light;
 if(!call(h,0x8006e33c,0x8002e398))goto done;
 load_light(h,light);uint32_t scale=rd(h,e+8);w16(h,scale_matrix,(int32_t)scale>>5);w16(h,scale_matrix+16,(int32_t)scale>>5);
 uint32_t scaled=(rd(h,e+4)&0x01000000)||s16(h,0x8009e74a)?scale:(uint32_t)((int32_t)attenuated(scale)>>8);
 h->r[16]=scaled;w16(h,scale_matrix+8,(int32_t)scaled>>5);
 h->r[17]=matrix;h->r[4]=matrix;h->r[5]=scale_matrix;if(!call(h,0x8006e58c,0x8002e464))goto done;
 if(!call(h,0x8006e4ec,0x8002e46c))goto done;
 uint32_t model=u16(h,d+2);w16(h,gp+0x150c,model);w16(h,gp+0x1508,u16(h,d+4));h->r[4]=(int16_t)model;h->r[5]=frame;
 if(!call(h,0x8002a1fc,0x8002e48c))goto done;
 if(u16(h,d)&0x400)w16(h,gp+0x150c,u16(h,gp+0x150c)|128);
 h->r[4]=s16(h,gp+0x150c);h->r[5]=s16(h,gp+0x1508);h->r[6]=s16(h,gp+0x1504);h->r[7]=s16(h,gp+0x1520);
 w32(h,sp+16,scaled);w32(h,sp+20,sp+32);w32(h,sp+24,matrix);
 call(h,0x8002a304,0x8002e4d4);
 done:for(unsigned i=0;i<5;i++)h->r[16+i]=saved[i];h->r[31]=saved[5];h->r[29]=sp+80;return h->r[2];
}

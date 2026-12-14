/* JP 5.877 [8002a304,8002b32c): staged semantic model renderer.
 * Entry helper exposes the first primitive boundary for testing.
 * Complete function is model_renderer_draft below; no production integration. */
#include "renderer_entry_shared.h"
#ifdef HYBRID_SEMANTIC_MODEL_BRIDGE
#include "model_packet_bridge.h"
#endif
static uint32_t model_select_primitive(H*h);
uint32_t model_renderer_entry_draft(H*h){
 uint32_t *r=h->r,sp=r[29]-72,flags=r[4];
 for(unsigned i=16;i<=23;i++)w32(h,sp+32+4*(i-16),r[i]);w32(h,sp+64,r[30]);
 r[29]=sp;r[22]=r[6];r[6]=flags;r[15]=r[5];r[3]=rd(h,sp+88);r[9]=rd(h,sp+92);r[5]=rd(h,sp+96);r[4]=flags&128;
 for(unsigned i=0;i<3;i++){uint32_t v=rd(h,r[9]+4*i);w16(h,sp+8+2*i,r[4]?v*2+1024:v);}
 r[2]=(flags&127)*4;r[1]=0x80100000+r[2];r[6]=rd(h,r[1]+0x18d8);r[11]=0x1f800000;
 if(!r[6])return h->pc=0x8002b2fc;
 uint32_t model=r[6];md(h,rd(h,model+8),r[3],1,0);r[11]=0x1f800020;r[4]=0x8009fc48;
 r[21]=u16(h,model+6);r[20]=u16(h,model+4);r[23]=h->lo;r[3]=(int32_t)r[23]>>17;r[2]=rd(h,r[5]+24)-r[3];w32(h,r[5]+24,r[2]);if((int32_t)r[2]<0)r[22]+=4;
 renderer_matrix(h,r[5],8);
 r[24]=rd(h,rd(h,model+12)+4u*(int32_t)(int16_t)r[15]);
 unsigned n=u8(h,model+1);r[3]=r[4]-8;r[2]=n;w32(h,sp+16,n);
 for(unsigned i=0;i<n;i++){
  gte_write(h,0,0,rd(h,r[24]));gte_write(h,1,0,rd(h,r[24]+4));gte_cmd(h,0x480012);
  r[24]+=12;r[3]+=8;
  for(unsigned j=0;j<3;j++){r[12+j]=gte_read(h,9+j,0);w16(h,r[3]+2*j,r[12+j]);}
  w32(h,sp+16,--r[2]);
 }
 renderer_matrix(h,0x801014c8,8);
 md(h,n+3,0x55555556,1,0);r[3]=r[4];r[4]=r[11]-12;r[23]=h->hi;r[2]=r[23];w32(h,sp+16,r[2]);
 while(r[2]){
  for(unsigned j=0;j<6;j++)gte_write(h,j,0,rd(h,r[3]+4*j));
#ifdef HYBRID_SEMANTIC_MODEL_BRIDGE
  uint32_t saved_at=h->at;h->at=0x8002a54cu;
#endif
  gte_cmd(h,0x280030);
  r[3]+=24;r[4]+=12;for(unsigned j=0;j<3;j++){
#ifdef HYBRID_SEMANTIC_MODEL_BRIDGE
   h->at=0x8002a558u+4*j;
#endif
   pc_store_sxy(h,r[4]+4*j,12+j);
  }
#ifdef HYBRID_SEMANTIC_MODEL_BRIDGE
  h->at=saved_at;
#endif
  w32(h,sp+16,--r[2]);
 }
 /* Per-frame primitive list, lighting/detail limits and first primitive selection. */
 int32_t shade=(int16_t)r[7];r[12]=(shade>>5)+60;r[8]=shade>>6;
 int32_t frame=(int16_t)r[15];r[24]=rd(h,rd(h,model+12)+4u*frame);r[4]=rd(h,model+20);r[3]=32u*frame+r[4];r[19]=rd(h,r[3]+4u*(int32_t)(int16_t)r[22]);
 r[5]=(int32_t)r[12]<256;r[10]=r[8];if(!r[5])r[12]=255;r[2]=(int32_t)r[8]<256;if(!r[2])r[10]=255;
 gte_write(h,8,0,r[7]);for(unsigned i=0;i<3;i++)gte_write(h,9+i,0,rd(h,r[9]+4*i));
 r[3]=rd(h,model+16);r[9]=rd(h,r[3]+4*u8(h,r[19]));r[3]=u8(h,r[9]+23);r[2]=r[12]<<16;
 if((int32_t)r[3]<(int16_t)r[10])return h->pc=0x8002b2fc;
 r[2]=(int32_t)r[3]<(int16_t)r[12];r[23]=r[2]?1:7;w32(h,sp+24,r[23]);if(r[2]){r[23]=0xe74;gte_write(h,8,0,r[23]);}r[4]=255;
 r[5]=u8(h,r[19]);r[3]=rd(h,model+16);r[2]=r[5];r[30]=rd(h,r[3]);r[18]=sp+8;if(r[2]==255)return h->pc=0x8002b2fc;
 r[15]=0xffffff;r[16]=0xff000000;return model_select_primitive(h);
}

static uint32_t model_select_primitive(H*h){
 uint32_t *r=h->r,sp=r[29];r[2]=rd(h,0x8009e888)<rd(h,0x8009e860);r[3]=r[5]&255;if(!r[2])return h->pc=0x8002b2fc;
 r[9]=r[30]+28*r[3];r[19]++;uint32_t rec=r[9];
 r[4]=(~u8(h,rec+27)&(1u<<(r[22]&31)))<<16;r[7]=u8(h,rec);r[6]=u8(h,rec+1);r[25]=u8(h,rec+2);r[10]=u8(h,rec+19);r[17]=u8(h,rec+3);
 r[5]=rd(h,r[11]+4*r[7]);r[3]=rd(h,r[11]+4*r[6]);r[2]=rd(h,r[11]+4*r[25]);gte_write(h,12,0,r[5]);gte_write(h,14,0,r[2]);gte_write(h,13,0,r[3]);gte_cmd(h,0x1400006);
 r[2]=sp+16;w32(h,r[2],gte_read(h,24,0));if(!r[4]){r[2]=rd(h,sp+16);if((int32_t)r[2]<=0)return h->pc=0x8002b2e8;}
 r[23]=rd(h,sp+24);r[3]=r[10]&r[23];r[2]=4*r[3];r[1]=0x80010000+r[2];r[2]=rd(h,r[1]+0x1ca0);return h->pc=r[2];
}

/* One packet writer for the eight original PS1 model primitive variants.
 * Gouraud variants use per-vertex normals; flat variants use the caller RGB
 * vector. All retain the original packet format, depth slot and command byte. */
static void model_emit_primitive(H*h,unsigned kind){
 uint32_t *r=h->r,sp=r[29],rec=r[9],p=rd(h,0x8009e888),ot=rd(h,0x8009e78c)+128;
 unsigned n=3+(kind&1),textured=!!(kind&4),gouraud=!!(kind&2),stride=4*(1+textured+gouraud);
 static const uint8_t words[8]={4,5,6,8,7,9,9,12};
 static const uint8_t cmd[8]={0x20,0x28,0x30,0x38,0x24,0x2c,0x36,0x3e};
 unsigned ids[4]={r[7],r[6],r[25],r[17]};
 w32(h,0x8009e888,p+4*(words[kind]+1));w8(h,p+3,words[kind]);
 if(!gouraud){
  for(unsigned i=0;i<3;i++)gte_write(h,9+i,0,u16(h,r[18]+2*i));
  gte_write(h,6,0,rd(h,rec+(textured?16:12)));gte_cmd(h,0x680029);
 }else{
  for(unsigned i=0;i<n;i++){
   uint32_t normal=r[24]+12*ids[i]+6;
   for(unsigned j=0;j<3;j++)w16(h,sp+2*j,u16(h,normal+2*j));
   gte_write(h,0,0,rd(h,sp));gte_write(h,1,0,rd(h,sp+4));gte_write(h,6,0,rd(h,rec+12+4*i));gte_cmd(h,0xe80413);
   w32(h,p+4+i*stride,gte_read(h,22,0));
  }
 }
 w32(h,p,(rd(h,p)&0xff000000)|(rd(h,ot)&0xffffff));w32(h,ot,(rd(h,ot)&0xff000000)|(p&0xffffff));
#ifdef HYBRID_SEMANTIC_MODEL_BRIDGE
 pc_model_packet_header(h,p,rd(h,p));
#endif
 for(unsigned i=0;i<n;i++){
  uint32_t src=r[11]+4*ids[i],dst=p+8+i*stride,raw=rd(h,src);w32(h,dst,raw);
#ifdef HYBRID_SEMANTIC_MODEL_BRIDGE
  pc_model_packet_vertex(h,dst,src,raw);
#endif
  if(textured){unsigned uv=p+12+i*stride;w16(h,uv,u16(h,rec+4+2*i));if(i<2)w16(h,uv+2,r[i?20:21]);}
 }
 if(!gouraud)w32(h,p+4,gte_read(h,22,0));
 w8(h,p+7,cmd[kind]);
}
uint32_t model_renderer_draft(H*h){
 static const uint32_t targets[8]={0x8002a75c,0x8002a82c,0x8002a910,0x8002aab4,0x8002acc4,0x8002adbc,0x8002aed4,0x8002b0a8};
 uint32_t pc=model_renderer_entry_draft(h),*r=h->r;
 while(pc!=0x8002b2fc&&!h->stopped){
  if(pc!=0x8002b2e8){unsigned i=0;while(i<8&&targets[i]!=pc)i++;if(i==8){stop(h,"unexpected model primitive selector",pc);return r[2];}model_emit_primitive(h,i);}
  r[5]=u8(h,r[19]);r[2]=255;r[3]=r[5];if(r[3]==255)break;pc=model_select_primitive(h);
 }
 uint32_t sp=r[29];for(unsigned i=16;i<=23;i++)r[i]=rd(h,sp+32+4*(i-16));r[30]=rd(h,sp+64);r[29]=sp+72;h->pc=r[31];return r[2];
}

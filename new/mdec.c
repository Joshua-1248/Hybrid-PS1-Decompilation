/* Motion decoder host device. Register protocol and transform equations are
 * based on the PSX-SPX MDEC specification, with a bounded software reservoir.
 * The hardware's precise FIFO latency and integer rounding are not claimed. */
#include "mdec.h"
#include <string.h>
static int clamp(int v,int lo,int hi){return v<lo?lo:v>hi?hi:v;}
static int sign10(unsigned v){v&=1023;return v>=512?(int)v-1024:(int)v;}
static int signed9(int v){v&=511;return v>=256?v-512:v;}
static int roundshift(int64_t a,unsigned b){return (int)((a+(INT64_C(1)<<(b-1)))>>b);}
static unsigned depth(const MdecState*m){return (m->command>>27)&3;}
static const uint8_t zz[64]={0,1,8,16,9,2,3,10,17,24,32,25,18,11,4,5,12,19,26,33,40,48,41,34,27,20,13,6,7,14,21,28,35,42,49,56,57,50,43,36,29,22,15,23,30,37,44,51,58,59,52,45,38,31,39,46,53,60,61,54,47,55,62,63};
static void idct(MdecState*m,int16_t*b){
 int64_t t[64];
 /* Scale matrix arrives in coefficient-major order. Two separable passes,
  * no intermediate rounding, signed 9-bit result with saturation. */
 for(unsigned y=0;y<8;y++)for(unsigned x=0;x<8;x++){int64_t s=0;for(unsigned k=0;k<8;k++)s+=(int64_t)b[k*8+x]*m->scale[k*8+y];t[y*8+x]=s;}
 for(unsigned y=0;y<8;y++)for(unsigned x=0;x<8;x++){int64_t s=0;for(unsigned k=0;k<8;k++)s+=t[y*8+k]*m->scale[k*8+x];b[y*8+x]=(int16_t)clamp(signed9(roundshift(s,32)),-128,127);}
}
static void push(H*h,uint8_t v){MdecState*m=&h->mdec;if(m->out_count==MDEC_OUT_CAP){stop(h,"MDEC output reservoir overflow",m->out_count);return;}m->out[m->out_write]=v;m->out_write=(m->out_write+1)%MDEC_OUT_CAP;m->out_count++;}
static unsigned pop(H*h){MdecState*m=&h->mdec;if(!m->out_count)return 255;unsigned v=m->out[m->out_read];m->out_read=(m->out_read+1)%MDEC_OUT_CAP;m->out_count--;return v;}
static uint32_t popword(H*h){uint32_t v=0;for(unsigned i=0;i<4;i++)v|=pop(h)<<(i*8);return v;}
static unsigned convert(int v,int signed_out){return (uint8_t)(clamp(v,-128,127)+(signed_out?0:128));}
static void emit(H*h){MdecState*m=&h->mdec;unsigned d=depth(m);int sign=(m->command>>26)&1;
 if(d<2){for(unsigned i=0;i<64;i+=d==0?2:1){unsigned a=convert(m->coeff[0][i],sign);if(d==0)a=(a>>4)|(convert(m->coeff[0][i+1],sign)&0xf0);push(h,(uint8_t)a);}}
 else for(unsigned y=0;y<16;y++)for(unsigned x=0;x<16;x++){
  unsigned uv=(y/2)*8+x/2,b=2+(y/8)*2+x/8;int Y=m->coeff[b][(y%8)*8+x%8],Cr=m->coeff[0][uv],Cb=m->coeff[1][uv];
  unsigned r=convert(Y+roundshift(1436*Cr,10),sign),g=convert(Y+roundshift(-352*Cb-731*Cr,10),sign),bl=convert(Y+roundshift(1815*Cb,10),sign);
  if(d==2){push(h,(uint8_t)r);push(h,(uint8_t)g);push(h,(uint8_t)bl);}else{unsigned v=(r>>3)|((g>>3)<<5)|((bl>>3)<<10)|((m->command&(1u<<25))?0x8000:0);push(h,(uint8_t)v);push(h,(uint8_t)(v>>8));}
 }
 m->blocks++;m->block=0;
}
static void rle(H*h,uint16_t w){MdecState*m=&h->mdec;int16_t*b=m->coeff[m->block];uint8_t*q=m->quant[(depth(m)>=2&&m->block<2)?1:0];
 if(m->coef==64){if(w==0xfe00)return;memset(b,0,64*sizeof *b);m->coef=0;m->qscale=w>>10;b[0]=(int16_t)clamp(sign10(w)*(m->qscale?q[0]:2),-1024,1023);return;}
 unsigned pos=m->coef+(w>>10)+1;m->coef=pos;
 if(pos<64){int v=m->qscale?(sign10(w)*q[pos]*(int)m->qscale+4)/8:sign10(w)*2;b[m->qscale?zz[pos]:pos]=(int16_t)clamp(v,-1024,1023);}
 if(pos>=63){idct(m,b);m->coef=64;if(++m->block==(depth(m)<2?1:6))emit(h);}
}
static void feed(H*h,uint32_t w){MdecState*m=&h->mdec;
 if(!m->kind){m->command=w;m->kind=w>>29;m->table_pos=0;m->coef=64;m->block=0;switch(m->kind){case 1:m->remaining=w&65535;break;case 2:m->remaining=(w&1)?32:16;break;case 3:m->remaining=32;break;default:stop(h,"unsupported MDEC command",w);m->kind=0;return;}if(!m->remaining)m->kind=0;return;}
 if(m->kind==1){rle(h,(uint16_t)w);if(!h->stopped)rle(h,(uint16_t)(w>>16));}
 else if(m->kind==2){for(unsigned i=0;i<4;i++){unsigned n=m->table_pos++;m->quant[n/64][n%64]=(uint8_t)(w>>(i*8));}}
 else if(m->kind==3){m->scale[m->table_pos++]=(int16_t)w;m->scale[m->table_pos++]=(int16_t)(w>>16);}
 if(!--m->remaining){m->kind=0;m->coef=64;m->block=0;}
}
static void dma_done(H*h,unsigned ch,uint32_t words){MdecState*m=&h->mdec;uint32_t*r=m->dma[ch];r[0]=(r[0]+((r[2]&2)?-4u:4u)*words)&0xffffff;r[2]&=~0x11000000u;r[1]&=0xffff;uint32_t old=h->dicr;if(old&(1u<<(16+ch)))h->dicr|=1u<<(24+ch);if((h->dicr&0x8000u)||((h->dicr&0x800000u)&&((h->dicr>>24)&(h->dicr>>16)&127)))h->dicr|=0x80000000u;if(!(old>>31)&&(h->dicr>>31))h->irq_status|=8;}
void mdec_service(H*h){MdecState*m=&h->mdec;for(unsigned ch=0;ch<2&&!h->stopped;ch++){
 uint32_t*r=m->dma[ch],ctrl=r[2];if(!(ctrl&0x01000000u)||!(h->dpcr&(8u<<(4*ch))))continue;
 if(!(m->control&(1u<<(30-ch))))continue;
 unsigned sync=(ctrl>>9)&3;if(sync>1||((ctrl&1)!=(ch==0))){stop(h,"unsupported MDEC DMA mode",ctrl);return;}
 uint32_t n=r[1]&65535u,blocks=r[1]>>16;if(!n)n=65536;if(sync){if(!blocks)blocks=65536;uint64_t total=(uint64_t)n*blocks;if(total>RAM_SIZE/4){stop(h,"MDEC DMA count exceeds RAM",r[1]);return;}n=(uint32_t)total;}
 if(ch==1&&m->out_count/4<n)continue;
 uint32_t a=r[0]&0x1ffffc;for(unsigned i=0;i<n&&!h->stopped;i++){if(ch==0)feed(h,readmem(h,0x80000000u|a,4));else writemem(h,0x80000000u|a,popword(h),4);a=(a+((ctrl&2)?-4u:4u))&0x1ffffc;}
 if(!h->stopped){if(ch==0)m->dma_in++;else m->dma_out++;dma_done(h,ch,n);}
 }}
int mdec_read(H*h,uint32_t p,uint32_t*out){MdecState*m=&h->mdec;if(p==0x1f801820){*out=popword(h);mdec_service(h);return 1;}if(p==0x1f801824){*out=(!m->out_count?1u<<31:0)|(m->kind?1u<<29:0)|((m->control&(1u<<30))&&m->kind?1u<<28:0)|((m->control&(1u<<29))&&m->out_count?1u<<27:0)|((m->command>>2)&0x07800000u)|(((m->block+4)%6)<<16)|((m->remaining-1)&65535);return 1;}for(unsigned ch=0;ch<2;ch++){uint32_t base=0x1f801080+16*ch;if(p>=base&&p<=base+8&&!(p&3)){*out=m->dma[ch][(p-base)/4];return 1;}}return 0;}
int mdec_write(H*h,uint32_t p,uint32_t v){MdecState*m=&h->mdec;if(p==0x1f801820){feed(h,v);mdec_service(h);return 1;}if(p==0x1f801824){if(v&0x80000000u){/* Reset decoder, preserve uploaded tables and DMA register file. */m->command=m->remaining=m->kind=m->table_pos=m->block=m->qscale=0;m->coef=64;m->out_read=m->out_write=m->out_count=0;}m->control=v&0x60000000u;mdec_service(h);return 1;}for(unsigned ch=0;ch<2;ch++){uint32_t base=0x1f801080+16*ch;if(p>=base&&p<=base+8&&!(p&3)){unsigned i=(p-base)/4;m->dma[ch][i]=i==0?v&0xffffffu:v;if(i==2)mdec_service(h);return 1;}}return 0;}
int mdec_valid(const MdecState*m){
 if(m->kind>3||m->remaining>65535||m->block>=6||m->coef>64||m->qscale>63||m->table_pos>128||m->out_read>=MDEC_OUT_CAP||m->out_write>=MDEC_OUT_CAP||m->out_count>MDEC_OUT_CAP||((m->out_read+m->out_count)%MDEC_OUT_CAP)!=m->out_write)return 0;
 if(m->kind&&!m->remaining)return 0;
 if(m->kind==1&&(m->block>=(depth(m)<2?1:6)||m->table_pos))return 0;
 if(m->kind==2&&m->table_pos+4*m->remaining!=((m->command&1)?128u:64u))return 0;
 if(m->kind==3&&m->table_pos+2*m->remaining!=64)return 0;
 return 1;
}

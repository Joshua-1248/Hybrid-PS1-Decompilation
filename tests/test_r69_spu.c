/* R69: independent arithmetic and register-driven SPU regressions. */
#include "../src/audio.c"
#include <assert.h>
static H *h;
static void wr(unsigned off,unsigned v){assert(spu_write(h,0x1f801c00u+off,2,v));}
static void advance(unsigned n){h->steps+=(uint64_t)n*STEPS_PER_SAMPLE;spu_update(h);}
static void reset(void){memset(h,0,sizeof *h);audio_reset();wr(0x1aa,0xc001);}
static int16_t ram16(unsigned a){return (int16_t)(S.ram[a]|(unsigned)S.ram[a+1]<<8);}
int main(void){h=calloc(1,sizeof *h);assert(h);
 /* Exhaust the 16 selectors, using nonzero history to catch aliased predictors. */
 for(unsigned f=5;f<16;f++)for(unsigned sh=0;sh<16;sh++){
  reset(); Voice*v=&S.v[0];v->addr=0x1000;v->prev[0]=30000;v->prev[1]=-27000;S.ram[0x1000]=(uint8_t)(f*16+sh);for(unsigned j=2;j<16;j++)S.ram[0x1000+j]=0x78;decode_block(h,v);
  unsigned shift=sh>12?9:sh;for(unsigned i=0;i<28;i++)assert(v->buf[i]==(i&1?(28672>>shift):(-32768>>shift)));
 }
 puts("176 reserved ADPCM filter/shift combinations: no spurious prediction PASS");
 /* Check all 65536 input pitches for representative signed modulation inputs,
  * starting with an already decoded block to isolate the pitch arithmetic. */
 static const int factors[]={-32768,-32767,-16384,-1,0,1,16384,32767};
 for(unsigned m=0;m<sizeof factors/sizeof factors[0];m++){
  reset();Voice*v=&S.v[1];v->block_valid=1;v->phase=3;S.v[0].output=factors[m];
  for(unsigned p=0;p<65536;p++){
   v->pitch=(uint16_t)p;v->counter=0;voice_sample(h,1,2,0);
   int32_t signed_pitch=p<32768?(int32_t)p:(int32_t)p-65536;
   int64_t product=(int64_t)signed_pitch*(32768+factors[m]);
   int64_t quotient=product>=0?product/32768:-((-product+32767)/32768);
   unsigned expected=(unsigned)quotient&65535u;if(expected>16383)expected=16383;
   assert(v->counter==expected);
   v->counter=0;voice_sample(h,1,0,0);assert(v->counter==(p>16383?16383:p));
  }
 }
 puts("524288 modulated and 524288 plain pitch vectors: signed product, wrap, clamp PASS");
 for(unsigned noise=0;noise<2;noise++){
  reset();wr(0x1a6,0x200);wr(0x1a8,0x0100);for(int i=0;i<7;i++)wr(0x1a8,0x7777);wr(4,0x1000);wr(6,0x200);wr(8,15);wr(14,0x200);wr(0x194,noise);wr(0x188,1);advance(30);
  assert(S.endx&1);assert(!!S.v[0].phase==noise);assert(S.v[0].addr==0x1000);
 }
 puts("Noise ENDX does not force release; normal one-shot still stops PASS");
 /* Matrix saturates before independent CD volume; capture sees matrix output
  * even with CD mix disabled. Fractional negative terms round separately. */
 reset();wr(0x1ac,4);wr(0x180,0x3fff);wr(0x182,0x3fff);wr(0x1b0,0x4000);wr(0x1b2,0x4000);audio_cd_volume(128,128,128,128);cd_push(30000,30000);advance(1);assert(ram16(0)==32767&&ram16(0x400)==32767);assert(S.out[0]==16382&&S.out[1]==16382);
 wr(0x1aa,0xc000);audio_cd_volume(1,1,1,1);cd_push(-1,-1);advance(1);assert(ram16(2)==-2&&ram16(0x402)==-2);assert(S.out[2]==0&&S.out[3]==0);
 puts("CD matrix saturation, per-term rounding, capture before CDON PASS");
 /* Two simultaneous positive/negative voice contributions exceed s16 range.
  * Use real register writes to set gain and already-decoded sample buffers. */
 for(unsigned neg=0;neg<2;neg++){
  reset();wr(0x180,0x2000);wr(0x182,0x2000);
  for(unsigned i=0;i<2;i++){
   wr(i*16,0x3fff);wr(i*16+2,0x3fff);wr(i*16+12,0x7fff);Voice*v=&S.v[i];v->phase=3;v->block_valid=1;v->last[1]=neg?-30000:30000;v->buf[0]=v->last[1];for(unsigned j=0;j<3;j++)S.gaussian_history[i][j]=v->last[1];
  }
  advance(1);assert(S.out[0]==(neg?-16384:16383));assert(S.out[1]==S.out[0]);
 }
 puts("Over-range positive/negative voice sums saturate before master gain PASS");
 free(h);return 0;}

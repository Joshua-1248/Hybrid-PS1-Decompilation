/* Hardware coefficient addressing, arithmetic, block boundary and snapshot. */
#include "../src/audio.c"
#include <assert.h>
static H *h;
static void wr(unsigned off,unsigned v){assert(spu_write(h,0x1f801c00u+off,2,v));}
static void advance(unsigned n){h->steps+=(uint64_t)n*STEPS_PER_SAMPLE;spu_update(h);}
static int32_t floor_div(int64_t n,int d){return n>=0?n/d:-((-n+d-1)/d);}
static int32_t oracle(const int16_t *all,unsigned idx,unsigned phase){
 int64_t sum=0;
 sum+=floor_div((int64_t)all[idx]*spu_gaussian_table[255-phase],16384);
 sum+=floor_div((int64_t)all[idx+1]*spu_gaussian_table[511-phase],16384);
 sum+=floor_div((int64_t)all[idx+2]*spu_gaussian_table[256+phase],16384);
 sum+=floor_div((int64_t)all[idx+3]*spu_gaussian_table[phase],16384);
 return floor_div(sum,2);
}
int main(void){h=calloc(1,sizeof *h);assert(h);
 assert(spu_gaussian_table[0]==-1&&spu_gaussian_table[511]==0x59b3&&spu_gaussian_table[255]==0x12c7);
 uint32_t rng=0x729b64u; unsigned n=0;
 for(unsigned run=0;run<64;run++){
  int16_t all[31];for(unsigned i=0;i<31;i++){rng=rng*1664525u+1013904223u;all[i]=run==0?-32768:run==1?32767:(int16_t)(rng>>16);}
  for(unsigned idx=0;idx<28;idx++)for(unsigned f=0;f<256;f++){
   int32_t expected=oracle(all,idx,f);assert(spu_gaussian_sample(all,all+3,(idx<<12)|(f<<4))==expected);
   assert(spu_gaussian_sample(all,all+3,(idx<<12)|(f<<4)|15)==expected);n+=2;
  }
 }
 printf("%u interpolation vectors, all phases and sample positions, signed floor rounding PASS\n",n);
 audio_reset();wr(0x1aa,0xc010);wr(0,0x3fff);wr(2,0x3fff);wr(0x180,0x3fff);wr(0x182,0x3fff);wr(0x1a6,0x200);wr(0x1a8,0x0000);for(unsigned i=0;i<7;i++)wr(0x1a8,0x7654);wr(0x1a8,0x0300);for(unsigned i=0;i<7;i++)wr(0x1a8,0x1234);
 wr(4,0x1000);wr(6,0x200);wr(8,15);wr(14,0x200);wr(0x188,1);advance(2);assert(!S.gaussian_history[0][0]&&!S.gaussian_history[0][1]&&!S.gaussian_history[0][2]);advance(28);
 assert(!S.v[0].block_valid&&S.v[0].addr==0x1010);assert(!memcmp(S.gaussian_history[0],S.v[0].buf+25,6));
 int16_t prior[3];memcpy(prior,S.gaussian_history[0],6);advance(1);assert(!memcmp(prior,S.gaussian_history[0],6));puts("ADPCM boundary preserves ordered last three samples PASS");
 QS q={.ok=1};assert(qs_audio(&q,h));uint64_t step=h->steps;advance(41);int16_t expected[82];memcpy(expected,S.out+31*2,sizeof expected);assert(expected[0]||expected[2]);int16_t history[3];memcpy(history,S.gaussian_history[0],6);q.mode=1;q.pos=0;assert(qs_audio(&q,h));q.mode=2;q.pos=0;assert(qs_audio(&q,h));h->steps=step;advance(41);assert(!memcmp(expected,S.out+31*2,sizeof expected));assert(!memcmp(history,S.gaussian_history[0],6));free(q.data);puts("Mid-voice Gaussian snapshot and sample replay PASS");
 wr(0x188,1);advance(2);assert(!S.gaussian_history[0][0]&&!S.gaussian_history[0][1]&&!S.gaussian_history[0][2]);puts("Key-on discards old interpolation history PASS");
 assert(offsetof(struct AudioState,gaussian_history)==885440);assert(offsetof(struct AudioState,melee_pending_size)==885584);
 S.v[0].last[1]=1234;S.gain[0].level=4567;S.gain[0].clock=123;S.gain[0].active=1;
 q=(QS){.ok=1};assert(qs_field(&q,&S,offsetof(struct AudioState,gaussian_history)));q.mode=1;q.pos=0;assert(qs_audio(&q,h));q.mode=2;q.pos=0;assert(qs_audio(&q,h));assert(S.gain[0].level==4567&&S.gain[0].clock==123&&S.gain[0].active==1);for(unsigned i=0;i<3;i++)assert(S.gaussian_history[0][i]==1234);free(q.data);puts("R70 audio-section migration preserves gain, initializes missing history PASS");
 S.gaussian_history[0][0]=123;S.gaussian_history[0][1]=456;S.gaussian_history[0][2]=789;
 q=(QS){.ok=1};assert(qs_field(&q,&S,offsetof(struct AudioState,melee_pending_size)));q.mode=2;q.pos=0;assert(qs_audio(&q,h));assert(S.gaussian_history[0][0]==123&&S.gaussian_history[0][1]==456&&S.gaussian_history[0][2]==789&&!S.melee_active_size&&!S.melee_pending_size);free(q.data);puts("R71/R72 audio-section migration preserves all Gaussian history PASS");
 free(h);return 0;}

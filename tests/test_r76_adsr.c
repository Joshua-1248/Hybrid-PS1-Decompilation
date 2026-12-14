/* R76: fractional ADSR timing, sample ordering, register-driven state and legacy migration. */
#include "../src/audio.c"
#include <assert.h>
static H*h;
static void wr(unsigned off,unsigned v){assert(spu_write(h,0x1f801c00u+off,2,v));}
static void advance(unsigned n){h->steps+=(uint64_t)n*STEPS_PER_SAMPLE;spu_update(h);}
static void reset(void){memset(h,0,sizeof *h);audio_reset();wr(0x1aa,0xc000);}
static int32_t divfloor(int64_t n,int d){return n>=0?n/d:-((-n+d-1)/d);}
/* Independent arithmetic oracle, using division and explicit rate periods. */
static int32_t oracle(int32_t level,uint16_t *clock,SpuAdsr a){
 unsigned shift=a.rate/4;unsigned inc=shift<=11?32768:32768/(1u<<(shift-11));
 if(!inc&&(a.rate&a.mask)!=a.mask)inc=1;
 int32_t step=a.down?-(8-(int)(a.rate%4)):7-(int)(a.rate%4);
 if(shift<11)step*=1u<<(11-shift);
 if(a.exponential&&a.down)step=divfloor((int64_t)step*level,32768);
 if(a.exponential&&!a.down&&level>=24576){if(a.rate<40)step=divfloor(step,4);else if(a.rate<44){step=divfloor(step,2);inc/=2;}else inc/=4;}
 unsigned elapsed=*clock+inc;if(elapsed<32768){*clock=elapsed;return level;}*clock=0;
 int32_t result=level+step;if(result>32767)result=32767;if(result<(a.down?0:-32768))result=a.down?0:-32768;return result;
}
int main(void){h=calloc(1,sizeof *h);assert(h);unsigned count=0;
 static const int levels[]={-32768,-16384,-1,0,1,2048,24575,24576,24577,32766,32767};
 static const unsigned clocks[]={0,1,8191,8192,16383,16384,32766,32767};
 for(unsigned rate=0;rate<128;rate++)for(unsigned exp=0;exp<2;exp++)for(unsigned down=0;down<2;down++)for(unsigned mask=124;mask<=127;mask+=3)for(unsigned l=0;l<sizeof levels/sizeof *levels;l++)for(unsigned c=0;c<sizeof clocks/sizeof *clocks;c++){
  SpuAdsr a={rate,mask,down,exp,0};uint16_t x=clocks[c],y=x;int32_t expected=oracle(levels[l],&y,a);assert(spu_adsr_step(levels[l],&x,a)==expected&&x==y);count++;
 }
 printf("%u ADSR arithmetic cases, fractional clocks, exponential threshold and signed levels PASS\n",count);
 /* Every encoded ADSR pair field, including sustain direction and rates. */
 for(unsigned a=0;a<65536;a++){
  SpuAdsr attack=spu_adsr_params(1,a,0),decay=spu_adsr_params(2,a,0),sustain=spu_adsr_params(3,0,a),release=spu_adsr_params(4,0,a);
  assert(attack.rate==(a/256)%128&&attack.exponential==(int)(a/32768)&&attack.mask==127&&!attack.down);
  assert(decay.rate==(a/16)%16*4&&decay.target==(int)((a%16==15)?32767:(a%16+1)*2048)&&decay.down&&decay.exponential);
  assert(sustain.rate==(a/64)%128&&sustain.down==(int)((a/16384)%2)&&sustain.exponential==(int)(a/32768));
  assert(release.rate==a%32*4&&release.down&&release.exponential==(int)((a/32)%2)&&release.mask==124);
 }
 puts("262144 ADSR register field cases PASS");
 reset();Voice*v=&S.v[0];v->phase=1;v->adsr1=15;v->block_valid=1;for(unsigned i=0;i<3;i++)S.gaussian_history[0][i]=20000;v->buf[0]=20000;
 assert(voice_sample(h,0,0,0)==0&&v->env==14336);int32_t expected=(spu_gaussian_sample(S.gaussian_history[0],v->buf,0)*14336)>>15;assert(voice_sample(h,0,0,0)==expected&&v->env==28672);assert(voice_sample(h,0,0,0)>0&&v->env==32767&&v->phase==2);env_tick(v);assert(v->phase==3&&v->env<32767);puts("Current level used for output before attack tick; native phase transitions PASS");
 v->phase=4;v->adsr2=0;v->env=v->adsr_vol_reg=1000;assert(voice_sample(h,0,0,0)>0&&!v->phase&&!v->env);assert(!voice_sample(h,0,0,0));puts("Final release sample remains audible before voice stops PASS");
 reset();v=&S.v[0];v->phase=3;wr(10,127u<<6);wr(12,20000);advance(4000);assert(v->env==20000&&!S.adsr_clock[0]);wr(10,31);key_off(1);advance(4000);assert(v->phase==4&&v->env==20000&&!S.adsr_clock[0]);puts("All-ones sustain and release rate hold PASS");
 reset();v=&S.v[0];v->phase=1;wr(8,48<<8);advance(1);assert(S.adsr_clock[0]==16384&&!v->env);wr(8,48<<8);assert(!S.adsr_clock[0]);advance(1);assert(!v->env&&S.adsr_clock[0]==16384);advance(1);assert(v->env==7&&!S.adsr_clock[0]);puts("Active ADSR register write resets rate clock PASS");
 reset();v=&S.v[0];v->phase=3;wr(10,48<<6);wr(12,0xfffe);assert(v->env==-2);advance(1);assert(v->env==-2&&S.adsr_clock[0]==16384);QS q={.ok=1};assert(qs_audio(&q,h));uint64_t step=h->steps;advance(3);int32_t end=v->env;uint16_t c=S.adsr_clock[0];q.mode=1;q.pos=0;assert(qs_audio(&q,h));q.mode=2;q.pos=0;assert(qs_audio(&q,h));h->steps=step;advance(3);assert(v->env==end&&S.adsr_clock[0]==c);free(q.data);puts("Signed direct ADSR write and fractional-clock snapshot replay PASS");
 reset();v=&S.v[0];v->phase=3;v->env=v->adsr_vol_reg=1000;v->env_wait=123;S.adsr_clock[0]=1234;q=(QS){.ok=1};assert(offsetof(struct AudioState,adsr_clock)==901992);assert(qs_field(&q,&S,offsetof(struct AudioState,adsr_clock)));q.mode=2;q.pos=0;assert(qs_audio(&q,h));assert(v->phase==3&&v->env==1000&&!v->env_wait&&!S.adsr_clock[0]);free(q.data);S.adsr_clock[0]=32768;q=(QS){.ok=1};assert(qs_audio(&q,h));q.mode=1;q.pos=0;assert(!qs_audio(&q,h));free(q.data);audio_reset();S.melee_base=SPU_RAM;q=(QS){.ok=1};assert(qs_audio(&q,h));q.mode=1;q.pos=0;assert(!qs_audio(&q,h));free(q.data);puts("R75 section migration, malformed clock and melee-base rejection PASS");free(h);return 0;}

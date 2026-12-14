/* Test the actual face-table reader and original NCLIP branch using projected
 * vertices from the original RTPT loop, then execute the dispatch boundary. */
#define R87_CULL_FIXTURE
#include "test_r87_model_near.c"
static uint32_t rng_state=0x87c011u;
static uint32_t rng(void){rng_state=1664525u*rng_state+1013904223u;return rng_state;}
static int64_t det(const int xyz[6][3]){
 const int *a=xyz[0],*b=xyz[1],*c=xyz[2];
 return (int64_t)a[0]*(b[1]*c[2]-b[2]*c[1])+(int64_t)a[1]*(b[2]*c[0]-b[0]*c[2])+(int64_t)a[2]*(b[0]*c[1]-b[1]*c[0]);
}
static int run_case(int micro,int fix,const int xyz[6][3],int mode,int *retail_cull){
 prepare(fix,micro);project_points(micro,xyz);h->at=0;uint32_t record=0x80163000;
 for(unsigned i=0;i<8;i++)w(record+4*i,0);
 w(record,0x03020100u);writemem(h,record+0x1b,mode==4?0:1,1);writemem(h,record+0x13,1,1);
 w(sp+24,7);h->r[3]=0;h->r[30]=record;h->r[19]=0x80164000;h->r[22]=0;h->pc=0x8002a690;h->limit=h->steps+100000;h->ldreg=0;
 block(micro);assert(h->pc==(mode==4?0x8002a72c:0x8002a71c));
 if(mode==4)return 1;
 int32_t area=(int32_t)h->gte_data[24];*retail_cull=area<=0;
 if(mode==1){h->at=0;w(scratch,readmem(h,scratch,4));}
 if(mode==2)h->vblanks+=4;
 if(mode==3){h->at=0;w(record,0x03020001u);}
 if(mode==5){h->at=0;w(scratch+12,readmem(h,scratch+12,4));}
 uint32_t before[32],ctrl[32];memcpy(before,h->gte_data,sizeof before);memcpy(ctrl,h->gte_ctrl,sizeof ctrl);uint64_t steps=h->steps;
 h->yield_at=steps+4;execute(h,0);h->yield_at=0;
 assert(!h->stopped&&h->steps==steps+4&&!h->ldreg&&h->r[2]==(uint32_t)area);
 assert(!memcmp(before,h->gte_data,sizeof before)&&!memcmp(ctrl,h->gte_ctrl,sizeof ctrl));
 assert(h->pc==0x8002a72c||h->pc==0x8002b2e8);return h->pc==0x8002a72c;
}
int main(void){h=calloc(1,sizeof*h);out=malloc(640*480*4);assert(h&&out);unsigned recovered=0,kept=0,back=0,ordinary=0,safety=0;int example[6][3]={{0}};
 for(int micro=0;micro<2;micro++)for(unsigned i=0;i<1024;i++){
  int xyz[6][3];for(int j=0;j<6;j++){xyz[j][0]=(int)(rng()%241)-120;xyz[j][1]=(int)(rng()%161)-80;xyz[j][2]=512;}
  if(i%4!=0)xyz[0][2]=-64;if(i%4==2)xyz[1][2]=-64;if(i%4==3)xyz[2][2]=-64;
  int c0=0,c1=0;int baseline=run_case(micro,0,xyz,0,&c0),actual=run_case(micro,1,xyz,0,&c1);assert(c0==c1&&baseline==!c0);
  int special=i%4!=0,front=1;int64_t d=det(xyz);int expected=baseline||(special&&front&&d>0);
#ifndef BASELINE
  if(actual!=expected){fprintf(stderr,"FAIL micro=%d i=%u baseline=%d actual=%d expected=%d area=%d det=%lld pc=%08x at=%08x r4=%x r2=%x r11=%x\n",micro,i,baseline,actual,expected,(int32_t)h->gte_data[24],(long long)d,h->pc,h->at,h->r[4],h->r[2],h->r[11]);for(int k=0;k<3;k++){uint32_t raw=readmem(h,scratch+4*k,4);PCVertex v=pc_vertex_read(h,scratch+4*k,raw);fprintf(stderr," %d %d %d raw=%x gte=%x tag=%g x=%g y=%g\n",xyz[k][0],xyz[k][1],xyz[k][2],raw,h->gte_data[12+k],v.invz,v.x,v.y);}abort();}
#else
  assert(actual==baseline);
#endif
  if(c0&&expected){recovered++;memcpy(example,xyz,sizeof example);}else if(c0&&d<=0)back++;else if(!special)ordinary++;else kept++;
 }
 assert(recovered>0&&back>0&&ordinary>0);printf("2048 original NCLIP branches: %u recoverable false rejections, %u true back-facing rejections, %u other ordinary, %u remaining\n",recovered,back,ordinary,kept);
 for(int micro=0;micro<2;micro++)for(int mode=1;mode<=5;mode++){
  int c=0,result=run_case(micro,1,example,mode,&c);if(mode!=4)assert(c&&!result);else assert(result);safety++;
 }
 printf("%u overwritten/expired/wrong-face/double-sided safety cases PASS\n",safety);gpu_window_release(h);gpu_color_release(h);free(out);free(h);return 0;}

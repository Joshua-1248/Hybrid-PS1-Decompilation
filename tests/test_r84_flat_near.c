#define main r78_fixture_main
#include "test_r78_cracks.c"
#undef main
#include "geometry_projection.h"
/* Use the original subdividing F4 emitter's leaf (level 2). Its black
 * polygons are visible against a prepainted white background. */
static void flat_case(int fix,int micro,int pattern,int lose,unsigned *n,unsigned *hi){
 setup(PC_TRUE_COLOR|PC_WINDOW_3D|(fix?PC_GEOMETRY_CRACK_FIX:0)|(micro?PC_MICRO_OPT:0),0);
 g0(0xe4000000|(239u<<10)|319u);g0(0x60ffffff);g0(0);g0(xy(320,240));
 const uint32_t p=0x80160020,ot=0x80161000,v=0x80162000;
 w(0x8009e888,p);w(0x8009e78c,ot);w(ot+128,0x00ffffff);
 const int xx[]={-80,80,-80,80},yy[]={-40,-40,40,40};
 const int dz[][4]={{-64,512,-64,512},{512,512,512,-64},{-64,-64,-64,512},{512,512,512,512},{-64,-64,-64,-64},{512,-64,512,-64}};
 for(int i=0;i<4;i++){w(v+8*i,xy(xx[i],yy[i]));w(v+8*i+4,(uint16_t)dz[pattern][i]);}
 memset(h->gte_data,0,sizeof h->gte_data);memset(h->gte_ctrl,0,sizeof h->gte_ctrl);memset(h->pc_sxy,0,sizeof h->pc_sxy);
 gte_write(h,0,1,0x1000);gte_write(h,2,1,0x1000);gte_write(h,4,1,0x1000);gte_write(h,24,1,160u<<16);gte_write(h,25,1,120u<<16);gte_write(h,26,1,256);
 h->pc=0x8003213c;h->r[4]=v;h->r[5]=2;h->r[29]=0x801ff000;h->r[31]=RETURN_PC;h->limit=h->steps+100000;h->ldreg=0;execute(h,0);
 assert(!h->stopped&&h->pc==RETURN_PC);h->at=0;
 assert(readmem(h,0x8009e888,4)==p+24&&readmem(h,p,4)==0x05ffffff&&readmem(h,p+4,4)==0x28000000&&readmem(h,ot+128,4)==(p&0xffffff));
 PCVertex tag=pc_vertex_read(h,p,0x05ffffff);int crossing=pattern<3||pattern==5;int eligible=crossing||pattern==4;
#ifndef BASELINE
 assert((tag.invz==PC_GEOMETRY_NEAR_LINK)==(fix&&eligible));
 if(fix&&eligible)for(int i=0;i<4;i++)assert(readmem(h,p+8+i*4,4)==0);
#endif
 if(lose==1)w(p+8,readmem(h,p+8,4));
 if(lose==2)w(p,readmem(h,p,4));
 if(lose==3)pc_options&=~PC_GEOMETRY_CRACK_FIX;
 w(0x1f8010f0,0x800);g1(0x04000002);w(0x1f8010a0,p);w(0x1f8010a8,0x01000401);
 *n=0;for(int y=0;y<240;y++)for(int x=0;x<320;x++)*n+=h->vram[y*1024+x]==0;
 assert(gpu_window_frame(h,out,&width,&height)&&width==640&&height==480);*hi=0;for(int i=0;i<width*height;i++)*hi+=(out[i]&0xffffff)==0;
 printf("fix=%d micro=%d pattern=%d lose=%d near=%d native_black=%u high_black=%u\n",fix,micro,pattern,lose,tag.invz==PC_GEOMETRY_NEAR_LINK,*n,*hi);fflush(stdout);
#ifndef BASELINE
 if(fix&&eligible){if(lose||pattern==4){assert(!*n&&!*hi);}else{assert(*n>0&&*hi>0);if(pattern==0){assert(*n>8000&&*n<11000&&*hi>32000&&*hi<44000);assert(h->vram[120*1024+130]==0&&h->vram[120*1024+80]!=0&&h->vram[120*1024+220]!=0);}}}
#else
 (void)eligible;
#endif
}
int main(void){h=calloc(1,sizeof*h);out=malloc(640*480*4);assert(h&&out);unsigned cases=0;
 for(int micro=0;micro<2;micro++)for(int fix=0;fix<2;fix++)for(int pattern=0;pattern<6;pattern++){unsigned n,hi;flat_case(fix,micro,pattern,0,&n,&hi);cases++;}
 for(int micro=0;micro<2;micro++)for(int lose=1;lose<=3;lose++){unsigned n,hi;flat_case(1,micro,0,lose,&n,&hi);cases++;}
 printf("%u original flat room leaf cases complete\n",cases);gpu_window_release(h);gpu_color_release(h);free(out);free(h);return 0;}

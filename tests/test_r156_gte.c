/* R156 versus exact retained R155 host GTE: full registers, all FIFOs,
 * metadata, overflow flags, guest cycle counts and warmed timing. */
#define _POSIX_C_SOURCE 200809L
#include "runtime.h"
#include "pc_options.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <inttypes.h>
void r155_gte_cmd(H*,uint32_t);
static uint32_t rng=0x151121;
static uint32_t random32(void){rng=rng*1664525u+1013904223u;return rng;}
static uint64_t now(void){struct timespec ts;clock_gettime(CLOCK_MONOTONIC,&ts);return (uint64_t)ts.tv_sec*1000000000+ts.tv_nsec;}
static void equal(H*a,H*b){
 assert(!memcmp(a->gte_data,b->gte_data,sizeof a->gte_data));assert(!memcmp(a->gte_ctrl,b->gte_ctrl,sizeof a->gte_ctrl));
 assert(a->steps==b->steps&&a->gte_cmds==b->gte_cmds&&a->stopped==b->stopped);
 for(int j=0;j<3;j++){PCVertex x=a->pc_sxy[j],y=b->pc_sxy[j];assert(x.word==y.word&&x.x==y.x&&x.y==y.y&&x.invz==y.invz);}
}
static void copy(H*a,H*b){memcpy(b->gte_data,a->gte_data,sizeof a->gte_data);memcpy(b->gte_ctrl,a->gte_ctrl,sizeof a->gte_ctrl);memcpy(b->pc_sxy,a->pc_sxy,sizeof a->pc_sxy);b->steps=a->steps;b->gte_cmds=a->gte_cmds;b->at=a->at;b->r[11]=a->r[11];b->boot_phase=a->boot_phase;b->irq_active=a->irq_active;}
static void setup(H*h,int kind,int route){
 for(unsigned j=0;j<32;j++){gte_write(h,j,1,random32());gte_write(h,j,0,random32());}
 if(kind!=0){
  for(int j=0;j<8;j++)gte_write(h,j,1,0);
  gte_write(h,0,1,4096);gte_write(h,2,1,4096);gte_write(h,4,1,4096);
  gte_write(h,24,1,160*65536);gte_write(h,25,1,120*65536);gte_write(h,26,1,1+random32()%1024);
  gte_write(h,7,1,kind==1?1024:kind==2?0:65535);
  for(int j=0;j<3;j++){gte_write(h,2*j,0,(random32()&0x1ffu)|((random32()&0x1ffu)<<16));gte_write(h,2*j+1,0,random32()%2048-1024);}
 }
 h->at=route==1?0x8002a54c:0x8002bbd4;h->r[11]=route==1?0x1f800020:0;
 h->boot_phase=route==2;h->irq_active=route==3;
 for(int j=0;j<3;j++)h->pc_sxy[j]=(PCVertex){j+.125,j+.25,j+.5,random32()};
}
static void duplicate_vertices(H*h,int mode){
 if(mode==1||mode==4){h->gte_data[2]=h->gte_data[0];h->gte_data[3]=h->gte_data[1];}
 if(mode==2||mode==4){h->gte_data[4]=h->gte_data[0];h->gte_data[5]=h->gte_data[1];}
 if(mode==3){h->gte_data[4]=h->gte_data[2];h->gte_data[5]=h->gte_data[3];}
}
static const uint32_t ops[]={0x01,0x30,0x12,0x13,0x16,0x1b,0x3f,0x1e,0x20,0x14,0x1c,0x06,0x0c,0x10,0x11,0x28,0x29,0x2a,0x2d,0x2e,0x3d,0x3e};
static const int32_t limits[]={INT32_MIN,INT32_MIN+1,-2146697217,-2146697216,-2146697215,-2146697214,-1,0,1,2146697214,2146697215,2146697216,2146697217,INT32_MAX-1,INT32_MAX};
static uint64_t bench(H*h,void(*f)(H*,uint32_t),uint32_t cmd,int varied){uint64_t start=now();for(unsigned i=0;i<500000;i++){if(varied)h->gte_ctrl[7]=400+(i*7919u)%32000;f(h,cmd);}return now()-start;}
static uint64_t median(uint64_t*t){for(int i=0;i<5;i++)for(int j=i+1;j<5;j++)if(t[j]<t[i]){uint64_t x=t[i];t[i]=t[j];t[j]=x;}return t[2];}
int main(void){H*a=calloc(1,sizeof*a),*b=calloc(1,sizeof*b);assert(a&&b);unsigned total=0,depths=0;
 for(unsigned op=0;op<sizeof ops/sizeof *ops;op++)for(int mode=0;mode<5;mode++)for(unsigned i=0;i<8192;i++){
  pc_true_3d=(i>>3)&1;pc_options=(i&1?PC_NO_AFFINE:0)|(i&2?PC_NO_WARP:0)|(i&4?PC_GEOMETRY_CRACK_FIX:0)|(i&16?PC_WINDOW_3D:0);setup(a,(i>>8)&3,(i>>7)&3);
  if(i&256)for(int j=0;j<3;j++)for(int k=0;k<3;k++)a->gte_ctrl[5+j+8*k]=(uint32_t)limits[(i+j+k*3)% (sizeof limits/sizeof *limits)];
  if(i&512){for(int k=0;k<3;k++)for(int j=0;j<5;j++)a->gte_ctrl[k*8+j]=(i&1024)?0x80008000u:0x7fff7fffu;for(int j=0;j<3;j++){a->gte_data[2*j]=(i&2048)?0x80008000u:0x7fff7fffu;a->gte_data[2*j+1]=(i&4096)?0xffff8000u:0x7fffu;}}
  duplicate_vertices(a,mode);copy(a,b);uint32_t cmd=ops[op]|(i&32?0x80000:0)|(i&64?0x400:0)|(((i>>9)&63)<<13);r155_gte_cmd(a,cmd);gte_cmd(b,cmd);equal(a,b);total++;
 }
 pc_true_3d=0;pc_options=0;a->at=0;a->boot_phase=a->irq_active=0;memset(a->gte_ctrl,0,sizeof a->gte_ctrl);memset(a->gte_data,0,sizeof a->gte_data);a->gte_ctrl[0]=a->gte_ctrl[2]=a->gte_ctrl[4]=4096;a->gte_ctrl[27]=1;
 for(uint32_t d=0;d<=65535;d++){uint32_t focal[]={0,1,d/2,d,d?2*d-1:0,2*d,65535,random32()&65535};for(unsigned k=0;k<sizeof focal/sizeof *focal;k++){a->gte_ctrl[7]=d;a->gte_ctrl[26]=(uint16_t)focal[k];copy(a,b);r155_gte_cmd(a,0x80001);gte_cmd(b,0x80001);equal(a,b);depths++;}}
 printf("PASS %u mixed GTE exact state comparisons, %u depth/focal boundary comparisons\n",total,depths);fflush(stdout);
 for(int kind=0;kind<6;kind++){
  const uint32_t cmds[]={0x80030,0x80030,0x80030,0x80012,0x80416,0x80416};const char*names[]={"RTPT distinct","RTPT all duplicate","RTPT distinct varied depth","MVMVA","NCDT distinct","NCDT all duplicate"};
  setup(a,1,0);pc_options=PC_NO_WARP|PC_NO_AFFINE;pc_true_3d=1;a->gte_ctrl[7]=1200;a->gte_ctrl[26]=256;for(int j=0;j<3;j++){a->gte_data[2*j]=(uint32_t)((j*7)<<16)|(j*10);a->gte_data[2*j+1]=j*20;}if(kind==1||kind==5)duplicate_vertices(a,4);copy(a,b);r155_gte_cmd(a,cmds[kind]);gte_cmd(b,cmds[kind]);equal(a,b);
  uint64_t old[5],new[5];for(int i=0;i<5;i++){if(i&1){new[i]=bench(b,gte_cmd,cmds[kind],kind==2);old[i]=bench(a,r155_gte_cmd,cmds[kind],kind==2);}else{old[i]=bench(a,r155_gte_cmd,cmds[kind],kind==2);new[i]=bench(b,gte_cmd,cmds[kind],kind==2);}equal(a,b);}
  printf("%s 500000 commands median old=%.3f ms new=%.3f ms\n",names[kind],median(old)/1e6,median(new)/1e6);fflush(stdout);
 }free(a);free(b);return 0;}

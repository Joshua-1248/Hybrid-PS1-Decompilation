/* Exact prior host GTE versus command-local projection reuse. Compare all
 * registers, both FIFOs, metadata, flag overflow and cycle counts. */
#define _POSIX_C_SOURCE 200809L
#include "runtime.h"
#include "pc_options.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <inttypes.h>
void r150_gte_cmd(H*,uint32_t);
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
int main(void){H*a=calloc(1,sizeof*a),*b=calloc(1,sizeof*b);assert(a&&b);unsigned total=0,repeat=0;uint64_t orig=0,opt=0;
 for(int kind=0;kind<4;kind++)for(int duplicate=0;duplicate<4;duplicate++)for(unsigned i=0;i<8192;i++){
  pc_true_3d=(i>>3)&1;pc_options=(i&1?PC_NO_AFFINE:0)|(i&2?PC_NO_WARP:0)|(i&4?PC_GEOMETRY_CRACK_FIX:0)|(i&16?PC_WINDOW_3D:0);
  setup(a,kind,(i>>7)&3);
  if(duplicate==1||duplicate==3){a->gte_data[4]=a->gte_data[0];a->gte_data[5]=a->gte_data[1];}
  if(duplicate==2||duplicate==3){a->gte_data[2]=a->gte_data[4];a->gte_data[3]=a->gte_data[5];}
  copy(a,b);uint32_t cmd=0x30|(i&32?0x80000:0)|(i&64?0x400:0);
  uint64_t t=now();r150_gte_cmd(a,cmd);uint64_t u=now();gte_cmd(b,cmd);uint64_t v=now();equal(a,b);
  if(duplicate){orig+=u-t;opt+=v-u;repeat++;}total++;
 }
 printf("PASS %u RTPT exact state comparisons, including %u duplicate cases; duplicate sampled original=%"PRIu64" ns optimized=%"PRIu64" ns (clock overhead included)\n",total,repeat,orig,opt);free(a);free(b);return 0;
}

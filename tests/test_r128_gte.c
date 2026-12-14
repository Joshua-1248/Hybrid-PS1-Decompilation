#define _POSIX_C_SOURCE 200809L
#include "runtime.h"
#include "pc_options.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <inttypes.h>
void r127_gte_cmd(H *,uint32_t);
void r127_gte_write(H *,unsigned,int,uint32_t);
uint32_t r127_gte_read(H *,unsigned,int);
static uint32_t seed=0x12701u;
static uint32_t rand32(void){seed=seed*1664525u+1013904223u;return seed;}
static uint64_t now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return (uint64_t)t.tv_sec*1000000000+t.tv_nsec;}
static void eq(H*a,H*b){assert(!memcmp(a->gte_data,b->gte_data,sizeof a->gte_data));assert(!memcmp(a->gte_ctrl,b->gte_ctrl,sizeof a->gte_ctrl));assert(a->steps==b->steps&&a->gte_cmds==b->gte_cmds&&a->stopped==b->stopped);for(int j=0;j<3;j++){assert(a->pc_sxy[j].word==b->pc_sxy[j].word&&a->pc_sxy[j].x==b->pc_sxy[j].x&&a->pc_sxy[j].y==b->pc_sxy[j].y&&a->pc_sxy[j].invz==b->pc_sxy[j].invz);} }
static void copy_state(H *a,H *b){memcpy(b->gte_data,a->gte_data,sizeof a->gte_data);memcpy(b->gte_ctrl,a->gte_ctrl,sizeof a->gte_ctrl);memcpy(b->pc_sxy,a->pc_sxy,sizeof a->pc_sxy);b->steps=a->steps;b->gte_cmds=a->gte_cmds;}
static void init(H*a){for(unsigned j=0;j<32;j++){gte_write(a,j,1,rand32());gte_write(a,j,0,rand32());}a->steps=a->gte_cmds=0;}
static void identity(H*a,unsigned z,unsigned focal){memset(a->gte_data,0,sizeof a->gte_data);memset(a->gte_ctrl,0,sizeof a->gte_ctrl);memset(a->pc_sxy,0,sizeof a->pc_sxy);gte_write(a,0,1,4096);gte_write(a,2,1,4096);gte_write(a,4,1,4096);gte_write(a,7,1,z);gte_write(a,26,1,focal);gte_write(a,0,0,0x001e0014);gte_write(a,27,1,1);a->steps=a->gte_cmds=0;}
int main(void){H*a=calloc(1,sizeof *a),*b=calloc(1,sizeof *b);assert(a&&b);unsigned total=0;uint64_t ta=0,tb=0;
 const unsigned ops[]={1,6,0xc,0x10,0x11,0x12,0x13,0x14,0x16,0x1b,0x1c,0x1e,0x20,0x28,0x29,0x2a,0x2d,0x2e,0x30,0x3d,0x3e,0x3f};
 for(unsigned op=0;op<22;op++)for(unsigned i=0;i<2048;i++){
 pc_options=(i&1?PC_NO_AFFINE:0)|(i&2?PC_NO_WARP:0)|(i&4?PC_GEOMETRY_CRACK_FIX:0);
 init(a);copy_state(a,b);uint32_t cmd=ops[op]|((i&8)?1u<<19:0)|((i&16)?1u<<10:0)|((i>>5&3)<<17)|((i>>7&3)<<15)|((i>>9&3)<<13);
 uint64_t t=now();r127_gte_cmd(a,cmd);ta+=now()-t;t=now();gte_cmd(b,cmd);tb+=now()-t;eq(a,b);total++;}
 printf("%u randomized GTE command comparisons, original_ns=%"PRIu64" native_ns=%"PRIu64"\n",total,ta,tb);
 pc_options=PC_NO_AFFINE|PC_NO_WARP|PC_GEOMETRY_CRACK_FIX;
 for(unsigned z=0;z<65536;z++)for(unsigned j=0;j<4;j++){unsigned focal=j==0?0:j==1?z:j==2?(2*z-1)&65535:(2*z)&65535;identity(a,z,focal);copy_state(a,b);r127_gte_cmd(a,0x80001);gte_cmd(b,0x80001);eq(a,b);total++;}
 printf("262144 depth/focal comparisons across every native 16-bit depth PASS\n");
 for(unsigned i=0;i<65536;i++){uint32_t v=i<64?(i<32?1u<<i:~(1u<<(i-32))):rand32();r127_gte_write(a,30,0,v);gte_write(b,30,0,v);eq(a,b);total++;}r127_gte_write(a,30,0,0);gte_write(b,30,0,0);eq(a,b);total++;r127_gte_write(a,30,0,UINT32_MAX);gte_write(b,30,0,UINT32_MAX);eq(a,b);total++;
 printf("65538 LZCS/LZCR comparisons PASS; %u total comparisons PASS\n",total);
 /* Exercise the model-only near-plane metadata branch at its real PC,
  * including zero/negative depth and all eight visual correction masks. */
 unsigned near_count=0,near_tags=0;
 a->at=b->at=0x8002a54cu;a->r[11]=b->r[11]=0x1f800020u;
 for(unsigned i=0;i<8192;i++){
  pc_options=(i&1?PC_NO_AFFINE:0)|(i&2?PC_NO_WARP:0)|(i&4?PC_GEOMETRY_CRACK_FIX:0);
  unsigned focal=1+(rand32()&1023);int depth=(int)(rand32()%2048)-1024;
  identity(a,(uint32_t)depth,focal);
  for(unsigned j=0;j<3;j++){gte_write(a,2*j,0,rand32());gte_write(a,2*j+1,0,(uint16_t)(int16_t)(rand32()%257-128));}
  copy_state(a,b);uint32_t cmd=0x80000u|((i&8)?0x30u:1u);r127_gte_cmd(a,cmd);gte_cmd(b,cmd);eq(a,b);near_count++;
  if(b->pc_sxy[2].invz<0)near_tags++;
 }
 assert(near_tags);printf("%u near-plane model projection comparisons PASS, %u negative metadata tags\n",near_count,near_tags);
 /* Explicit extreme signed 16-bit normal and matrix values, with large
  * positive and negative background translation, both sf/lm settings. */
 unsigned light_count=0;pc_options=0;a->at=b->at=0;a->r[11]=b->r[11]=0;
 const unsigned lighting[]={0x13,0x16,0x1b,0x3f,0x1e,0x20};
 for(unsigned i=0;i<8192;i++){
  init(a);for(unsigned j=0;j<6;j++)gte_write(a,j,0,(rand32()&1?0x8000u:0x7fffu)|((rand32()&0x100?0x8000u:0x7fffu)<<16));
  for(unsigned j=8;j<=12;j++)gte_write(a,j,1,(rand32()&0x100?0x8000u:0x7fffu)|((rand32()&0x100?0x8000u:0x7fffu)<<16));
  for(unsigned j=13;j<=15;j++)gte_write(a,j,1,(rand32()&0x100)?0x80000000u:0x7fffffffu);
  copy_state(a,b);uint32_t cmd=lighting[(i>>2)%6]|((i&1)?1u<<19:0)|((i&2)?1u<<10:0);r127_gte_cmd(a,cmd);gte_cmd(b,cmd);eq(a,b);light_count++;
 }
 printf("%u extreme lighting comparisons PASS; %u grand total comparisons PASS\n",light_count,total+near_count+light_count);
 free(a);free(b);return 0;}

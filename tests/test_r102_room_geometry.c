#include "runtime.h"
#include <stdlib.h>
#include <string.h>
#include "retained_oracle.h"
#include "retail_table.h"
uint32_t room_renderer_geometry_setup_draft(H*),room_renderer_texture_grid_draft(H*),room_renderer_tail_draft(H*),room_renderer_revisit_draft(H*);
static uint32_t seed=0x10230224;static uint32_t rng(void){seed=1664525u*seed+1013904223u;return seed;}
static void w(H*h,uint32_t a,uint32_t v,unsigned n){writemem(h,a,v,n);}
static void cmp(H*a,H*b,unsigned mode,unsigned k){
 if(a->stopped||b->stopped||a->pc!=b->pc){fprintf(stderr,"mode %u case %u PC %x %x stops %d %d %s %s\n",mode,k,a->pc,b->pc,a->stopped,b->stopped,a->reason,b->reason);abort();}
 for(unsigned i=0;i<RAM_SIZE;i++)if(a->ram[i]!=b->ram[i]){fprintf(stderr,"mode %u case %u RAM %x %x %x\n",mode,k,i,a->ram[i],b->ram[i]);abort();}
 for(unsigned i=0;i<sizeof a->scratchpad;i++)if(a->scratchpad[i]!=b->scratchpad[i]){fprintf(stderr,"mode %u case %u scratch %x %x %x\n",mode,k,i,a->scratchpad[i],b->scratchpad[i]);abort();}
 assert(!memcmp(a->gte_data,b->gte_data,sizeof a->gte_data));assert(!memcmp(a->gte_ctrl,b->gte_ctrl,sizeof a->gte_ctrl));assert(a->gte_cmds==b->gte_cmds&&a->hi==b->hi&&a->lo==b->lo);assert(!memcmp(a->pc_sxy,b->pc_sxy,sizeof a->pc_sxy));assert(!memcmp(a->pc_vertex_tags,b->pc_vertex_tags,sizeof a->pc_vertex_tags));
 for(unsigned i=1;i<32;i++)if(a->r[i]!=b->r[i]){fprintf(stderr,"mode %u case %u reg %u %x %x\n",mode,k,i,a->r[i],b->r[i]);abort();}
}
int main(int argc,char**argv){assert(argc==2);oracle_open(argv[1]);H*a=calloc(1,sizeof*a),*b=malloc(sizeof*b);assert(a&&b);
 for(unsigned mode=0;mode<4;mode++){unsigned exits[4]={0},packets=0;for(unsigned k=0;k<512;k++){
  memset(a,0,sizeof*a);pc_options=0;for(unsigned i=1;i<32;i++)a->r[i]=rng();uint32_t sp=0x801fef58,gp=0x8009d054,room=0x80160000,S=0x1f800000;
  a->r[29]=sp;a->r[28]=gp;a->r[18]=room;a->r[22]=S+0x94;a->r[31]=RETURN_PC;a->limit=1000000;
  for(unsigned i=0;i<256;i+=4)w(a,S+i,rng(),4);for(unsigned i=0;i<168;i+=4)w(a,sp+i,rng(),4);
  w(a,sp+164,RETURN_PC,4);w(a,sp+88,0x80151348,4);w(a,sp+80,0x801010ca,4);w(a,0x801010ca,k%2?7:0xffff,2);w(a,0x80151348,k%3==0,1);
  w(a,0x8009e888,0x80170000,4);w(a,0x8009e860,k%7?0x80171000:0x80170000,4);w(a,0x8009e78c,0x80172000,4);w(a,0x80172080,0x12ffffff,4);w(a,0x80170000,0x78abcdef,4);
  for(unsigned i=0;i<5;i++)w(a,0x801014c8+4*i,i%2?0:4096,4);
  for(unsigned i=0;i<4;i++){w(a,room+8*i,(int16_t)rng(),2);w(a,room+8*i+4,(int16_t)rng(),2);}
  for(unsigned i=0;i<3;i++)w(a,0x8009e8c4+2*i,(int16_t)rng(),2);w(a,room+32,(int16_t)rng(),2);w(a,room+34,(int16_t)rng(),2);w(a,room+64,rng(),4);
  w(a,room+57,1+k%16,1);w(a,room+58,1+k%32,1);w(a,0x8009e824,k%16,2);w(a,0x8008a3c4+4*(k%16),rng(),4);
  int angle=(int)(k%129)-64;w(a,0x8009e7b8,angle,4);w(a,0x80098120,4096u<<16,4);w(a,0x80098120+4*abs(angle),((uint32_t)(4096-abs(angle))<<16)|(unsigned)(abs(angle)*2),4);
  if(mode==0)a->pc=0x800305c4;
  if(mode==1){a->pc=0x80030bb8;w(a,S+0x138,1+k%32,4);for(unsigned j=0;j<8;j++)w(a,S+4*j,(uint32_t)((int32_t)(rng()%131072)-65536),4);w(a,room+36,(int8_t)(k%127-63),1);w(a,room+37,(int8_t)(63-k%127),1);for(unsigned j=1;j<=64;j++)w(a,0x80101038+2*j,j+10,2);w(a,gp+0x1564,0x80174000,4);for(unsigned j=0;j<8;j++)w(a,0x80174000+2*j,rng(),2);}
  if(mode==2)a->pc=k%3==0?0x80031f84:k%3==1?0x80031ff0:0x80032018;
  if(mode==3){a->pc=0x80030884;w(a,gp+0x1550,k%2?128:-128,4);w(a,gp+0x1554,k%3?128:-128,4);w(a,S+0x140,k%5?2:0,4);w(a,room+37,2,1);w(a,S+0x12c,k%256,4);w(a,S+0x130,k%16,4);for(unsigned j=0;j<5;j++)w(a,0x8008a3f0+4*j,room_edges[j],4);for(unsigned j=0;j<4;j++){int x=(j%2==0)?-64:64,z=j<2?256:384;w(a,S+0xf4+4*j,((uint32_t)z<<16)|(uint16_t)x,4);for(unsigned side=0;side<2;side++){uint32_t v=S+0x94+side*32+j*8;w(a,v,x,2);w(a,v+2,side?-128:128,2);w(a,v+4,z,2);}}for(unsigned j=0;j<3;j++)gte_write(a,j==0?24:j==1?25:26,1,j==0?160u<<16:j==1?120u<<16:256);for(unsigned j=0;j<5;j++)gte_write(a,j,1,j%2?0:4096);}
  memcpy(b,a,sizeof*b);if(mode==0)room_renderer_geometry_setup_draft(b);else if(mode==1)room_renderer_texture_grid_draft(b);else if(mode==2)room_renderer_tail_draft(b);else room_renderer_revisit_draft(b);
  for(unsigned j=0;j<100000&&a->pc!=b->pc&&!a->stopped;j++){if(!aot_dispatch(a)){fprintf(stderr,"missing block %x\n",a->pc);abort();}}
  cmp(a,b,mode,k);if(mode==3)packets+=(readmem(a,0x8009e888,4)-0x80170000)/24;exits[mode==2?(a->pc==0x800302d0?0:a->pc==RETURN_PC?1:3):mode==3?(a->pc==0x80031f84?0:a->pc==0x80031ff0?1:3):a->pc==0x80032018?0:a->pc==0x80030884?1:a->pc==0x80030bb8?2:3]++;
 }printf("room stage %u: 512 comparisons passed; exits %u/%u/%u/%u\n",mode,exits[0],exits[1],exits[2],exits[3]);if(mode==3){printf("revisited room flat packets: %u\n",packets);assert(packets);}}
 free(a);free(b);return 0;}

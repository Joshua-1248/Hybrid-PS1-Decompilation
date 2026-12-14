#include "runtime.h"
#include <stdlib.h>
#include <string.h>
#include "retained_oracle.h"
#include "retail_table.h"
uint32_t room_renderer_horizontal_draft(H*),room_renderer_wall_draft(H*),room_renderer_draft(H*);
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
 for(unsigned mode=0;mode<3;mode++){ unsigned exits[3]={0},packets=0,flat=0,tex=0,other=0;
 for(unsigned k=0;k<512;k++){
  memset(a,0,sizeof*a);pc_options=0;for(unsigned i=1;i<32;i++)a->r[i]=rng();uint32_t sp=0x801fef58,gp=0x8009d054,room=0x80160000,S=0x1f800000;
  a->pc=0x80030f4c;a->r[29]=sp;a->r[28]=gp;a->r[18]=room;a->r[22]=S+0x94;a->r[31]=RETURN_PC;a->limit=1000000;
  for(unsigned i=0;i<256;i+=4)w(a,S+i,rng(),4);for(unsigned i=0;i<168;i+=4)w(a,sp+i,rng(),4);
  unsigned nx=1+k%4,nz=1+(k/4)%4; int x=(int)(k%7)*256-768,z=(int)(k%11)*256-256;
  w(a,S+0x134,nx,4);w(a,S+0x138,nz,4);w(a,S+0x124,0,4);w(a,S+0x12c,k%2?0:17,4);
  w(a,S+0x28,(uint32_t)x<<16,4);w(a,S+0x2c,(uint32_t)z<<16,4);w(a,S+0x38,(uint32_t)(x+256*nx)<<16,4);w(a,S+0x3c,(uint32_t)(z+16*nx)<<16,4);
  w(a,S+0x40,(uint32_t)(k%3?16:-16)<<16,4);w(a,S+0x44,256u<<16,4);w(a,S+0x48,(uint32_t)(k%3?32:-32)<<16,4);w(a,S+0x4c,256u<<16,4);
  w(a,gp+0x1550,k%3?128:-128,4);w(a,gp+0x1554,-128,4);w(a,S+0x140,k%5?2:0,4);w(a,room+37,2,1);
  for(unsigned j=0;j<4;j++){w(a,S+0x94+j*8+2,128,2);w(a,S+0xb4+j*8+2,-128,2);}
  for(unsigned j=0;j<2;j++){w(a,S+0x10c+j*8,0x3f3f0804,4);w(a,S+0x110+j*8,0x00340123,4);}
  w(a,0x8009e888,0x80170000,4);w(a,0x8009e860,k%13?0x8017f000:0x80170000,4);w(a,0x8009e78c,0x80180000,4);w(a,0x80180080,0x12ffffff,4);w(a,0x8009e84c,0x808080,4);
  for(unsigned j=0;j<3;j++)gte_write(a,j==0?24:j==1?25:26,1,j==0?160u<<16:j==1?120u<<16:256);for(unsigned j=0;j<5;j++)gte_write(a,j,1,j%2?0:4096);
  if(mode==1){a->pc=0x800314bc;w(a,S+0x12c,k%256,4);w(a,S+0x130,k%16,4);w(a,0x8009e8c6,0,2);w(a,gp+0x1550,384+k%129,4);w(a,gp+0x1554,(uint32_t)-384,4);w(a,gp+0x1564,0x80174000,4);w(a,0x80174008,0x123,2);w(a,0x80174006,0x34,2);w(a,0x8017400a,4,2);w(a,0x8017400c,8,2);
   for(unsigned j=0;j<5;j++)w(a,0x8008a3f0+4*j,room_edges[j],4);
   for(unsigned j=0;j<4;j++){int xx=x+(j%2?256:-256),zz=z+(j<2?256:768);w(a,S+8*j,(uint32_t)xx<<16,4);w(a,S+8*j+4,(uint32_t)zz<<16,4);w(a,S+0xf4+4*j,((uint32_t)(uint16_t)zz<<16)|(uint16_t)xx,4);w(a,room+8*j+2,32+k%256,2);w(a,room+8*j+6,(uint16_t)(-128+(int)(k%256)),2);w(a,room+38+j,(int8_t)(k%127-63),1);w(a,room+42+j,(int8_t)(63-k%127),1);}for(unsigned j=1;j<=64;j++)w(a,0x80101038+2*j,j+10,2);
  }
  if(mode==2){a->pc=0x80030224;a->r[29]=0x801ff000;w(a,0x8009e824,0,2);w(a,0x8008a3c4,2,4);w(a,0x8009e7b8,0,4);w(a,0x80098120,4096u<<16,4);w(a,0x8009e8c4,0,2);w(a,0x8009e8c6,0,2);w(a,0x8009e8ca,0,2);
   for(unsigned j=0;j<5;j++)w(a,0x801014c8+4*j,j%2?0:4096,4);
   for(unsigned j=0;j<5;j++)w(a,0x8008a3f0+4*j,room_edges[j],4);
   unsigned rooms=k%5;for(unsigned j=0;j<rooms;j++){w(a,0x801010c8+2*j,j,2);w(a,0x80151348+j,(k+j)%3==0,1);uint32_t rr=0x801575a0+104*j;
    for(unsigned v=0;v<4;v++){int xx=(v%2?256:-256)+x,zz=(v<2?512:1024)+z;w(a,rr+8*v,xx,2);w(a,rr+8*v+4,zz,2);w(a,rr+8*v+2,-128,2);w(a,rr+8*v+6,128,2);}
    w(a,rr+32,384+k%129,2);w(a,rr+34,-384,2);for(unsigned v=0;v<10;v++)w(a,rr+36+v,1,1);w(a,rr+47,k%3,1);w(a,rr+56,128,1);w(a,rr+57,nx,1);w(a,rr+58,nz,1);for(unsigned v=0;v<3;v++)w(a,rr+60+v,128,1);w(a,rr+64,(k%256)<<12,4);w(a,rr+100,0,4);
   }w(a,0x801010c8+2*rooms,0xffff,2);w(a,0x80101d90+20+8,0x123,2);w(a,0x80101d90+20+6,0x34,2);w(a,0x80101d90+20+10,4,2);w(a,0x80101d90+20+12,8,2);
  }
  memcpy(b,a,sizeof*b);if(mode==2)room_renderer_draft(b);else if(mode==1)room_renderer_wall_draft(b);else room_renderer_horizontal_draft(b);
  for(unsigned j=0;j<500000&&a->pc!=b->pc&&!a->stopped;j++){if(!aot_dispatch(a)){fprintf(stderr,"missing block %x\n",a->pc);abort();}}
  cmp(a,b,mode,k);exits[mode==2?(a->pc==RETURN_PC?0:2):a->pc==0x800314bc||a->pc==0x80031f84?0:a->pc==0x80031ff0?1:2]++;
  for(uint32_t p=0x80170000,end=readmem(a,0x8009e888,4);p<end;){unsigned len=readmem(a,p+3,1),cmd=readmem(a,p+7,1);assert(len>0&&p+4*(len+1)<=end);packets++;if(len==12&&cmd==0x3e)tex++;else if(len==5&&cmd==0x28)flat++;else other++;p+=4*(len+1);}
 }printf("room stage %u: 512 comparisons passed; %s %u/%u/%u; packets %u (GT4 %u F4 %u other %u)\n",mode,mode==2?"return/unused/other":"wall-or-tail/advance/full",exits[0],exits[1],exits[2],packets,tex,flat,other);if(mode<2)assert(tex&&exits[0]&&exits[2]);else assert(tex&&exits[0]==512);}free(a);free(b);return 0;}

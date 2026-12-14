#define ECD_FIXTURE_ONLY
#include "test_r90_ecd_tags.c"
#undef ECD_FIXTURE_ONLY
void ecd_ft4_packet_tail_draft(H*,uint32_t,uint32_t,uint32_t,uint32_t,uint32_t,uint32_t);
static uint32_t state=0x902cc00u;static uint32_t next(void){state=1664525u*state+1013904223u;return state;}
int main(void){h=calloc(1,sizeof*h);H*b=malloc(sizeof*b);assert(h&&b);unsigned count=0;
 for(unsigned k=0;k<512;k++){
  unsigned options=(k&1?PC_NO_AFFINE:0)|(k&2?PC_NO_WARP:0)|(k&4?PC_GEOMETRY_CRACK_FIX:0);prep(options);project(0);
  uint32_t index=(k>>3)%16,wide=next(),tall=next(),tp=next(),tex=0x80101d90+20*index;
  for(int i=0;i<5;i++)w(tex+4*i,next());w(p,0x09000000|(next()&0xffffff));w(ot+0x80,next());h->r[19]=index;h->r[22]=wide;h->r[23]=tall;h->r[2]=tp;h->pc=0x8002cc00;h->ldreg=0;h->limit=h->steps+100000;
  memcpy(b,h,sizeof*b);for(int j=0;j<16&&h->pc!=0x8002cd34;j++)assert(aot_dispatch(h));assert(!h->stopped&&h->pc==0x8002cd34);
  ecd_ft4_packet_tail_draft(b,p,sp,index,wide,tall,tp);assert(!b->stopped);
  if(memcmp(h->ram,b->ram,sizeof h->ram)||memcmp(h->pc_vertex_tags,b->pc_vertex_tags,sizeof h->pc_vertex_tags)){fprintf(stderr,"ECD tail differential failed at %u\n",k);abort();}
  assert(!memcmp(h->gte_ctrl,b->gte_ctrl,sizeof h->gte_ctrl)&&!memcmp(h->gte_data,b->gte_data,sizeof h->gte_data));count++;
 }
 printf("%u original ECD FT4 tail comparisons PASS: all RAM, projection metadata and GTE registers\n",count);gpu_window_release(h);gpu_color_release(h);free(h);free(b);return 0;}

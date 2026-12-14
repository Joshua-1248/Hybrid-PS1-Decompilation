/* Original projection and all eight face writers under independent options. */
#define R87_CULL_FIXTURE
#include "test_r87_model_near.c"
#undef main
int main(void){h=calloc(1,sizeof*h);out=malloc(640*480*4);assert(h&&out);unsigned total=0,missing=0;
 for(int micro=0;micro<2;micro++)for(unsigned mode=0;mode<8;mode++)for(unsigned j=0;j<8;j++){
  prepare(mode&1,micro);pc_options|=(mode&2?PC_NO_WARP:0)|(mode&4?PC_NO_AFFINE:0);
  project_near(micro,3);face(micro,j);unsigned nv=3+(j&1),stride=(unsigned[]){4,4,8,8,8,8,12,12}[j];
  for(unsigned i=0;i<nv;i++){uint32_t raw=readmem(h,scratch+4*i,4),dst=packet+8+stride*i;assert(readmem(h,dst,4)==raw);PCVertex t=pc_vertex_read(h,dst,raw),s=pc_vertex_read(h,scratch+4*i,raw);assert(t.invz==s.invz&&t.x==s.x&&t.y==s.y);missing+=(t.invz>0)!=(mode!=0);}
  total++;
 }
 printf("%u actual model face emissions across independent options: %u incorrect vertex tags\n",total,missing);
#ifdef BASELINE
 assert(missing);
#else
 assert(!missing);
 for(int micro=0;micro<2;micro++)for(unsigned j=0;j<8;j++){
  prepare(1,micro);project_near(micro,0);face(micro,j);unsigned nv=3+(j&1),stride=(unsigned[]){4,4,8,8,8,8,12,12}[j];pc_options=(pc_options&~PC_GEOMETRY_CRACK_FIX)|PC_NO_WARP|PC_NO_AFFINE;
  for(unsigned i=0;i<nv;i++){uint32_t raw=readmem(h,scratch+4*i,4);PCVertex t=pc_vertex_read(h,packet+8+stride*i,raw);assert(t.invz>=0);}
 }
 puts("16 original face emissions: disabling crack fix hides all saved repair-only tags PASS");
#endif
 gpu_window_release(h);gpu_color_release(h);free(out);free(h);return 0;}

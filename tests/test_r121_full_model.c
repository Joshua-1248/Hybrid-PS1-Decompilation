/* R116: full model fixtures adapted from the project's R104 fixture; replace only native geometry block boundaries, retain original emitter. */
#include "runtime.h"
#include "native_geometry_blocks.h"
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <stddef.h>
static void clear_vertex_padding(PCVertex*v){size_t off=offsetof(PCVertex,word)+sizeof v->word;memset((unsigned char*)v+off,0,sizeof *v-off);}
static void normalize(H*h){for(unsigned i=0;i<3;i++)clear_vertex_padding(&h->pc_sxy[i]);for(unsigned i=0;i<PC_VERTEX_TAGS;i++)clear_vertex_padding(&h->pc_vertex_tags[i].v);}
#include "pc_options.h"
#include "geometry_projection.h"
static const uint32_t model_table[8]={0x8002a75c,0x8002a82c,0x8002a910,0x8002aab4,0x8002acc4,0x8002adbc,0x8002aed4,0x8002b0a8};

static uint32_t seed=0x101a304;static uint32_t rng(void){seed=1664525u*seed+1013904223u;return seed;}
static void w(H*h,uint32_t a,uint32_t v,unsigned n){writemem(h,a,v,n);}
static void mat(H*h,uint32_t p,int z){for(unsigned i=0;i<8;i++)w(h,p+i*4,0,4);w(h,p,4096,4);w(h,p+8,4096,4);w(h,p+16,4096,4);w(h,p+28,z,4);}
static void cmp(H*a,H*b,unsigned k){
 if(a->stopped||b->stopped||a->pc!=b->pc){fprintf(stderr,"case %u PC %x %x stop %d %d reasons %s %s\n",k,a->pc,b->pc,a->stopped,b->stopped,a->reason,b->reason);abort();}if(memcmp(a->ram,b->ram,RAM_SIZE)){for(unsigned i=0;i<RAM_SIZE;i++)if(a->ram[i]!=b->ram[i]){fprintf(stderr,"case %u RAM %x %x %x\n",k,i,a->ram[i],b->ram[i]);break;}abort();}
 assert(!memcmp(a->scratchpad,b->scratchpad,sizeof a->scratchpad));assert(!memcmp(a->gte_data,b->gte_data,sizeof a->gte_data));assert(!memcmp(a->gte_ctrl,b->gte_ctrl,sizeof a->gte_ctrl));assert(a->gte_cmds==b->gte_cmds&&a->hi==b->hi&&a->lo==b->lo);assert(!memcmp(a->pc_sxy,b->pc_sxy,sizeof a->pc_sxy));/* Cache hash placement is not part of the API. The exact packet tags are compared below. */
 for(unsigned i=1;i<32;i++){if(i!=2&&!(i>=16&&i<=23)&&i<28)continue;if(a->r[i]!=b->r[i]){fprintf(stderr,"case %u pc %x reg %u %x %x\n",k,a->pc,i,a->r[i],b->r[i]);abort();}}
}
int main(void){H*a=calloc(1,sizeof*a),*b=malloc(sizeof*b);assert(a&&b);
 unsigned total_positive=0,total_packets=0,total_vertices=0,total_near=0;
 for(unsigned flags=0;flags<8;flags++){
 unsigned packets[8]={0},empty=0,multi=0;
 for(unsigned k=0;k<512;k++){
 memset(a,0,sizeof*a);pc_options=(flags&1?PC_GEOMETRY_CRACK_FIX:0)|(flags&2?PC_NO_WARP:0)|(flags&4?PC_NO_AFFINE:0);for(unsigned i=1;i<32;i++)a->r[i]=rng();a->r[29]=(k&2)?0x1f8003a0:0x801ff000;a->r[28]=0x8009d054;a->r[31]=RETURN_PC;a->limit=1000000;
 mat(a,0x801014c8,500);gte_write(a,24,1,160u<<16);gte_write(a,25,1,120u<<16);gte_write(a,26,1,256);
 uint32_t model=0x80160000,m=0x80161000,vec=0x80162000,table=0x80163000,v=0x80164000;unsigned n=6+(k%16)*3;
 a->r[4]=(k&127)|((k&1)?128:0);a->r[5]=0;a->r[6]=k%4;a->r[7]=(k%7==0?8192:0);
 w(a,a->r[29]+16,0x10000+(k%13)*4096,4);w(a,a->r[29]+20,vec,4);w(a,a->r[29]+24,m,4);
 for(unsigned i=0;i<3;i++)w(a,vec+4*i,rng(),4);mat(a,m,k%4==0?-400:k%4==1?0:k%4==2?-520:600);
 w(a,0x801018d8+(k&127)*4,k%8?model:0,4);w(a,model+1,n,1);w(a,model+4,k,2);w(a,model+6,k*2,2);w(a,model+8,k%3?0:k*9,4);w(a,model+12,table,4);w(a,table,v,4);
 uint32_t primtab=0x80165000,prims=0x80166000,lists=0x80168000,list=0x80169000;w(a,model+16,primtab,4);w(a,model+20,lists,4);w(a,primtab,prims,4);
 for(unsigned j=0;j<8;j++)w(a,lists+4*j,list,4);w(a,list,k%11?0:255,1);w(a,list+1,255,1);w(a,primtab+255*4,prims,4);w(a,prims+23,(k%5)*50,1);w(a,prims+27,k&4?255:0,1);w(a,prims+19,k%8,1);
 for(unsigned j=0;j<4;j++)w(a,prims+j,n?j%n:0,1);
 for(unsigned j=0;j<8;j++){uint32_t q=prims+28*j;w(a,primtab+4*j,q,4);for(unsigned t=0;t<7;t++)w(a,q+4*t,rng(),4);for(unsigned t=0;t<4;t++)w(a,q+t,n?t%n:0,1);w(a,q+19,j,1);w(a,q+23,k%5?255:0,1);w(a,q+27,k&4?255:0,1);w(a,list+j,j,1);}w(a,list+8,255,1);if(k%11==0)w(a,list,255,1);
 w(a,0x8009e78c,0x80172000,4);w(a,0x80172080,0x12ffffff,4);
 w(a,0x8009e888,0x80170000,4);w(a,0x8009e860,k%7?0x80171000:0x80170000,4);
 for(unsigned j=0;j<8;j++)w(a,0x80011ca0+4*j,model_table[j],4);
 for(unsigned i=0;i<n;i++){int x=(i&1)?180:-180,y=(i&2)?120:-120,z=(int)(k%23)-11+(i%3)*10;w(a,v+12*i,(uint16_t)x|((uint32_t)(uint16_t)y<<16),4);w(a,v+12*i+4,(uint16_t)z,4);w(a,v+12*i+8,rng(),4);}
 a->pc=0x8002a304;
 memcpy(b,a,sizeof*b);for(unsigned j=0;j<100000&&b->pc!=RETURN_PC;j++)assert(native_geometry_block(b)||aot_dispatch(b));for(unsigned j=0;j<100000&&a->pc!=b->pc;j++)assert(aot_dispatch(a));normalize(a);normalize(b);cmp(a,b,k);assert(!memcmp(a,b,sizeof *a));assert(a->pc==RETURN_PC);uint32_t end=readmem(a,0x8009e888,4);unsigned count=0;for(uint32_t p=0x80170000;p<end;){unsigned cmd=readmem(a,p+7,1),len=readmem(a,p+3,1);static const unsigned cmds[8]={0x20,0x28,0x30,0x38,0x24,0x2c,0x36,0x3e};unsigned i=0;while(i<8&&cmds[i]!=cmd)i++;assert(i<8);packets[i]++;count++;total_packets++;uint32_t head=readmem(a,p,4);PCVertex va=pc_vertex_read(a,p,head),vb=pc_vertex_read(b,p,head);assert(va.invz==vb.invz&&va.x==vb.x&&va.y==vb.y);if(flags&1)assert(va.invz==PC_GEOMETRY_MODEL_LINK);unsigned stride=4*(1+!!(i&2)+!!(i&4));for(unsigned vtx=0;vtx<3+(i&1);vtx++){uint32_t addr=p+8+stride*vtx,word=readmem(a,addr,4);va=pc_vertex_read(a,addr,word);vb=pc_vertex_read(b,addr,word);if(va.invz!=vb.invz||va.x!=vb.x||va.y!=vb.y){fprintf(stderr,"packet metadata flags=%u case=%u type=%u vertex=%u at=%x tag=%g/%g xy=%g,%g/%g,%g\n",flags,k,i,vtx,addr,va.invz,vb.invz,va.x,va.y,vb.x,vb.y);abort();}total_vertices++;total_positive+=va.invz>0;total_near+=pc_model_near_tag(va.invz);}p+=4*(len+1);}empty+=!count;multi+=count>1;
 }
 printf("options %u: 512 full model comparisons; packets by selector:",flags);for(unsigned i=0;i<8;i++){printf(" %u",packets[i]);assert(packets[i]);}printf("; empty=%u multi=%u\n",empty,multi);assert(empty&&multi);
 }uint64_t calls[5];native_geometry_stats(calls);printf("native model transform=%llu projection=%llu\n",(unsigned long long)calls[0],(unsigned long long)calls[1]);assert(calls[0]&&calls[1]);printf("%u packet headers, %u vertex tags, %u positive and %u near tags verified\n",total_packets,total_vertices,total_positive,total_near);assert(total_positive&&total_near);uint64_t face[4];native_model_face_stats(face);for(unsigned i=0;i<4;i++){printf("native face %u: %llu\n",i,(unsigned long long)face[i]);assert(face[i]);}native_gouraud_stats(face);for(unsigned i=0;i<4;i++){printf("native Gouraud face %u: %llu\n",i,(unsigned long long)face[i]);assert(face[i]);}uint64_t setup[19];native_model_setup_stats(setup);for(unsigned i=0;i<19;i++)printf("native setup %u: %llu\n",i,(unsigned long long)setup[i]);uint64_t tr[6];native_model_traversal_stats(tr);for(unsigned i=0;i<6;i++){printf("native traversal %u: %llu\n",i,(unsigned long long)tr[i]);assert(tr[i]);}free(a);free(b);return 0;}

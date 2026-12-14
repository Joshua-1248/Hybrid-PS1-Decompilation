/* Exercise the retail pickup scan and render-list dispatcher, not an
 * artificial removal bit. The same ECD remains live across multiple frames. */
#define main r138_main
#include "test_r138_full_view.c"
#undef main
static const uint32_t e=0x800ee34c,p=0x80160020,ot=0x80161000;
static unsigned blocked(unsigned t,unsigned mask){return (t==42&&(mask&1))||(t==43&&(mask&2));}
static void call(uint32_t pc,uint32_t arg,int native){h->pc=pc;h->r[4]=arg;h->r[31]=RETURN_PC;execute(h,native);assert(!h->stopped&&h->pc==RETURN_PC&&h->r[29]==0x801ff000);}
static void render(const char*exe,unsigned type,unsigned mask,int native,int micro,int true3d,int temporary){
 start(exe);pc_extra_cheats=mask;pc_true_3d=true3d;if(micro)pc_options|=PC_MICRO_OPT;
 gpu_reset(h);unsigned t=0x80101d90,d=0x80163000,list=0x80165000;
 put(0x8009e888,p);put(0x8009e860,p+256);put(0x8009e78c,ot);put(ot+128,0xffffff);
 put(e+4,32u|(temporary?0:0x80000000u));put(e+8,65536);writemem(h,e+0x1a,type,2);writemem(h,e+0x16,128,2);writemem(h,e+0x18,32,2);
 writemem(h,t+14,32,2);writemem(h,t+16,32,2);writemem(h,t+8,0x10a,2);writemem(h,0x80101005,96,1);
 h->gte_ctrl[0]=4096;h->gte_ctrl[2]=4096;h->gte_ctrl[4]=4096;h->gte_ctrl[24]=160<<16;h->gte_ctrl[25]=120<<16;h->gte_ctrl[26]=256;
 put(0x8008e55c,d);writemem(h,d,0x201,2);writemem(h,d+2,0,2);if(temporary){put(e+0xc,0x80164000);writemem(h,0x80164000,0,2);}
 h->r[28]=0x8009d054;put(list,e);
 for(int f=0;f<3;f++){put(0x8009e888,p);h->r[5]=1;h->r[6]=0;call(0x8002f748,list,native);assert(readmem(h,0x8009e888,4)==p+(blocked(type,mask)?0:40));assert(readmem(h,e+4,4)==(32u|(temporary?0:0x80000000u)));}
 /* Toggling without reloading restores the same unconsumed entity. */
 pc_extra_cheats=0;put(0x8009e888,p);h->r[5]=1;h->r[6]=0;call(0x8002f748,list,native);assert(readmem(h,0x8009e888,4)==p+40);
}
static void scan(const char*exe,unsigned type,unsigned mask,int native,int micro){
 start(exe);pc_extra_cheats=mask;if(micro)pc_options|=PC_MICRO_OPT;
 put(0x80157600,e);put(e+4,32);writemem(h,e+0x1a,type,2);writemem(h,e+0x1c,32,2);writemem(h,e+0x56,32,2);put(e+0x20,0);writemem(h,0x800ee318,100,2);put(0x80156db4,0);put(0x80156db8,0);
 for(int i=0;i<4;i++){call(0x80024990,0x800ee2d0,native);assert(readmem(h,e+4,4)==32);assert(readmem(h,0x800ee318,2)==100);assert(!readmem(h,0x80156db4,4)&&!readmem(h,0x80156db8,4));}
 /* Disabled filter must allow entry to the real native pickup routine. */
 pc_extra_cheats=0;h->pc=0x8001e0c4;h->r[4]=e;h->r[31]=RETURN_PC;h->yield_at=h->steps+1;execute(h,0);assert(!h->stopped&&h->pc!=RETURN_PC);h->yield_at=0;
}
int main(int argc,char**argv){assert(argc==2);h=calloc(1,sizeof*h);assert(h);unsigned r=0,s=0;for(unsigned type=41;type<=43;type++)for(unsigned mask=0;mask<4;mask++)for(int n=0;n<2;n++)for(int m=0;m<2;m++){for(int d=0;d<2;d++)for(int temp=0;temp<2;temp++){render(argv[1],type,mask,n,m,d,temp);r++;}if(blocked(type,mask)){scan(argv[1],type,mask,n,m);s++;}}printf("PASS %u render-list fixtures (three frames + toggle) and %u repeated collection fixtures; independent masks, both renderer modes and dispatch paths\n",r,s);free(h);}

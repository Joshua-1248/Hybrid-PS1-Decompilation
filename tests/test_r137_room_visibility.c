/* Real runtime-list entry and R136 packet emission, with R137 visibility
 * and depth tested across textured rooms and GP0 draw-mode commands. */
#define R136_TEST_EMBEDDED
#include "test_r136_full_room.c"
#undef R136_TEST_EMBEDDED
static const uint32_t room=0x801575a0,list=0x800a6888,view=0x801014c8;
static void visibility(int sign,int region,int current,int active,int usec){
 init_room(sign,0,active,sign*1024);
 writemem(h,0x8009e8c4,0,2);writemem(h,0x8009e8c6,0,2);writemem(h,0x8009e8ca,0,2);
 for(int k=0;k<5;k++)writemem(h,view+4*k,h->gte_ctrl[k],4);
 for(int k=0;k<3;k++)writemem(h,view+20+4*k,0,4);
 int cx=region==2?3000:0,cz=region==0?-128:0;
 int low=region==1?-sign*128:sign*128,high=region==1?-sign*64:sign*64;
 for(int k=0;k<4;k++){writemem(h,room+8*k,cx+(k&1?32:-32),2);writemem(h,room+8*k+4,cz+(k&2?32:-32),2);writemem(h,room+8*k+2,low,2);writemem(h,room+8*k+6,high,2);}
 writemem(h,room+32,low,2);writemem(h,room+34,high,2);writemem(h,list,0,2);writemem(h,h->r[28]+0x1924,1,4);
 h->r[16]=room;h->r[19]=list;h->r[30]=current?0:1;h->pc=0x80065bfc;h->yield_at=h->steps+1;
 execute(h,usec);assert(!h->stopped);
 uint32_t expected=current||region==0?0x80065dec:0x80065fac;
 if(!active)expected=current?0x80065dec:0x80065c0c;
 printf("visibility sign=%d region=%d current=%d active=%d usec=%d dest=%08x expected=%08x\n",sign,region,current,active,usec,h->pc,expected);assert(h->pc==expected&&h->r[6]==room);
}
/* Start at the actual retail corner setup, not pre-transformed tiles.
 * Reproduce the R136 collapse at +/-90 and verify yaw-only X/Z survive. */
static void grid_transform(int sign,int pitch,int yaw,int active,int usec){
 init_room(sign,0,active,pitch);h->r[18]=room;h->r[22]=verts;h->r[29]=0x801ff000;
 const int cx=312,cz=-126;writemem(h,0x8009e8c4,cx,2);writemem(h,0x8009e8ca,cz,2);
 int c=abs(pitch)==1024?0:2896,sn=sign*(abs(pitch)==1024?4096:2896);
 int ym[9]={yaw?0:4096,0,yaw?4096:0,0,4096,0,yaw?-4096:0,0,yaw?0:4096};
 int pm[9]={4096,0,0,0,c,-sn,0,sn,c};
 for(int i=0;i<9;i++){int j=i/3,k=i%3,v=0;for(int l=0;l<3;l++)v+=pm[3*j+l]*ym[3*l+k];writemem(h,view+2*i,(uint16_t)(v/4096),2);writemem(h,0x80101838+2*i,(uint16_t)ym[i],2);writemem(h,h->r[29]+32+2*i,(uint16_t)pm[i],2);}
 for(int i=0;i<4;i++){writemem(h,room+8*i,cx+(i&1?128:-128),2);writemem(h,room+8*i+4,cz+(i&2?96:-96),2);writemem(h,verts+8*i+2,sign*64,2);}
 h->pc=0x80030670;h->yield_at=h->steps+1;execute(h,usec);assert(!h->stopped&&h->pc==0x800306c0);
 assert(h->r[15]==(active?0x80101838u:view));
 for(int i=0;i<4;i++){h->yield_at=h->steps+1;execute(h,usec);assert(!h->stopped&&h->pc==(i==3?0x800307a0u:0x800306c0u));}
 for(int i=0;i<4;i++){int x=i&1?128:-128,z=i&2?96:-96,ex=yaw?z:x,ez=yaw?-x:z;if(!active)ez=(ez*c)>>12;
  assert((int16_t)readmem(h,verts+8*i,2)==ex);assert((int16_t)readmem(h,verts+8*i+4,2)==ez);
  assert((int16_t)readmem(h,0x1f8000b4+8*i+4,2)==ez);assert((int16_t)readmem(h,verts+8*i+2,2)==sign*64);
 }
 h->yield_at=h->steps+1;execute(h,usec);assert(!h->stopped&&h->pc==0x80030820);
 for(int i=0;i<9;i++)assert((int16_t)(h->gte_ctrl[i/2]>>(16*(i&1)))==pm[i]);
 printf("grid pitch=%d yaw=%d active=%d native=%d XZ retained=%d PASS\n",pitch,yaw,active,usec,active||c!=0);
 if(active){
  /* Consume the generated grid, without replacing its XZ vertices. */
  h->r[4]=verts;h->r[5]=0;h->r[6]=uv;h->r[31]=sign>0?0x800313e0:0x80031458;h->pc=0x80032610;h->yield_at=h->steps+1;execute(h,usec);assert(!h->stopped&&h->pc==h->r[31]&&readmem(h,0x8009e888u,4)==p+52);h->yield_at=0;
  writemem(h,0x1f8010f0,0x800,4);g1(0x04000002);writemem(h,0x1f8010a0,p,4);writemem(h,0x1f8010a8,0x01000401,4);assert(!h->stopped);gpu_native_sync(h);snapshot(actual_frame,960,720);
  unsigned center=sample(160,120);printf("grid to packet pitch=%d yaw=%d native=%d center=%06x\n",pitch,yaw,usec,center);assert(center==0x00f800);
 }

}
static void emit_surface(int sign,int z,unsigned page){
 for(int i=0;i<4;i++){int x=i&1?128:-128,zz=i&2?128:-128;writemem(h,verts+i*8,(uint16_t)x|((uint32_t)(uint16_t)(sign*z)<<16),4);writemem(h,verts+i*8+4,(uint16_t)zz,4);}
 writemem(h,h->r[28]+0x191c,page,2);writemem(h,uv,0,4);h->r[4]=verts;h->r[5]=0;h->r[6]=uv;h->r[31]=sign>0?0x800313e0:0x80031458;h->pc=0x80032610;h->limit=h->steps+100000;h->yield_at=h->steps+1;execute(h,1);assert(!h->stopped&&h->pc==h->r[31]);h->yield_at=0;
}
static void texture_word(unsigned x,unsigned value){g0(0xa0000000);g0(xy(x,0));g0(xy(1,1));g0(value);}
static void depth_scene(int sign,int reverse,int mode,int env){
 init_room(sign,0,1,sign*1024);g0(0x02000000);g0(xy(0,0));g0(xy(320,240));
 texture_word(640,mode==1?0:mode==2?0x83e0:0x03e0);texture_word(704,0x001f);
 /* LIFO ordering: reverse==0 puts the nearer green surface first. */
 emit_surface(sign,reverse?64:128,reverse?0x10a:0x10b);
 if(env){uint32_t node=p+0x400;writemem(h,node,0x01000000u|(readmem(h,ot+128,4)&0xffffff),4);writemem(h,node+4,0xe100010a,4);writemem(h,ot+128,node&0xffffff,4);}
 emit_surface(sign,reverse?128:64,reverse?0x10b:0x10a);
 uint64_t before=glr_depth_draws();writemem(h,0x1f8010f0,0x800,4);g1(0x04000002);writemem(h,0x1f8010a0,readmem(h,ot+128,4)&0xffffff,4);writemem(h,0x1f8010a8,0x01000401,4);assert(!h->stopped);gpu_native_sync(h);snapshot(actual_frame,960,720);
 unsigned c=sample(160,120),expected=mode==1?0xf80000:mode==2?(reverse?0x7c7c00:0xf80000):0x00f800;
 printf("depth sign=%d reverse=%d mode=%d env=%d draws=%"PRIu64" color=%06x expected=%06x\n",sign,reverse,mode,env,glr_depth_draws()-before,c,expected);fflush(stdout);assert(glr_depth_draws()>before&&c==expected);
}
int main(void){h=calloc(1,sizeof*h);assert(h);void*lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);assert(lib);
#define LOAD(r,n,a) *(void**)(&p_##n)=dlsym(lib,#n);assert(p_##n);
 FUNCS(LOAD)
#undef LOAD
 GLPContext current=NULL;*(void**)(&current)=dlsym(lib,"SDL_GL_GetCurrentContext");assert(current);assert(!p_SDL_Init(SDL_INIT_VIDEO));SDL_Window*w=p_SDL_CreateWindow("R137 room",0,0,960,720,SDL_WINDOW_RESIZABLE);assert(w);SDL_Renderer*r=NULL;
 for(int i=0;i<p_SDL_GetNumRenderDrivers();i++){SDL_RendererInfo info={0};if(!p_SDL_GetRenderDriverInfo(i,&info)&&info.name&&!strcmp(info.name,"opengl")){r=p_SDL_CreateRenderer(w,i,SDL_RENDERER_ACCELERATED);break;}}assert(r);
 for(int sign=-1;sign<=1;sign+=2)for(int usec=0;usec<2;usec++){for(int region=0;region<3;region++)visibility(sign,region,0,1,usec);visibility(sign,1,1,1,usec);visibility(sign,1,0,0,usec);}
 for(int sign=-1;sign<=1;sign+=2)for(int yaw=0;yaw<2;yaw++)for(int active=0;active<2;active++)for(int usec=0;usec<2;usec++){grid_transform(sign,sign*1024,yaw,active,usec);grid_transform(sign,sign*512,yaw,active,usec);}
 assert(glp_start(count_resolve,current));glr_enable(1);
 for(int sign=-1;sign<=1;sign+=2)for(int reverse=0;reverse<2;reverse++)for(int mode=0;mode<3;mode++)for(int env=0;env<2;env++)depth_scene(sign,reverse,mode,env);
 puts("R137 visibility and per-texel room depth PASS");gpu_window_release(h);gpu_color_release(h);glp_stop();free(h);p_SDL_DestroyRenderer(r);p_SDL_DestroyWindow(w);p_SDL_Quit();dlclose(lib);return 0;
}

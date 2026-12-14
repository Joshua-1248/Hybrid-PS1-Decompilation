#ifndef HYBRID_VERTICAL_COLLISION_H
#define HYBRID_VERTICAL_COLLISION_H
/* Original collision ABI 8005e444, room floor/ceiling surface IDs 4/5,
 * original ECD room list and player projectile initialization/update. */
static inline int pc_vert_ram(uint32_t p,unsigned n){return p>=0x80010000u&&p<=0x80200000u-n;}
static inline int pc_vert_entity(uint32_t p){return p>=0x800ee2d0u&&p<0x800ee34cu+233u*124u&&(p-0x800ee2d0u)%124u==0;}
static inline int pc_vert_abs(int x){return x<0?-x:x;}
static inline unsigned pc_vert_length(int dx,int dy,int dz){uint64_t n=(int64_t)dx*dx+(int64_t)dy*dy+(int64_t)dz*dz;unsigned a=0,b=65536;while(a+1<b){unsigned m=(a+b)/2;if((uint64_t)m*m<=n)a=m;else b=m;}return a;}
static inline int pc_vert_room(H*h,int index,uint32_t *out){
 if(!pc_vert_ram(h->r[28]+0x1924u,4))return 0;
 unsigned count=readmem(h,h->r[28]+0x1924u,4);if(index<0||(unsigned)index>=count||index>6000)return 0;
 uint32_t r=0x801575a0u+104u*(unsigned)index;if(!pc_vert_ram(r,104))return 0;*out=r;return 1;
}
/* Zero horizontal length: select the first intersected surface or eligible
 * entity in the current room, in actual Y order. Retain native result codes. */
static inline int pc_vertical_collision(H*h){
 if(!pc_attack_full_enabled()||h->irq_active||h->ldreg||h->pc!=0x8005e444u)return 0;
 unsigned ret=h->r[31],sp=h->r[29];if(ret!=0x8006081cu&&ret!=0x80061580u&&ret!=0x8006356cu)return 0;
 if(!pc_attack_frame(sp,0x48)||readmem(h,sp+0x1c,4)!=0x800ee2d0u||h->r[4]!=h->r[6]||h->r[5]!=h->r[7])return 0;
 int y0=(int32_t)readmem(h,sp+0x10,4),y1=(int32_t)readmem(h,sp+0x14,4),x=(int32_t)h->r[4],z=(int32_t)h->r[5];
 if(y0==y1||y0<-32768||y0>32767||y1<-65536||y1>65535||x<-32768||x>32767||z<-32768||z>32767)return 0;
 int roomid=(int32_t)readmem(h,sp+0x18,4);uint32_t room;if(!pc_vert_room(h,roomid,&room))return 0;
 uint32_t surface=readmem(h,sp+0x34,4),ri=readmem(h,sp+0x38,4),point=readmem(h,sp+0x3c,4),target=readmem(h,sp+0x44,4);
 if(!pc_vert_ram(surface,4)||!pc_vert_ram(ri,4)||!pc_vert_ram(point,6)||!pc_vert_ram(target,4))return 0;
 int floor=(int16_t)readmem(h,room+0x20,2),ceil=(int16_t)readmem(h,room+0x22,2);if(y0<ceil||y0>floor||ceil>floor)return 0;
 int down=y1>y0,edge=down?floor:ceil,limit=pc_vert_abs(y1-y0),dist=pc_vert_abs(edge-y0),result=0,hit=y1;uint32_t actor=0;
 if(dist<=limit){result=1;hit=edge;limit=dist;}
 if(readmem(h,sp+0x28,4)){
  unsigned mask=readmem(h,sp+0x30,4),owner=readmem(h,0x800ee2f4u,4);
  for(uint32_t e=readmem(h,room+0x60,4),n=0;e&&n<234&&pc_vert_entity(e);e=readmem(h,e+0x20,4),n++){
   uint32_t f=readmem(h,e+4,4);if(e==0x800ee2d0u||e==owner||!(f&mask)||(f&0x00800080u))continue;
   int dx=(int16_t)readmem(h,e+0x14,2)-x,dz=(int16_t)readmem(h,e+0x16,2)-z,r=(int16_t)readmem(h,e+0x1c,2);if(r<=0||(int64_t)dx*dx+(int64_t)dz*dz>(int64_t)r*r)continue;
   int bottom=(int16_t)readmem(h,e+0x18,2),top=bottom-(int16_t)readmem(h,e+0x56,2);if(top>bottom||(down?bottom<y0:top>y0))continue;
   int y=down?(top>y0?top:y0):(bottom<y0?bottom:y0);dist=pc_vert_abs(y-y0);if(dist>limit||(dist==limit&&result))continue;
   result=2;hit=y;limit=dist;actor=e;
  }
 }
 writemem(h,point,x,2);writemem(h,point+2,hit,2);writemem(h,point+4,z,2);writemem(h,ri,result?roomid:UINT32_MAX,4);writemem(h,surface,down?4:5,4);writemem(h,target,actor,4);
 h->r[2]=result;h->pc=ret;h->steps++;return 1;
}
/* Keep vertical actor hit point when native horizontal impact refinement runs. */
static inline int pc_vertical_actor_point(H*h){
 if(h->pc!=0x8005fd10u||!pc_attack_full_enabled()||h->irq_active||h->ldreg)return 0;
 int pitch=(int32_t)readmem(h,0x80156e7cu,4);if(pitch!=1024&&pitch!=-1024)return 0;
 unsigned ret=h->r[31],sp=h->r[29];if((ret!=0x80060888u&&ret!=0x800635d0u)||!pc_attack_frame(sp,0x20))return 0;
 uint32_t e=readmem(h,sp+0x14,4),point=readmem(h,sp+0x18,4),ri=readmem(h,sp+0x1c,4);if(!pc_vert_entity(e)||e==0x800ee2d0u||!pc_vert_ram(point,6)||!pc_vert_ram(ri,4))return 0;
 int bottom=(int16_t)readmem(h,e+0x18,2),height=(int16_t)readmem(h,e+0x56,2);if(height<=0)return 0;
 int y=(int32_t)h->r[6],top=bottom-height,lo=top+8,hi=bottom-8;if(lo>hi)lo=hi=top+height/2;
 if(y<lo)y=lo;if(y>hi)y=hi;
 int room=(int16_t)readmem(h,e+0x12,2);writemem(h,point,h->r[4],2);writemem(h,point+2,y,2);writemem(h,point+4,h->r[5],2);writemem(h,ri,room,4);h->r[2]=room;h->pc=ret;h->steps++;return 1;
}
static inline int pc_full_projectile_frame(H*h){uint32_t sp=h->r[29];if(!pc_attack_full_enabled()||!pc_attack_frame(sp,0x130)||readmem(h,sp+0x78,4)!=0x800ee2d0u)return 0;uint32_t ret=readmem(h,sp+0x10c,4);return ret==0x80024570u||ret==0x8002475cu;}
static inline int pc_vertical_projectile_launch(H*h){
 if(h->irq_active||h->ldreg||!pc_full_projectile_frame(h))return 0;
 uint32_t sp=h->r[29];
 if(h->pc==0x80061580u&&h->r[2]==1){int dx=(int16_t)readmem(h,sp+0x48,2)-(int32_t)h->r[30],dy=(int16_t)readmem(h,sp+0x4a,2)-(int32_t)readmem(h,sp+0x98,4),dz=(int16_t)readmem(h,sp+0x4c,2)-(int32_t)readmem(h,sp+0x90,4);unsigned d=pc_vert_length(dx,dy,dz);writemem(h,sp+0xa0,d,4);h->r[16]=h->r[2]=1;h->pc=0x800615b0u;h->steps++;return 1;}
 return 0;
}
/* The common projectile update has already integrated fixed-point XYZ and
 * saved the previous position. For a vertical player shot, sweep that exact
 * segment rather than running the native horizontal prediction (which
 * rejects zero projected distance). Preserve the scratchpad wrapper ABI and
 * the caller's original relink / impact / damage / blast dispatch. */
static inline int pc_vertical_projectile_sweep(H*h){
 if(h->pc!=0x800617f4u||h->r[31]!=0x8009d814u||h->ldreg||h->irq_active||!pc_attack_full_enabled())return 0;
 uint32_t e=h->r[4],out=h->r[5];
 if(!pc_vert_entity(e)||e==0x800ee2d0u||readmem(h,e+0x24,4)!=0x800ee2d0u||!pc_vert_ram(out,4)|| (out&3))return 0;
 if((int16_t)readmem(h,e+0x50,2)!=0||!(int16_t)readmem(h,e+0x4e,2))return 0;
 if(readmem(h,e+0x2c,4)!=readmem(h,e+0x38,4)||readmem(h,e+0x30,4)!=readmem(h,e+0x3c,4))return 0;
 int roomid=(int16_t)readmem(h,e+0x12,2);uint32_t room;if(!pc_vert_room(h,roomid,&room))return 0;
 int floor=(int16_t)readmem(h,room+0x20,2),ceil=(int16_t)readmem(h,room+0x22,2);if(ceil>floor)return 0;
 int64_t y0=(int32_t)readmem(h,e+0x40,4),y1=(int32_t)readmem(h,e+0x34,4);
 int64_t low=(int64_t)ceil*65536,high=(int64_t)floor*65536;
 int down=y1>y0;int64_t limit=llabs(y1-y0),edge=down?high:low,dist=llabs(edge-y0);
 uint32_t actor=0;int result=0;
 if(y0<low||y0>high){result=1;limit=0;}
 else if(y0!=y1&&dist<=limit){result=1;limit=dist;}
 int x=(int16_t)readmem(h,e+0x14,2),z=(int16_t)readmem(h,e+0x16,2),radius=(int16_t)readmem(h,e+0x1c,2);
 if(radius<0)return 0;
 /* Native projectile horizontal check uses separate X/Z radius bounds.
  * Its vertical interval expands the swept segment by projectile radius. */
 for(uint32_t a=readmem(h,room+0x60,4),n=0;a&&n<234&&pc_vert_entity(a);a=readmem(h,a+0x20,4),n++){
  uint32_t f=readmem(h,a+4,4);if(a==e||a==0x800ee2d0u||(f&0x00800090u)!=16u)continue;
  int r=(int16_t)readmem(h,a+0x1c,2),height=(int16_t)readmem(h,a+0x56,2);if(r<0||height<=0)continue;
  int dx=(int16_t)readmem(h,a+0x14,2)-x,dz=(int16_t)readmem(h,a+0x16,2)-z;
  if(pc_vert_abs(dx)>radius+r||pc_vert_abs(dz)>radius+r)continue;
  int bottom=(int16_t)readmem(h,a+0x18,2);int64_t top=(int64_t)(bottom-height-radius)*65536,bot=(int64_t)(bottom+radius)*65536;
  if(down?bot<y0:top>y0)continue;
  int64_t y=down?(top>y0?top:y0):(bot<y0?bot:y0);dist=llabs(y-y0);
  if(dist>limit||(dist==limit&&result))continue;
  result=1;actor=a;limit=dist;
 }
 writemem(h,out,actor,4);h->r[2]=result;h->pc=h->r[31];h->steps++;return 1;
}
#endif

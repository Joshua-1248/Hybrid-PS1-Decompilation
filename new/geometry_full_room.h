#ifndef HYBRID_GEOMETRY_FULL_ROOM_H
#define HYBRID_GEOMETRY_FULL_ROOM_H
/* R136: optional extreme-pitch room submission. The original room traversal,
 * surface selection (including sky), material and OT stay authoritative.
 * Replace only the yaw-space tile rejection/subdivision for these callsites.
 * Camera-space clipping is deferred to the GP0 consumer. */
static int full_room_range(uint32_t a,unsigned n){
 return near_guest_range(a,n)||(a>=0x1f800000u&&a<=0x1f800400u-n);
}
static int full_room_active(H*h){
 if(!pc_true_3d||!(pc_options&PC_WINDOW_3D)||h->boot_phase||h->irq_active||h->ldreg||h->stopped)return 0;
 int32_t pitch=(int32_t)readmem(h,0x8009e7b8u,4);
 return pitch>=-pc_pitch_limit()&&pitch<=pc_pitch_limit();
}
static int full_room_project(H*h,uint32_t verts,PCVertex out[4],int depth[4]){
 unsigned focal=(uint16_t)h->gte_ctrl[26];
 if(!focal||!full_room_range(verts,32)||(verts&3))return 0;
 double ox=(int32_t)h->gte_ctrl[24]/65536.0,oy=(int32_t)h->gte_ctrl[25]/65536.0;
 for(unsigned i=0;i<4;i++){
  int v[3];for(unsigned k=0;k<3;k++)v[k]=(int16_t)readmem(h,verts+8*i+2*k,2);
  double q[3];for(unsigned j=0;j<3;j++){
   int64_t sum=(int64_t)(int32_t)h->gte_ctrl[5+j]*4096;
   for(unsigned k=0;k<3;k++){unsigned m=j*3+k;sum+=(int64_t)(int16_t)(h->gte_ctrl[m/2]>>(16*(m&1)))*v[k];}
   q[j]=sum/4096.0;if(q[j]<-65535||q[j]>65535)return 0;
  }
  depth[i]=near_color_clamp((int)q[2],0,2048);
  out[i]=(PCVertex){q[0]*focal+ox*q[2],q[1]*focal+oy*q[2],PC_GEOMETRY_NEAR_Z_BASE+q[2],0};
 }
 return 1;
}
static int full_room_caller(uint32_t ra,int tex){
 if(tex)return ra==0x800313e0u||ra==0x80031458u||ra==0x8003190cu||ra==0x80031adcu||ra==0x80031d28u||ra==0x80031f20u;
 return ra==0x800308a4u||ra==0x800308dcu||ra==0x80030a94u||ra==0x80030b70u;
}
static int full_room_emit(H*h,int tex){
 uint32_t *r=h->r,verts=r[4],uv=r[6],ra=r[31];
 if(r[5]||!full_room_caller(ra,tex)||!full_room_range(verts,32)||(tex&&(!full_room_range(uv,4)||!near_guest_range(r[28]+0x191cu,2)||(r[28]&1))))return 0;
 PCVertex q[4];int depth[4];if(!full_room_project(h,verts,q,depth))return 0;
 /* Entirely outside the positive camera half-space: no packet. A crossing
  * must be submitted even when all four unrotated forward depths are <0. */
 int front=0;for(unsigned i=0;i<4;i++)front+=q[i].invz-PC_GEOMETRY_NEAR_Z_BASE>=1.0;
 if(!front){r[2]=(uint32_t)(int32_t)(int16_t)readmem(h,verts+28,2);h->steps++;h->pc=ra;return 1;}
 uint32_t p=readmem(h,0x8009e888u,4),end=readmem(h,0x8009e860u,4),ot=readmem(h,0x8009e78cu,4),size=tex?52:24;
 if(!near_guest_range(p,size)||!near_guest_range(ot,132)||((p|ot)&3)||p>end||end-p<size||code_overlap(p&0x1fffffffu,size)||code_overlap((ot+128)&0x1fffffffu,4)||(p<ot+132&&ot+128<p+size)||(p<verts+32&&verts<p+size)||(tex&&p<uv+4&&uv<p+size))return 0;
 uint32_t old=readmem(h,ot+128,4),header=((tex?12u:5u)<<24)|(old&0xffffffu);
 uint32_t rgb=readmem(h,0x8009e84cu,4),clut=0,page=0,u=0,v=0,du=0,dv=0;
 if(tex){clut=readmem(h,0x8009e972u,2);page=readmem(h,r[28]+0x191cu,2);u=readmem(h,uv,1);v=readmem(h,uv+1,1);du=readmem(h,uv+2,1);dv=readmem(h,uv+3,1);}
 /* Do not leave saturated SXY words that could draw a distorted polygon if
  * metadata is lost. Retain original command kind, UV endpoints and OT. */
 h->at=0;
 if(tex){for(unsigned i=0;i<4;i++){
  writemem(h,p+4+12*i,near_room_color(h,rgb,depth[i])|(i?0:0x3e000000u),4);
  writemem(h,p+8+12*i,0,4);
  writemem(h,p+12+12*i,((u+(i&1?du:0))&255)|(((v+(i&2?dv:0))&255)<<8)|((i==0?clut:i==1?page:0)<<16),4);
 }}else{writemem(h,p+4,0x28000000u,4);for(unsigned i=0;i<4;i++)writemem(h,p+8+4*i,0,4);}
 writemem(h,p,header,4);writemem(h,0x8009e888u,p+size,4);r[2]=(old&0xff000000u)|(p&0xffffffu);writemem(h,ot+128,r[2],4);
 if(h->stopped)return 0;
 for(unsigned i=0;i<4;i++)near_tag(h,p+8+i*(tex?12:4),q[i]);
 near_tag(h,p,(PCVertex){1,0,PC_GEOMETRY_FULL_ROOM_LINK,header});
 /* Host enhanced submission has no historical instruction-equivalence claim.
  * Charge a bounded original-leaf-sized cost, not the removed recursion. */
 h->steps+=tex?150:48;h->pc=ra;return 1;
}
/* R137: replace the original horizontal wedge rejection at 80065bfc.
 * The upstream PVS, current room exception, distance classification and room
 * list capacity/order remain retail. Only reject if ALL eight corners of a
 * conservative room bound lie outside one camera-space plane. Use the full
 * view matrix saved by 8002f7f4, not the temporary GTE yaw/lighting state.
 * Include the four wall-band height endpoints in the vertical bound. */
static int full_room_visible(H*h,uint32_t room){
 const uint32_t view=0x801014c8u;
 int32_t cx=(int16_t)readmem(h,0x8009e8c4u,2),cy=(int16_t)readmem(h,0x8009e8c6u,2),cz=(int16_t)readmem(h,0x8009e8cau,2);
 int y0=(int16_t)readmem(h,room+32,2),y1=(int16_t)readmem(h,room+34,2);
 int low=y0<y1?y0:y1,high=y0>y1?y0:y1;
 for(unsigned i=0;i<4;i++)for(unsigned j=2;j<=6;j+=4){int y=(int16_t)readmem(h,room+8*i+j,2);if(y<low)low=y;if(y>high)high=y;}
 int mat[9];for(unsigned i=0;i<9;i++)mat[i]=(int16_t)readmem(h,view+2*i,2);
 /* A missing/uninitialized view is not grounds for rejection. */
 int64_t norm=0;for(unsigned i=6;i<9;i++)norm+=(int64_t)mat[i]*mat[i];
 unsigned focal=(uint16_t)h->gte_ctrl[26];if(norm<15000000||norm>19000000||!focal)return 1;
 unsigned outside=31;
 for(unsigned i=0;i<4;i++)for(unsigned j=0;j<2;j++){
  int32_t v[3]={(int16_t)readmem(h,room+8*i,2)-cx,(j?high:low)-cy,(int16_t)readmem(h,room+8*i+4,2)-cz};
  int64_t q[3];for(unsigned k=0;k<3;k++){q[k]=(int64_t)(int32_t)readmem(h,view+20+4*k,4)*4096;for(unsigned l=0;l<3;l++)q[k]+=(int64_t)mat[3*k+l]*v[l];}
  /* Generous symmetric guard encompasses the entire retail 320x240 view
   * and tolerates projection-centre changes. Never reject at a corner tie. */
  unsigned flags=(q[2]<4096?1u:0u)|(q[0]*focal+320*q[2]<0?2u:0u)|(320*q[2]-q[0]*focal<0?4u:0u)|(q[1]*focal+256*q[2]<0?8u:0u)|(256*q[2]-q[1]*focal<0?16u:0u);
  outside&=flags;if(!outside)return 1;
 }
 return !outside;
}
static int full_room_list_route(H*h){
 uint32_t*r=h->r,room=r[16],list=r[19];
 if(h->limit-h->steps<4||!near_guest_range(room,104)||!near_guest_range(list,2)||!near_guest_range(r[28]+0x1924u,4)||(room&3)||(list&1))return 0;
 uint32_t count=readmem(h,r[28]+0x1924u,4);int index=(int16_t)readmem(h,list,2);
 if(index<0||(unsigned)index>=count||room!=0x801575a0u+104u*(unsigned)index)return 0;
 r[2]=(uint32_t)index;r[6]=room;h->steps+=4;
 h->pc=(r[2]==r[30]||full_room_visible(h,room))?0x80065decu:0x80065facu;
 return 1;
}
/* The retail corner loop projects (worldX-cameraX,0,worldZ-cameraZ)
 * with 801014c8 and keeps only X/Z. At +/-90 degrees that destroys one
 * horizontal axis BEFORE the pitch-only matrix at 800307a0 is applied.
 * 8002f7f4 already constructs the correct yaw-only matrix at 80101838.
 * Substitute only that matrix for this exact setup block; retain the
 * original grid, lighting, material, subdivision and pitch stages. */
static int full_room_yaw_setup(H*h){
 if(h->limit-h->steps<20)return 0;
 uint32_t*r=h->r;const uint32_t pc=0x80030670u;
 r[15]=0x80101838u;
 static const unsigned slots[]={16,20,36,40,44};uint32_t words[5];
 for(unsigned i=0;i<5;i++){words[i]=readmem(h,r[15]+4*i,4);h->at=pc+slots[i];gte_write(h,i,1,words[i]);}
 r[12]=words[2];r[13]=words[3];r[14]=words[4];
 r[17]=0;r[8]=0x1f80008cu;r[7]=0x1f8000f4u;r[6]=0x1f800000u;r[5]=r[18];
 h->at=pc+76;h->steps+=20;h->pc=0x800306c0u;return 1;
}
static int pc_full_room_route(H*h){
 uint32_t next=0;
 switch(h->pc){
 case 0x8003138c:next=0x800313b0;break; /* floor: height check already passed */
 case 0x800313f8:next=0x80031428;break; /* ceiling: sky texture exclusion already passed */
 case 0x800318e0:next=0x800318f8;break;
 case 0x80031ab0:next=0x80031ac8;break;
 case 0x80031cfc:next=0x80031d14;break;
 case 0x80031ef4:next=0x80031f0c;break;
 case 0x80030670:case 0x80065bfc:case 0x8003213c:case 0x80032610:break;
 default:return 0;
 }
 if(!full_room_active(h))return 0;
 if(h->pc==0x80030670u)return full_room_yaw_setup(h);
 if(h->pc==0x80065bfcu)return full_room_list_route(h);
 if(next){h->pc=next;h->steps++;return 1;}
 if(h->limit-h->steps<150)return 0;
 return full_room_emit(h,h->pc==0x80032610u);
}
#endif

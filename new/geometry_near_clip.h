#ifndef HYBRID_GEOMETRY_NEAR_CLIP_H
#define HYBRID_GEOMETRY_NEAR_CLIP_H
/* R83: only JP room GT4 leaf's explicit depth-reject branch. Reuse its
 * already reserved 52-byte packet; the zero SXY words are a fail-closed
 * degenerate quad if host metadata is unavailable or the option is off. */
static int near_guest_range(uint32_t a,unsigned n){
 return a>=0x80000000u && a<=0x80200000u-n;
}
static void near_tag(H*h,uint32_t a,PCVertex v){
 uint32_t p=a&0x1fffffffu;
 vertex_put(h,p,v);
}
static int near_color_clamp(int64_t n,int lo,int hi){return n<lo?lo:n>hi?hi:(int)n;}
static uint32_t near_room_color(H*h,uint32_t rgb,int z){
 int depth=z*2;
 if(pc_fog_distance==5)depth=0;
 else if(pc_fog_distance>1)depth=near_color_clamp(depth/pc_fog_distance,0,4096);
 else if(pc_draw_distance>1&&depth>4096)depth=4096;
 depth=(int16_t)depth;
 uint32_t color=0;
 for(unsigned i=0;i<3;i++){
  int c=(rgb>>(8*i))&255;
  int d=near_color_clamp((int64_t)(int32_t)h->gte_ctrl[21+i]-c*16,-32768,32767);
  int v=near_color_clamp(((int64_t)c*65536+(int64_t)d*depth)>>16,0,255);
  color|=(uint32_t)v<<(8*i);
 }
 return color;
}
/* Common camera-space projection for authenticated original room leaves. */
static int near_room_project(H*h,uint32_t verts,PCVertex projected[4],int *depth,double *near_plane_z,int flat_near_recovery){
 double focal=(uint16_t)h->gte_ctrl[26];
 if(focal<1)return 0;
 double nearz=(unsigned)focal/2+1,ox=(int32_t)h->gte_ctrl[24]/65536.0,oy=(int32_t)h->gte_ctrl[25]/65536.0;
 int front=0,behind=0;
 for(int i=0;i<4;i++){
  int v[3];for(int j=0;j<3;j++)v[j]=(int16_t)readmem(h,verts+i*8+j*2,2);
  if(depth)depth[i]=v[2];
  double q[3];
  for(int j=0;j<3;j++){
   int64_t sum=(int64_t)(int32_t)h->gte_ctrl[5+j]*4096;
   for(int k=0;k<3;k++){unsigned m=j*3+k;sum+=(int64_t)(int16_t)(h->gte_ctrl[m/2]>>(16*(m&1)))*v[k];}
   q[j]=sum/4096.0;
   if(q[j]<-65535||q[j]>65535)return 0;
  }
  front+=q[2]>=nearz;behind+=q[2]<(flat_near_recovery?nearz:0);
  projected[i]=(PCVertex){q[0]*focal+ox*q[2],q[1]*focal+oy*q[2],PC_GEOMETRY_NEAR_Z_BASE+q[2],0};
 }
 /* Textured rejected leaves still require a genuine camera-plane crossing.
  * Already submitted flat leaves must clip every sub-near vertex, including
  * positive depths that caused the original perspective divider to saturate. */
 if(flat_near_recovery ? !behind : !(front&&behind))return 0;
 *near_plane_z=nearz;return 1;
}
static int pc_near_room_recover(H*h){
 if(!(pc_options&PC_GEOMETRY_CRACK_FIX)||h->pc!=0x80032d58u||h->irq_active||h->boot_phase||h->ldreg)return 0;
 if(h->at!=0x80032bd8u&&h->at!=0x80032d54u)return 0;
 uint32_t p=h->r[7],verts=h->r[18],uv=h->r[6];
 if(!near_guest_range(p,52)||!near_guest_range(verts,32)||!near_guest_range(uv,4)||
    !near_guest_range(h->r[28]+0x191cu,2) || ((p|verts)&3u) || (h->r[28]&1u) || code_overlap(p&0x1fffffffu,52))return 0;
 if(readmem(h,0x8009e888u,4)!=p+52)return 0;
 uint32_t ot=readmem(h,0x8009e78cu,4);
 if(!near_guest_range(ot,132)||(ot&3u)||code_overlap((ot+128)&0x1fffffffu,4)||
    (ot+128>=p&&ot+128<p+52))return 0;
 PCVertex projected[4];int depth[4];double nearz;
 if(!near_room_project(h,verts,projected,depth,&nearz,0))return 0;
 uint32_t rgb=readmem(h,0x8009e84cu,4);
 unsigned u=readmem(h,uv,1),v=readmem(h,uv+1,1),du=readmem(h,uv+2,1),dv=readmem(h,uv+3,1);
 uint32_t old=readmem(h,ot+128,4),header=0x0c000000|(old&0xffffffu);
 uint32_t clut=readmem(h,0x8009e972u,2),page=readmem(h,h->r[28]+0x191cu,2);
 for(unsigned i=0;i<4;i++){
  uint32_t c=near_room_color(h,rgb,depth[i]);
  writemem(h,p+4+i*12,c|(i?0:0x3e000000u),4);
  writemem(h,p+8+i*12,0,4);
  writemem(h,p+12+i*12,((u+(i==1||i==3?du:0))&255)|(((v+(i>=2?dv:0))&255)<<8)|((i==0?clut:i==1?page:0)<<16),4);
 }
 writemem(h,p,header,4);writemem(h,ot+128,(old&0xff000000u)|(p&0xffffffu),4);
 if(h->stopped)return 0;
 for(unsigned i=0;i<4;i++)near_tag(h,p+8+i*12,projected[i]);
 near_tag(h,p,(PCVertex){nearz,0,PC_GEOMETRY_NEAR_LINK,header});
 h->pc=0x80032db4u;return 1;
}
/* JP flat subdivision leaf links a black F4 even when a corner is behind
 * the camera. Replace only the four SXY words of that authenticated leaf,
 * keeping its original allocation, header, OT link and GTE state intact.
 * Entirely behind-camera flat leaves are also clipped out; the original
 * textured rejection path continues to require a genuine crossing. */
static void pc_near_flat_link(H*h,uint32_t p,uint32_t header,unsigned n){
 if(!(pc_options&PC_GEOMETRY_CRACK_FIX)||h->at!=0x800325dcu||n!=4||
    h->irq_active||h->boot_phase||h->stopped||h->ldreg||p!=h->r[4]||
    header>>24!=5)return;
 uint32_t verts=h->r[17],ot=h->r[5];
 if(!near_guest_range(p,24)||!near_guest_range(verts,32)||!near_guest_range(ot,132)||
    ((p|verts|ot)&3u)||code_overlap(p&0x1fffffffu,24)||
    (p<verts+32&&verts<p+24)||(p<ot+132&&ot+128<p+24)||
    readmem(h,0x8009e888u,4)!=p+24||readmem(h,0x8009e78cu,4)!=ot||
    (readmem(h,ot+128,4)&0xffffffu)!=(header&0xffffffu)||
    readmem(h,p+4,4)!=0x28000000u)return;
 PCVertex projected[4];double nearz;
 if(!near_room_project(h,verts,projected,NULL,&nearz,1))return;
 for(unsigned i=0;i<4;i++){
  writemem(h,p+8+i*4,0,4);
  near_tag(h,p+8+i*4,projected[i]);
 }
 near_tag(h,p,(PCVertex){nearz,0,PC_GEOMETRY_NEAR_LINK,header});
}
/* Direct F4 writer 0x8003207c: the vertex pointer is still live at its
 * final SXY store, but is replaced by the OT pointer before header link.
 * Capture only there, and authenticate the completed packet separately. */
static int pc_near_direct_flat_capture(H*h,uint32_t a,unsigned reg){
 if(!(pc_options&PC_GEOMETRY_CRACK_FIX)||h->at!=0x800320f4u||reg!=14||
    h->boot_phase||h->irq_active||h->stopped||h->ldreg)return 0;
 uint32_t p=h->r[5],verts=h->r[4]-24u;
 if(!near_guest_range(p,24)||!near_guest_range(verts,32)||((p|verts)&3u)||
    a!=p+20||code_overlap(p&0x1fffffffu,24)||(p<verts+32&&verts<p+24)||
    readmem(h,0x8009e888u,4)!=p+24||readmem(h,p,4)>>24!=5||
    readmem(h,p+4,4)!=0x28000000u)return 0;
 uint32_t ot=readmem(h,0x8009e78cu,4);
 if(!near_guest_range(ot,132)||(ot&3u)||code_overlap((ot+128)&0x1fffffffu,4)||
    (p<ot+132&&ot+128<p+24))return 0;
 PCVertex projected[4];double nearz;
 if(!near_room_project(h,verts,projected,NULL,&nearz,1))return 0;
 for(unsigned i=0;i<4;i++){
  writemem(h,p+8+i*4,0,4);
  near_tag(h,p+8+i*4,projected[i]);
 }
 return !h->stopped;
}
static void pc_near_direct_flat_link(H*h,uint32_t p,uint32_t header,unsigned n){
 if(!(pc_options&PC_GEOMETRY_CRACK_FIX)||h->at!=0x80032120u||n!=4||
    h->irq_active||h->boot_phase||h->stopped||h->ldreg||p!=h->r[5]||header>>24!=5)return;
 uint32_t ot=h->r[4];
 if(!near_guest_range(p,24)||!near_guest_range(ot,132)||((p|ot)&3u)||
    (p<ot+132&&ot+128<p+24)||readmem(h,0x8009e888u,4)!=p+24||
    readmem(h,0x8009e78cu,4)!=ot||
    (readmem(h,ot+128,4)&0xffffffu)!=(header&0xffffffu)||
    readmem(h,p+4,4)!=0x28000000u)return;
 unsigned focal=(uint16_t)h->gte_ctrl[26];if(!focal)return;
 double nearz=focal/2+1;int below=0;
 for(unsigned i=0;i<4;i++){
  uint32_t a=p+8+i*4;
  if(readmem(h,a,4)!=0)return;
  PCVertex v=pc_vertex_read(h,a,0);double z=v.invz-PC_GEOMETRY_NEAR_Z_BASE;
  if(!(z>=-65535&&z<=65535))return;
  below+=z<nearz;
 }
 if(!below)return;
 near_tag(h,p,(PCVertex){nearz,0,PC_GEOMETRY_NEAR_LINK,header});
}
#endif

#ifndef HYBRID_GEOMETRY_NEAR_RASTER_H
#define HYBRID_GEOMETRY_NEAR_RASTER_H
/* Clip each original GT4 constituent triangle in homogeneous screen space.
 * Preserve the diagonal, interpolate UV/color before division, and bound the
 * work against a generous screen guard before handing it to the rasterizer. */
#include "geometry_clip_planes.h"
static int near_decode(Vtx v,NearVertex*out){
 PCVertex p=v.projected;double z=p.invz-PC_GEOMETRY_NEAR_Z_BASE;
 if(!(z>=-65535&&z<=65535&&p.x>=-1e11&&p.x<=1e11&&p.y>=-1e11&&p.y<=1e11&&p.word==0))return 0;
 *out=(NearVertex){p.x,p.y,z,v.r,v.g,v.b,v.u,v.v};return 1;
}
static Vtx near_screen(H*h,NearVertex a){
 double x=a.x/a.z,y=a.y/a.z;
 /* floor, including negative coordinates (no host libm dependency). */
 int ix=(int)x,iy=(int)y;if(ix>x)ix--;if(iy>y)iy--;
 Vtx v={.x=ix+off_x(h),.y=iy+off_y(h),.r=clamp255((int)(a.r+.5)),.g=clamp255((int)(a.g+.5)),.b=clamp255((int)(a.b+.5)),.u=clamp255((int)(a.u+.5)),.v=clamp255((int)(a.v+.5)),.projected={x,y,1/a.z,0},.raw_safe=1,.fu=(int32_t)((a.u<0?0:a.u>255?255:a.u)*65536.0+.5),.fv=(int32_t)((a.v<0?0:a.v>255?255:a.v)*65536.0+.5)};
 return v;
}
/* R136 room triangles use the actual draw rectangle (relative to GP0 offset),
 * not the PS1 divider saturation plane. Clip before perspective division. */
static NearClip full_room_planes(H*h){
 return (NearClip){1.0,clip_x0(h)-off_x(h),clip_x1(h)+1-off_x(h),
                  clip_y0(h)-off_y(h),clip_y1(h)+1-off_y(h),0};
}
static void draw_clipped_triangle(H*h,const Mode*m,const NearClip*planes,NearVertex a,NearVertex b,NearVertex c){
 NearVertex in[3]={a,b,c},out[10];int n=near_clip_triangle(planes,in,out,NULL);
 if(n<3)return;
 Vtx first=near_screen(h,out[0]),previous=near_screen(h,out[1]);
 for(int i=2;i<n;i++){
  Vtx next=near_screen(h,out[i]);triangle(h,m,first,previous,next);previous=next;
 }
}
static void full_room_triangle(H*h,const Mode*m,NearVertex a,NearVertex b,NearVertex c){
 NearClip planes=full_room_planes(h);draw_clipped_triangle(h,m,&planes,a,b,c);
}
/* All-in quads share two vertices: project them once, retaining the exact
 * original diagonal and triangle submission order. Partial quads still
 * clip each constituent independently (essential for texture interpolation). */
static void full_room_quad(H*h,const Mode*m,const NearVertex q[4]){
 NearClip planes=full_room_planes(h);
 unsigned a=near_outcode(&planes,q[0]),b=near_outcode(&planes,q[1]),
          c=near_outcode(&planes,q[2]),d=near_outcode(&planes,q[3]);
 if(a&b&c&d)return;
 if(!(a|b|c|d)){
  Vtx v[4];for(int i=0;i<4;i++)v[i]=near_screen(h,q[i]);
  triangle(h,m,v[0],v[1],v[2]);triangle(h,m,v[1],v[2],v[3]);return;
 }
 draw_clipped_triangle(h,m,&planes,q[0],q[1],q[2]);
 draw_clipped_triangle(h,m,&planes,q[1],q[2],q[3]);
}
static void full_room_polygon(H*h,Mode*m,Vtx*v){
 if(!pc_true_3d||!(pc_options&PC_WINDOW_3D))return;
 NearVertex q[4];for(int i=0;i<4;i++)if(!near_decode(v[i],q+i))return;
 m->room3d=1;m->world=1;m->true3d=glr_active();
 /* R137: semi-enabled textured rooms use per-texel depth. Opaque texels
  * write depth; zero texels do not draw; STP texels blend without writing Z. */
 full_room_quad(h,m,q);
}
static void near_triangle(H*h,const Mode*m,NearVertex a,NearVertex b,NearVertex c,double z){
 NearClip planes={z,-4096,4096,-4096,4096,1};
 draw_clipped_triangle(h,m,&planes,a,b,c);
}
static void near_polygon(H*h,Mode*m,Vtx*v,PCVertex link){
 if(!(pc_options&PC_GEOMETRY_CRACK_FIX)||!(link.x>=1&&link.x<=32769))return;
 NearVertex q[4];for(int i=0;i<4;i++)if(!near_decode(v[i],q+i))return;
 m->world=1;m->near_recovered=1;
 near_triangle(h,m,q[0],q[1],q[2],link.x);
 near_triangle(h,m,q[1],q[2],q[3],link.x);
}
/* Model packet already linked by the original writer. Recover only when
 * every vertex has trustworthy depth, with an actual near-plane crossing
 * (or entirely behind). Saturated front tags lack depth, so fail closed
 * to the prior renderer in that case. Keep original ordering and UVs. */
static int near_model_polygon(H*h,Mode*m,Vtx*v,int nv){
 int full=pc_full_model_clip()&&m->model;
 if(!full&&(!(pc_options&PC_GEOMETRY_CRACK_FIX)||!m->world||(m->semi&&!m->textured)))return 0;
 unsigned focal=0;int special=0;double nearz=0;
 for(int i=0;i<nv;i++){
  double z;unsigned f;
  if(pc_model_near_decode(v[i].projected.invz,&z,&f)){
   if(focal&&f!=focal)return 0;
   focal=f;special++;
  }
 }
 if(!special)return 0;
 nearz=full?1.0:focal/2+1;NearVertex q[4];
 for(int i=0;i<nv;i++){
  PCVertex p=v[i].projected;double z,x,y;unsigned f;
  if(pc_model_near_decode(p.invz,&z,&f)){if(f!=focal)return 0;x=p.x;y=p.y;}
  else if(p.invz>0){z=1/p.invz;x=p.x*z;y=p.y*z;}
  else return 0;
  if(!(z>=-65535&&z<=65535&&x>=-1e11&&x<=1e11&&y>=-1e11&&y<=1e11))return 0;
  q[i]=(NearVertex){x,y,z,v[i].r,v[i].g,v[i].b,v[i].u,v[i].v};
 }
 /* All vertices below the near plane must also be clipped (including
  * positive depths). Do not fall back to the saturated retail packet. */
 gl_dma_flush(h);high_dma_pair_flush(h);
 if(full){
  m->room3d=1;m->world=1;m->true3d=glr_active();
  if(nv==4)full_room_quad(h,m,q);
  else full_room_triangle(h,m,q[0],q[1],q[2]);
 }else{
  m->near_recovered=1;
  near_triangle(h,m,q[0],q[1],q[2],nearz);
  if(nv==4)near_triangle(h,m,q[1],q[2],q[3],nearz);
 }
 return 1;
}
#endif

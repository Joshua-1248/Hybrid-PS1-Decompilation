typedef struct { short x; short pad; short z; } Point;
typedef struct { short x,z; } Vertex;
extern Vertex vertices[];
extern short vertex_count __asm__("5340($gp)");
extern int xbuild_80044560(int,int,short,short);
void auto_trap_80021fdc(Point *p,Point *q,int idx,int x,int z,int *outx,int *outz){
 short next=idx+1;
 unsigned short vx=vertices[idx].x, vz=vertices[idx].z;
 int dx,dz,ex,ez,a,b,t;
 if(next==vertex_count)next=0;
 dx=q->x-p->x; dz=q->z-p->z;
 ex=vertices[next].x;ez=vertices[next].z;
 a=dx*((short)vz-p->z)-dz*((short)vx-p->x);
 b=dz*(ex-(short)vx)-dx*(ez-(short)vz);
 while(1){if(a<0){if(-a<=0x20000)break;}else if(a<=0x20000)break;a>>=1;b>>=1;}
 t=a<<10; if(!b){
  if(xbuild_80044560(x,z,vertices[idx].x,vertices[idx].z)<xbuild_80044560(x,z,vertices[next].x,vertices[next].z)){
   *outx=vertices[idx].x;*outz=vertices[idx].z;
  }else{*outx=vertices[next].x;*outz=vertices[next].z;}
  return;
 }
 t=t/b;*outx=(short)vx+(((ex-(short)vx)*t)>>10);*outz=(short)vz+(((ez-(short)vz)*t)>>10);
}

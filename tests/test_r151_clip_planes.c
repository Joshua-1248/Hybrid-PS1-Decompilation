/* R150's literal ordered clipper, compared against the shared R151 helper.
 * Test vertex attributes before perspective division, including UV/color. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <time.h>
#include "geometry_clip_planes.h"
static double old_distance(const NearClip*p,NearVertex a,int k){
 if(p->legacy)switch(k){case 0:return a.z-p->z;case 1:return a.x+4096*a.z;case 2:return 4096*a.z-a.x;case 3:return a.y+4096*a.z;default:return 4096*a.z-a.y;}
 switch(k){case 0:return a.z-1.0;case 1:return a.x-p->left*a.z;case 2:return p->right*a.z-a.x;case 3:return a.y-p->top*a.z;default:return p->bottom*a.z-a.y;}
}
static int old(const NearClip*p,const NearVertex v[3],NearVertex result[10],NearClipStats*s){
 NearVertex buf[2][10];memcpy(buf[0],v,3*sizeof *v);int n=3;
 for(int k=0;k<5;k++){
  NearVertex*in=buf[k&1],*out=buf[1-(k&1)];int count=0;
  for(int i=0;i<n;i++){
   NearVertex a=in[i],b=in[(i+1)%n];double da=old_distance(p,a,k),db=old_distance(p,b,k);s->eval+=2;
   if(da>=0){if(count>=10)return 0;out[count++]=a;}
   if((da<0&&db>0)||(da>0&&db<0)){if(count>=10)return 0;out[count++]=da<0?near_mix(a,b,da/(da-db)):near_mix(b,a,db/(db-da));}
  }
  s->passes++;s->copies+=count;n=count;if(n<3)return 0;
 }
 memcpy(result,buf[1],n*sizeof *result);s->copies+=n;return n;
}
static uint32_t state=0x151abc99;
static unsigned random_u(void){state=1664525u*state+1013904223u;return state>>8;}
static double randrange(int n){return ((int)(random_u()%(2*n+1))-n)/8.0;}
int main(void){
 uint64_t total=0,visible=0,inside=0,partial=0,rejected=0,old_e=0,new_e=0,old_p=0,new_p=0,old_c=0,new_c=0;
 for(int legacy=0;legacy<2;legacy++)for(int mode=0;mode<5;mode++)for(int i=0;i<20000;i++){
  int ox=(int)(random_u()%2048)-1024,oy=(int)(random_u()%2048)-1024;
  NearClip p=legacy?(NearClip){1+random_u()%32769,-4096,4096,-4096,4096,1}:(NearClip){1,32-ox,641-ox,16-oy,481-oy,0};
  NearVertex v[3];for(int j=0;j<3;j++){
   double z=mode==0?p.z+1+random_u()%8192:mode==1?p.z-1-random_u()%1024:mode==2?p.z+randrange(8192):p.z+1+random_u()%8192;
   double x,y;if(mode==0){x=(p.left+(p.right-p.left)*(random_u()%1025)/1024.0)*z;y=(p.top+(p.bottom-p.top)*(random_u()%1025)/1024.0)*z;}else if(mode==3){x=(p.right+1+random_u()%200)*z;y=randrange(4096)*z;}else if(mode==4){x=(j==0?p.left:j==1?p.right:(p.left+p.right)/2)*z;y=(j==0?p.top:j==1?p.bottom:(p.top+p.bottom)/2)*z;}else{x=randrange(81920)*z;y=randrange(81920)*z;}
   v[j]=(NearVertex){x,y,z,random_u()%256,random_u()%256,random_u()%256,random_u()%256,random_u()%256};
  }
  NearVertex a[10],b[10];NearClipStats sa={0},sb={0};int na=old(&p,v,a,&sa),nb=near_clip_triangle(&p,v,b,&sb);
  assert(na==nb);if(na)assert(!memcmp(a,b,na*sizeof *a));
  unsigned flags=near_outcode(&p,v[0])|near_outcode(&p,v[1])|near_outcode(&p,v[2]);
  if(!flags){assert(na==3&&!memcmp(v,b,3*sizeof *v));inside++;}else if(na)partial++;else rejected++;
  total++;visible+=na>0;old_e+=sa.eval;new_e+=sb.eval;old_p+=sa.passes;new_p+=sb.passes;old_c+=sa.copies;new_c+=sb.copies;
 }
 assert(inside&&partial&&rejected&&new_e<old_e&&new_p<old_p&&new_c<old_c);
 printf("PASS %llu exact ordered triangle clip comparisons: %llu inside, %llu partial, %llu rejected (%llu visible)\n",(unsigned long long)total,(unsigned long long)inside,(unsigned long long)partial,(unsigned long long)rejected,(unsigned long long)visible);
 printf("plane evaluations %llu -> %llu; clip passes %llu -> %llu; output vertex copies %llu -> %llu\n",(unsigned long long)old_e,(unsigned long long)new_e,(unsigned long long)old_p,(unsigned long long)new_p,(unsigned long long)old_c,(unsigned long long)new_c);
 return 0;
}

/* R125: shared wall edge step and strip setup. Original trap and delayed
 * load exits retained in AOT. No external code incorporated. */
#define WS 0x1f800000u
static const uint32_t wallgrid_pc[]={0x80031560,0x80031568,0x80031580,0x800315c0,0x800315d8,0x800315fc,0x80031608,0x80031614,0x80031658,0x80031664,0x80031680,0x8003168c,0x80031698,0x800316dc,0x800316ec,0x800317f4,0x80031804,0x800319d4,0x80031c20,0x80031e18};
static const unsigned wallgrid_n[]={2,4,16,6,8,3,2,17,3,6,3,2,17,4,7,4,14,14,14,14};
static uint64_t wallgrid_hits[20];
void native_room_wall_grid_stats(uint64_t counts[20]){memcpy(counts,wallgrid_hits,sizeof wallgrid_hits);}
static int native_room_wall_grid(H*h,unsigned k){
 static int enabled=-1;if(enabled<0){const char*a=getenv("HYBRID_NATIVE_GEOMETRY"),*b=getenv("HYBRID_NATIVE_ROOM_SURFACES");enabled=(!a||strcmp(a,"0"))&&(!b||strcmp(b,"0"));}
 unsigned n=wallgrid_n[k];if(!enabled||h->limit-h->steps<n)return 0;
 uint32_t*r=h->r,pc=h->pc,next=pc+4*n,a,b,p;
 switch(k){
 case 0:next=r[2]?0x80031568:0x80031578;break;
 case 1:r[2]=room_word(h,0x138);next=0x80031580;break;
 case 2:case 7:
  if(r[21]!=WS||!ram(r[19],4,4)||!ram(r[20],4,4))return 0;
  a=rd(h,r[19],4);b=rd(h,r[20],4);if(a>=4||b>=4)return 0;
  if(k==2&&h->ldreg==2)r[2]=h->ldval;
  r[1]=WS;grid_put(h,pc+(k==2?4:8),k==2?0x108:0x40,k==2?r[2]:h->lo,4);
  r[3]=room_word(h,8*b+(k==2?0:4));r[2]=r[3]-room_word(h,8*a+(k==2?0:4));grid_put(h,pc+(k==2?52:56),k==2?0x40:0x44,r[2],4);next=(int32_t)r[2]<=0?pc+4*n+((k==2)?24:12):pc+4*n;r[2]--;break;
 case 3:r[3]=room_word(h,0x108);r[2]+=r[3];r[1]=WS;grid_put(h,pc+20,0x40,r[2],4);break;
 case 4:r[2]=room_word(h,0x40);r[4]=room_word(h,0x108);grid_div(h,r[2],r[4]);next=r[4]?0x800315fc:0x800315f8;break;
 case 5:case 10:r[1]=0x80000000;next=r[4]!=UINT32_MAX?pc+24:pc+12;break;
 case 6:case 11:next=r[2]!=r[1]?pc+12:pc+8;break;
 case 8:r[2]+=r[4];r[1]=WS;grid_put(h,pc+8,0x44,r[2],4);break;
 case 9:r[2]=room_word(h,0x44);grid_div(h,r[2],r[4]);next=r[4]?0x80031680:0x8003167c;break;
 case 12:if(r[21]!=WS||!ram(r[19],4,4))return 0;a=rd(h,r[19],4);if(a>=4)return 0;r[1]=WS;grid_put(h,pc+16,0x44,h->lo,4);r[3]=room_word(h,0x12c)&1;r[4]=room_word(h,8*a);r[5]=room_word(h,8*a+4);grid_put(h,pc+48,0x30,r[4],4);grid_put(h,pc+56,0x34,r[5],4);r[2]=r[18]+r[17];next=r[3]?0x800316dc:0x80031b04;break;
 case 13:if(!guest(r[2]+38,1,1))return 0;r[3]=light_s8(h,r[2]+38);r[2]=r[3]<<2;next=(int32_t)r[3]>=0?0x80031708:0x800316ec;break;
 case 14:p=0x80101038-(r[3]<<1);if(!ram(p,2,2))return 0;r[3]=light_s16(h,p);r[2]=r[3]<<2;break;
 case 15:r[1]=WS;grid_put(h,pc+4,0x128,0,4);next=r[6]?0x80031804:0x8003197c;break;
 case 16:case 17:case 18:case 19:{static const uint32_t empty[]={0x80031934,0x80031b04,0x80031d50,0x80031f48};r[2]=room_word(h,0x108);r[3]=room_word(h,0x30);r[4]=room_word(h,0x34);r[1]=WS;grid_put(h,pc+28,0x28,r[3],4);grid_put(h,pc+36,0x2c,r[4],4);grid_put(h,pc+44,0x120,0,4);next=r[2]?pc+56:empty[k-16];break;}
 default:return 0;}
 finish(h,n,pc+4*(n-1),next);wallgrid_hits[k]++;return 1;
}
#undef WS

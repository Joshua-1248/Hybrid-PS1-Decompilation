/* R125: first-visit horizontal grid setup and shared surface culling.
 * Independently reconstructed from Japanese retail blocks and R103 draft.
 * Explicit trap entries remain on original execution path. */
#define SS 0x1f800000u
static const uint32_t surface_pc[]={0x80030f4c,0x80030f58,0x80031024,0x8003103c,0x80031060,0x8003106c,0x80031078,0x800310a4,0x800310b0,0x800310cc,0x800310d8,0x800310e4,0x80031134,0x8003114c,0x80031170,0x8003117c,0x80031188,0x800311bc,0x800311c8,0x800311e4,0x800311f0,0x800311fc,0x8003138c,0x80031398,0x800313a0,0x800313a4,0x800313b0,0x800313e0,0x800313f8,0x80031408,0x80031418,0x8003141c,0x80031428,0x800318e0,0x800318e8,0x800318ec,0x800318f8,0x80031ab0,0x80031ab8,0x80031abc,0x80031ac8,0x80031cfc,0x80031d04,0x80031d08,0x80031d14,0x80031ef4,0x80031efc,0x80031f00,0x80031f0c};
static const unsigned surface_n[]={3,51,6,8,3,2,11,3,6,3,2,20,6,8,3,2,13,3,6,3,2,18,3,2,1,3,12,6,4,4,1,3,12,2,1,3,5,2,1,3,5,2,1,3,5,2,1,3,5};
static uint64_t surface_hits[49];
void native_room_surface_stats(uint64_t counts[49]){memcpy(counts,surface_hits,sizeof surface_hits);}
static int native_room_surfaces(H*h,unsigned k){
 static int enabled=-1;if(enabled<0){const char*a=getenv("HYBRID_NATIVE_GEOMETRY"),*b=getenv("HYBRID_NATIVE_ROOM_SURFACES");enabled=(!a||strcmp(a,"0"))&&(!b||strcmp(b,"0"));}
 unsigned n=surface_n[k];if(!enabled||h->limit-h->steps<n)return 0;
 uint32_t*r=h->r,pc=h->pc,next=pc+4*n,p,v;
 if(k>=33){switch((k-33)%4){
 case 0:r[3]=r[4];next=(int32_t)r[4]>=0?pc+12:pc+8;break;
 case 1:r[3]=0-r[3];break;
 case 2:r[3]=(int32_t)r[3]<(int32_t)r[2];next=r[3]?pc+12:pc+32;break;
 case 3:r[4]=r[16];r[5]=0;r[6]=SS+0x11c;r[31]=pc+20;next=0x80032610;break;
 }}else switch(k){
 case 0:r[16]=SS+0xb4;r[17]=SS+0xb8;break;
 case 1:{uint32_t a=room_word(h,0x28),b=room_word(h,0x2c),c=room_word(h,0x38),d=room_word(h,0x3c);
  grid_put(h,pc+20,0x20,a,4);grid_put(h,pc+28,0x24,b,4);grid_put(h,pc+52,0x30,c,4);grid_put(h,pc+60,0x34,d,4);
  grid_put(h,pc+112,0x28,a+room_word(h,0x40),4);grid_put(h,pc+140,0x38,c+room_word(h,0x48),4);
  r[4]=room_word(h,0x44);grid_put(h,pc+160,0x2c,b+r[4],4);grid_put(h,pc+180,0x3c,d+room_word(h,0x4c),4);
  r[5]=c;r[6]=d;r[3]=a;r[1]=SS;r[2]=c-a;grid_put(h,pc+192,0x70,r[2],4);next=(int32_t)r[2]<=0?0x8003103c:0x80031024;r[2]--;break;}
 case 2:case 12:r[3]=room_word(h,0x134);r[2]+=r[3];r[1]=SS;grid_put(h,pc+20,k==2?0x70:0x78,r[2],4);break;
 case 3:case 13:{unsigned d=k==3?4:5;r[3]=room_word(h,k==3?0x70:0x78);r[d]=room_word(h,0x134);grid_div(h,r[3],r[d]);next=r[d]?pc+36:pc+32;break;}
 case 4:case 9:case 14:case 19:{unsigned d=k<14?4:5;r[1]=0x80000000;next=r[d]!=UINT32_MAX?pc+24:pc+12;break;}
 case 5:case 10:case 15:case 20:next=r[(k==5||k==15)?3:2]!=r[1]?pc+12:pc+8;break;
 case 6:r[3]=h->lo;r[2]=r[6]-room_word(h,0x24);r[1]=SS;grid_put(h,pc+24,0x74,r[2],4);grid_put(h,pc+32,0x70,r[3],4);next=(int32_t)r[2]<=0?0x800310b0:0x800310a4;r[2]--;break;
 case 7:case 17:r[2]+=r[k==7?4:5];r[1]=SS;grid_put(h,pc+8,k==7?0x74:0x7c,r[2],4);break;
 case 8:case 18:{unsigned d=k==8?4:5;r[2]=room_word(h,k==8?0x74:0x7c);grid_div(h,r[2],r[d]);next=r[d]?pc+28:pc+24;break;}
 case 11:r[2]=h->lo;r[4]=room_word(h,0x38)-room_word(h,0x28);r[3]=room_word(h,0x28);r[5]=room_word(h,0x20);r[6]=room_word(h,0x24);r[1]=SS;grid_put(h,pc+40,0x58,r[5],4);grid_put(h,pc+48,0x5c,r[6],4);grid_put(h,pc+60,0x78,r[4],4);grid_put(h,pc+68,0x74,r[2],4);next=(int32_t)r[4]<=0?0x8003114c:0x80031134;r[2]=r[4]-1;break;
 case 16:r[3]=h->lo;r[4]=room_word(h,0x3c);r[2]=r[4]-room_word(h,0x2c);r[1]=SS;grid_put(h,pc+32,0x7c,r[2],4);grid_put(h,pc+40,0x78,r[3],4);next=(int32_t)r[2]<=0?0x800311c8:0x800311bc;r[2]--;break;
 case 21:r[2]=h->lo;r[4]=rd(h,0x8009e860,4);r[3]=rd(h,0x8009e888,4)<r[4];r[5]=room_word(h,0x28);r[6]=room_word(h,0x2c);r[1]=SS;grid_put(h,pc+40,0x68,r[5],4);grid_put(h,pc+48,0x6c,r[6],4);grid_put(h,pc+60,0x7c,r[2],4);next=r[3]?0x80031244:0x80032018;break;
 case 22:r[2]=r[9]+720;next=(int32_t)r[9]<=0?0x800313b0:0x80031398;break;
 case 23:r[3]=r[10];next=(int32_t)r[10]>=0?0x800313a4:0x800313a0;break;
 case 24:r[3]=0-r[3];break;
 case 25:r[3]=(int32_t)r[3]<(int32_t)r[2];next=r[3]?0x800313b0:0x800313e0;break;
 case 26:case 32:p=r[28]+0x191c;if(!writable(p&~3u,4))return 0;v=room_word(h,k==26?0x110:0x118);r[2]=v;r[1]=0x800a0000;h->at=pc+20;merge_store(h,0x8009e973,v,1);h->at=pc+24;merge_store(h,p,v,0);r[4]=k==26?r[22]:r[17]-4;r[6]=SS+(k==26?0x10c:0x114);r[5]=0;r[31]=pc+48;next=0x80032610;break;
 case 27:if(!guest(r[18]+37,1,1))return 0;r[3]=light_s8(h,r[18]+37);r[2]=room_word(h,0x140);next=r[3]==r[2]?0x80031458:0x800313f8;break;
 case 28:if(!guest(r[17],2,2))return 0;r[3]=light_s16(h,r[17]);next=(int32_t)r[3]<=0?0x80031428:0x80031408;r[3]+=720;break;
 case 29:if(!guest(r[17]-4,2,2))return 0;r[2]=light_s16(h,r[17]-4);next=(int32_t)r[2]>=0?0x8003141c:0x80031418;break;
 case 30:r[2]=0-r[2];break;
 case 31:r[2]=(int32_t)r[2]<(int32_t)r[3];next=r[2]?0x80031428:0x80031458;break;
 default:return 0;}
 finish(h,n,pc+4*(n-1),next);surface_hits[k]++;return 1;
}
#undef SS

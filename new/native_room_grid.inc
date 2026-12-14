/* R123: first-visit room texture descriptors and fixed-point grid setup.
 * Derived from the authenticated Japanese instruction blocks and R103 draft.
 * Keep original branch and memory-write sites; exceptional trap blocks stay AOT. */
#define GS 0x1f800000u
static const unsigned grid_n[]={5,11,6,25,11,6,37,6,8,3,2,13,3,6,3,2,21,6,8,3,2,13,3,6,3,2,7,12,7,20};
static uint64_t grid_hits[30];
void native_room_grid_stats(uint64_t counts[30]){memcpy(counts,grid_hits,sizeof grid_hits);}
static void grid_put(H*h,uint32_t pc,unsigned off,uint32_t val,unsigned n){room_store(h,pc,GS+off,val,n);}
static void grid_div(H*h,uint32_t a,uint32_t b){
 if(!b){h->lo=(int32_t)a<0?1:UINT32_MAX;h->hi=a;}
 else {int64_t x=(int32_t)a,y=(int32_t)b;h->lo=(uint32_t)(x/y);h->hi=(uint32_t)(x%y);}
}
static int native_room_grid(H*h,unsigned k){
 static int enabled=-1;if(enabled<0){const char*a=getenv("HYBRID_NATIVE_GEOMETRY"),*b=getenv("HYBRID_NATIVE_ROOM_GRID");enabled=(!a||strcmp(a,"0"))&&(!b||strcmp(b,"0"));}if(!enabled||h->limit-h->steps<grid_n[k])return 0;
 uint32_t*r=h->r,pc=h->pc,next=pc+4*grid_n[k],p,t;
 switch(k){
 case 0:if(!guest(r[18]+36,1,1))return 0;r[4]=(uint32_t)(int32_t)(int8_t)rd(h,r[18]+36,1);r[5]=0x8009e5b8;r[3]=r[4]<<1;next=(int32_t)r[4]>=0?0x80030bf8:0x80030bcc;break;
 case 1:case 4:p=0x80101038-r[3];if(!ram(p,2,2))return 0;r[3]=(uint32_t)(int32_t)(int16_t)rd(h,p,2);r[4]=0x80101d90;r[2]=r[4]+20*r[3];next=k==1?0x80030c10:0x80030cb8;break;
 case 2:case 5:r[3]=0x80101d90;r[2]=r[3]+20*r[4];break;
 case 3:case 6:{
  p=r[28]+0x1564;if(r[5]!=0x8009e5b8||!ram(p,4,4) )return 0;t=p==r[5]?r[2]:rd(h,p,4);if(!ram(t,14,2)||!disjoint(t,14,r[5],4)||(k==3&&!ram(r[18]+37,1,1)))return 0;
  room_store(h,pc,r[5],r[2],4);unsigned out=k==3?0x10c:0x114;
  grid_put(h,pc+20,out+4,rd(h,t+8,2),2);grid_put(h,pc+32,out+6,rd(h,t+6,2),2);grid_put(h,pc+44,out,rd(h,t+10,2),1);
  uint32_t v=rd(h,t+12,2);r[1]=GS;
  if(k==3){grid_put(h,pc+60,out+2,63,1);grid_put(h,pc+68,out+3,63,1);grid_put(h,pc+76,out+1,v,1);r[4]=(uint32_t)(int32_t)(int8_t)rd(h,r[18]+37,1);r[3]=r[4]<<1;r[2]=63;r[5]=0x8009e5b8;next=(int32_t)r[4]>=0?0x80030ca0:0x80030c74;}
  else {r[5]=v;grid_put(h,0x80030d00,0x28,room_word(h,0),4);grid_put(h,0x80030d08,0x2c,room_word(h,4),4);r[4]=room_word(h,0x10);r[3]=room_word(h,0x28);grid_put(h,0x80030d24,out+2,63,1);grid_put(h,0x80030d2c,out+3,63,1);r[2]=r[4]-r[3];grid_put(h,0x80030d38,out+1,v,1);grid_put(h,0x80030d40,0x40,r[2],4);next=(int32_t)r[2]<=0?0x80030d64:0x80030d4c;r[2]--;}
  break;}
 case 7:case 17:r[3]=room_word(h,0x138);r[2]+=r[3];r[1]=GS;grid_put(h,pc+20,k==7?0x40:0x48,r[2],4);break;
 case 8:case 18:r[3]=room_word(h,k==8?0x40:0x48);r[5]=room_word(h,0x138);grid_div(h,r[3],r[5]);next=k==8?(r[5]?0x80030d88:0x80030d84):(r[5]?0x80030ea4:0x80030ea0);break;
 case 9:case 14:case 19:case 24:next=r[5]!=UINT32_MAX?(k==9?0x80030da0:k==14?0x80030e14:k==19?0x80030ebc:0x80030f30):pc+12;r[1]=0x80000000;break;
 case 10:case 15:case 20:case 25:next=(r[k==25?2:3]!=r[1])?(k==10?0x80030da0:k==15?0x80030e14:k==20?0x80030ebc:0x80030f30):pc+8;break;
 case 11:case 21:{unsigned o=k==11?0x44:0x4c;r[3]=h->lo;r[4]=room_word(h,k==11?0x14:0x1c);r[2]=r[4]-room_word(h,k==11?0x2c:0x3c);r[1]=GS;grid_put(h,pc+32,o,r[2],4);grid_put(h,pc+40,o-4,r[3],4);next=(int32_t)r[2]<=0?(k==11?0x80030de0:0x80030efc):pc+52;r[2]--;break;}
 case 12:case 22:r[2]+=r[5];r[1]=GS;grid_put(h,pc+8,k==12?0x44:0x4c,r[2],4);break;
 case 13:r[3]=room_word(h,0x44);grid_div(h,r[3],r[5]);next=r[5]?0x80030dfc:0x80030df8;break;
 case 16:r[3]=h->lo;grid_put(h,pc+24,0x38,room_word(h,8),4);grid_put(h,pc+32,0x3c,room_word(h,12),4);r[4]=room_word(h,0x18);r[2]=r[4]-room_word(h,0x38);r[1]=GS;grid_put(h,pc+64,0x48,r[2],4);grid_put(h,pc+72,0x44,r[3],4);next=(int32_t)r[2]<=0?0x80030e80:0x80030e68;r[2]--;break;
 case 23:r[2]=room_word(h,0x4c);grid_div(h,r[2],r[5]);next=r[5]?0x80030f18:0x80030f14;break;
 case 26:r[2]=h->lo;r[1]=GS;grid_put(h,pc+8,0x124,0,4);grid_put(h,pc+16,0x4c,r[2],4);next=r[5]?0x80030f4c:0x800314a8;break;
 case 27:if(!ram(r[18]+32,4,2)||!writable(r[28]+0x1550,8)||!disjoint(r[18]+32,4,r[28]+0x1550,8))return 0;r[6]=GS+0xb4;r[5]=r[22];p=(uint32_t)(int32_t)(int16_t)rd(h,0x8009e8c6,2);r[3]=(uint32_t)(int32_t)(int16_t)rd(h,r[18]+32,2)-p;r[4]=r[2]=(uint32_t)(int32_t)(int16_t)rd(h,r[18]+34,2)-p;room_store(h,pc+40,r[28]+0x1550,r[3],4);room_store(h,pc+44,r[28]+0x1554,r[4],4);break;
 case 28:if(!inside(r[5]+2,2,GS,GS+0x400)||!inside(r[6]+2,2,GS,GS+0x400)||(r[5]&1)||(r[6]&1))return 0;room_store(h,pc,r[5]+2,r[3],2);room_store(h,pc+4,r[6]+2,r[4],2);r[6]+=8;r[17]++;r[2]=(int32_t)r[17]<4;r[5]+=8;next=r[2]?pc:0x80030670;break;
 case 29:r[15]=0x801014c8;for(unsigned i=0;i<5;i++){static const unsigned slots[]={16,20,36,40,44};uint32_t v=rd(h,r[15]+4*i,4);h->at=pc+slots[i];gte_write(h,i,1,v);r[12+i%2]=v;if(i==4){r[12]=rd(h,r[15]+8,4);r[14]=v;}}r[17]=0;r[8]=GS+0x8c;r[7]=GS+0xf4;r[6]=GS;r[5]=r[18];break;
 default:return 0;}
 finish(h,grid_n[k],pc+4*(grid_n[k]-1),next);grid_hits[k]++;return 1;
}
#undef GS

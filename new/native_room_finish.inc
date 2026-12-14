/* R126: remaining ordinary visible-room blocks. Derived from authenticated
 * Japanese instruction listings; preserve delayed loads and trap fallback. */
#define FS 0x1f800000u
static const uint32_t finish_pc[]={0x80031508,0x80031578,0x80031708,0x80031778,0x80031794,0x8003179c,0x80031934,0x8003197c,0x8003199c,0x800319ac,0x800319c8,0x80031b04,0x80031b1c,0x80031b2c,0x80031b48,0x80031c10,0x80031d50,0x80031d98,0x80031db8,0x80031dc8,0x80031e04};
static const unsigned finish_n[]={22,2,28,7,2,22,18,8,4,7,3,6,4,7,50,4,18,8,4,15,5};
static uint64_t finish_hits[21];
void native_room_finish_stats(uint64_t counts[21]){memcpy(counts,finish_hits,sizeof finish_hits);}
/* Wall descriptors share the same four texcoord bytes, palette and page.
 * The original descriptor pointer slot can alias the GP-relative global. */
static int finish_descriptor_valid(H*h,uint32_t gp,uint32_t slot,uint32_t value){
 if(!writable(slot,4)||!ram(gp+0x1564,4,4)||!light_write(gp+0x191c,2,2))return 0;
 uint32_t p=slot==gp+0x1564?value:rd(h,gp+0x1564,4);
 return ram(p,14,2);
}
static uint32_t finish_descriptor(H*h,uint32_t pc,uint32_t gp,uint32_t slot,uint32_t value){
 room_store(h,pc+12,slot,value,4);uint32_t p=rd(h,gp+0x1564,4);
 room_store(h,pc+32,gp+0x191c,rd(h,p+8,2),2);room_store(h,pc+44,0x8009e972,rd(h,p+6,2),2);
 grid_put(h,pc+56,0x11c,rd(h,p+10,2),1);return rd(h,p+12,2);
}
static void finish_heights(H*h,uint32_t p,uint32_t pc,uint32_t low,uint32_t high){
 room_store(h,pc,p+10,low,2);room_store(h,pc+4,p+2,low,2);
 room_store(h,pc+20,p+26,high,2);room_store(h,pc+24,p+18,high,2);
}
static int native_room_finish(H*h,unsigned k){
 static int enabled=-1;if(enabled<0){const char*a=getenv("HYBRID_NATIVE_GEOMETRY"),*b=getenv("HYBRID_NATIVE_ROOM_FINISH");enabled=(!a||strcmp(a,"0"))&&(!b||strcmp(b,"0"));}
 unsigned n=finish_n[k];if(!enabled||h->limit-h->steps<n+(k==0?4u:0u))return 0;
 uint32_t*r=h->r,pc=h->pc,next=pc+4*n,gp=r[28],p=r[16],a,b,v,ld=0,lv=0;
 switch(k){
 case 0:{uint32_t st=r[29]+64;if(!ram(r[19],4,4)||!ram(r[20],4,4)||!light_write(st,4,4))return 0;
  a=rd(h,r[19],4);b=rd(h,r[20],4);if(a>=4||b>=4)return 0;
  r[3]=room_word(h,0xf4+4*a);r[2]=room_word(h,0xf4+4*b);r[4]=st;
  h->at=pc+44;gte_write(h,12,0,r[3]);h->at=pc+48;gte_write(h,14,0,r[15]);h->at=pc+52;gte_write(h,13,0,r[2]);h->at=pc+64;gte_cmd(h,0x01400006u);room_store(h,pc+68,st,gte_read(h,24,0),4);
  next=(int32_t)rd(h,st,4)>=0?0x80031f48:0x80031560;r[2]=r[17]&1;break;}
 case 1:r[2]=FS;ld=2;lv=room_word(h,0x134);break;
 case 2:case 14:{
  v=((r[2]+r[3])<<2)+r[23];a=r[18]+(r[17]<<3)+6;
  if(!finish_descriptor_valid(h,gp,r[30],v))return 0;
  if(k==14&&(!guest(a,2,2)||!ram(gp+0x1554,4,4)||!writable(gp+0x1558,12)||p!=FS+0xd4))return 0;
  r[2]=v;b=finish_descriptor(h,pc,gp,r[30],v);r[1]=FS;
  grid_put(h,pc+(k==2?80:72),0x11e,63,1);grid_put(h,pc+(k==2?88:80),0x11f,63,1);grid_put(h,pc+(k==2?100:96),0x11d,b,1);
  if(k==2){r[4]=b;r[3]=room_word(h,0x130)&1;r[2]=r[17]<<3;next=r[3]?0x80031778:0x80031794;}
  else{r[3]=light_s16(h,a)-light_s16(h,0x8009e8c6);r[2]=rd(h,gp+0x1554,4);r[4]=r[3]-256;
   room_store(h,pc+128,p+10,r[4],2);room_store(h,pc+132,p+2,r[4],2);r[4]=rd(h,0x8009e860,4);room_store(h,pc+144,gp+0x1558,r[3],4);
   r[2]=r[3]-r[2];r[5]=(uint32_t)((int32_t)r[2]>>8);room_store(h,pc+156,gp+0x155c,r[2],4);r[2]&=255;room_store(h,pc+164,gp+0x1560,r[2],4);r[2]=rd(h,0x8009e888,4);grid_put(h,pc+180,0x104,r[5],4);room_store(h,pc+184,p+26,r[3],2);r[2]=r[2]<r[4];room_store(h,pc+196,p+18,r[3],2);next=r[2]?0x80031c10:0x80032018;}
  break;}
 case 3:a=r[18]+r[2]+2;if(!guest(a,2,2)||!ram(gp+0x1550,4,4))return 0;r[3]=light_s16(h,a);r[4]=light_s16(h,0x8009e8c6);r[2]=rd(h,gp+0x1550,4);r[3]-=r[4];next=0x8003179c;break;
 case 4:if(!ram(gp+0x1550,8,4))return 0;r[2]=rd(h,gp+0x1550,4);ld=3;lv=rd(h,gp+0x1554,4);break;
 case 5:if(!writable(gp+0x155c,8)||!ram(gp+0x1550,4,4)||p!=FS+0xd4)return 0;if(h->ldreg==3)r[3]=h->ldval;
  r[2]-=r[3];room_store(h,pc+8,gp+0x155c,r[2],4);r[2]=rd(h,gp+0x155c,4);r[3]=rd(h,gp+0x1550,4);r[5]=rd(h,0x8009e860,4);r[3]-=r[2];r[4]=r[3]+256;r[6]=(uint32_t)((int32_t)r[2]>>8);r[2]&=255;room_store(h,pc+44,gp+0x1560,r[2],4);r[2]=rd(h,0x8009e888,4);r[1]=FS;grid_put(h,pc+60,0x104,r[6],4);room_store(h,pc+64,p+10,r[3],2);room_store(h,pc+68,p+2,r[3],2);room_store(h,pc+72,p+26,r[4],2);r[2]=r[2]<r[5];room_store(h,pc+84,p+18,r[4],2);next=r[2]?0x800317f4:0x80032018;break;
 case 6:case 16:if(p!=FS+0xd4)return 0;v=k==6?256u:0xffffff00u;a=rd(h,p+10,2)+v;b=rd(h,p+26,2)+v;finish_heights(h,p,pc+12,a,b);r[3]=room_word(h,0x104);r[2]=room_word(h,0x128)+1;r[1]=FS;grid_put(h,pc+56,0x128,r[2],4);r[2]=r[2]<r[3];next=r[2]?(k==6?0x80031804:0x80031c20):pc+72;break;
 case 7:case 17:r[2]=rd(h,0x8009e888,4);r[3]=rd(h,0x8009e860,4);r[2]=r[2]<r[3];next=r[2]?pc+32:0x80032018;break;
 case 8:case 18:if(!ram(gp+0x1560,4,4))return 0;v=rd(h,gp+0x1560,4);if(k==18)r[5]=v;r[2]=(uint32_t)((int32_t)v>>2);next=v?pc+16:(k==8?0x80031b04:0x80031f48);break;
 case 9:if(p!=FS+0xd4||!ram(gp+0x1550,2,2))return 0;r[3]=rd(h,gp+0x1550,2);r[1]=FS;grid_put(h,pc+8,0x11f,r[2],1);r[2]&=255;room_store(h,pc+16,p+26,r[3],2);room_store(h,pc+24,p+18,r[3],2);next=r[2]?0x800319d4:0x800319c8;break;
 case 10:r[2]=1;r[1]=FS;grid_put(h,pc+8,0x11f,1,1);break;
 case 11:v=room_word(h,0x12c)&16;r[2]=r[18]+r[17];next=v?0x80031b1c:0x80031f48;break;
 case 12:if(!guest(r[2]+42,1,1))return 0;r[3]=light_s8(h,r[2]+42);r[2]=r[3]<<2;next=(int32_t)r[3]>=0?0x80031b48:0x80031b2c;break;
 case 13:a=0x80101038-(r[3]<<1);if(!ram(a,2,2))return 0;r[3]=light_s16(h,a);r[2]=r[3]<<2;break;
 case 15:r[1]=FS;grid_put(h,pc+4,0x128,0,4);next=r[5]?0x80031c20:0x80031d98;break;
 case 19:if(p!=FS+0xd4)return 0;r[1]=FS;grid_put(h,pc+4,0x11f,r[2],1);r[3]=rd(h,p+26,2)-r[5];r[4]=rd(h,FS+0x11d,1)+63;room_store(h,pc+28,p+10,r[3],2);room_store(h,pc+32,p+2,r[3],2);r[3]=r[4]-r[2]-1;r[2]&=255;grid_put(h,pc+48,0x11d,r[3]+1,1);next=r[2]?0x80031e18:0x80031e04;break;
 case 20:r[2]=1;r[1]=FS;grid_put(h,pc+8,0x11f,1,1);grid_put(h,pc+16,0x11d,r[3],1);break;
 default:return 0;}
 finish(h,n,pc+4*(n-1),next);h->ldreg=ld;h->ldval=lv;finish_hits[k]++;return 1;
}
#undef FS

/* R124: structured room lighting, visibility, stable entity enumeration/sort,
 * and revisited-room setup. Derived from JP retail instruction blocks and
 * R101/R103 staged reconstructions. No third-party source incorporated. */
#define RS 0x1f800000u
static const unsigned lighting_n[]={18,6,6,1,10,2,8,28,2,2,1,6,8,5,3,3,30,2,8,6,4,7,16,4,1,2,2,2,1,12,14,4,3,5,24,32,4,4,4,6,4,5,13,6,6,6,7,2,16,19,28,26,49,11,16,10,25};
static uint64_t lighting_hits[sizeof lighting_n/sizeof *lighting_n];
void native_room_lighting_stats(uint64_t counts[57]){memcpy(counts,lighting_hits,sizeof lighting_hits);}
static int light_write(uint32_t p,unsigned n,unsigned align){return guest(p,n,align)&&(!ram(p,n,align)||!code_overlap(p&0x1fffffffu,n));}
static uint32_t light_s16(H*h,uint32_t p){return (uint32_t)(int32_t)(int16_t)rd(h,p,2);}
static uint32_t light_s8(H*h,uint32_t p){return (uint32_t)(int32_t)(int8_t)rd(h,p,1);}
static void light_mul(H*h,uint32_t a,uint32_t b){uint64_t v=(uint64_t)((int64_t)(int32_t)a*(int64_t)(int32_t)b);h->lo=(uint32_t)v;h->hi=(uint32_t)(v>>32);}
static void light_matrix(H*h,uint32_t p,uint32_t pc){static const unsigned at[]={16,20,36,40,44};for(unsigned i=0;i<5;i++){uint32_t v=rd(h,p+4*i,4);h->at=pc+at[i];gte_write(h,i,1,v);}h->r[12]=rd(h,p+8,4);h->r[13]=rd(h,p+12,4);h->r[14]=rd(h,p+16,4);}
/* Original paired SWL/SWR stores are retained even on aligned scratchpad
 * addresses, including their instruction sites for geometry metadata. */
static void light_copy_pair(H*h,uint32_t dst,uint32_t pc,uint32_t a,uint32_t b){
 h->at=pc;merge_store(h,dst+3,a,1);h->at=pc+4;merge_store(h,dst,a,0);
 h->at=pc+8;merge_store(h,dst+7,b,1);h->at=pc+12;merge_store(h,dst+4,b,0);
}
static int native_room_lighting(H*h,unsigned k){
 static int enabled=-1;if(enabled<0){const char*a=getenv("HYBRID_NATIVE_GEOMETRY"),*b=getenv("HYBRID_NATIVE_ROOM_LIGHTING");enabled=(!a||strcmp(a,"0"))&&(!b||strcmp(b,"0"));}unsigned n=lighting_n[k];if(!enabled||h->limit-h->steps<n+(k==49?4u:0u))return 0;
 uint32_t*r=h->r,pc=h->pc,next=pc+4*n,sp=r[29],gp=r[28],m=r[18],p,q,v,ld=0,lv=0;
 switch(k){
 case 0:
  if(sp<168||!stack_writable(sp-168,168)||!writable(gp+0x1728,4)||!writable(gp+0x181c,4))return 0;
  r[2]=rd(h,0x80156d9c,4);r[29]=sp-=168;room_store(h,pc+12,sp+164,r[31],4);room_store(h,pc+16,sp+160,r[30],4);
  for(unsigned i=0;i<8;i++)room_store(h,pc+20+4*i,sp+156-4*i,r[23-i],4);
  room_store(h,pc+52,sp+72,0,4);room_store(h,pc+56,gp+0x1728,0,4);room_store(h,pc+60,gp+0x181c,0,4);next=r[2]?0x8003026c:0x800302a0;break;
 case 1:r[2]=(int32_t)rd(h,0x80156da4,4)<481;r[15]=32;next=r[2]?0x80030284:0x8003029c;break;
 case 2:r[2]=rd(h,0x8009e980,4)&16;next=r[2]?0x8003029c:0x800302a0;break;
 case 3:if(!stack_writable(sp+72,4))return 0;room_store(h,pc,sp+72,r[15],4);break;
 case 4:if(!stack_writable(sp+80,12))return 0;r[15]=0x80151348;room_store(h,pc+8,sp+88,r[15],4);r[15]=0x801010c8;room_store(h,pc+20,sp+80,r[15],4);r[4]=rd(h,r[15],2);r[2]=(uint32_t)(int32_t)(int16_t)r[4];next=(int32_t)r[2]<0?0x80032018:0x800302c8;break;
 case 5:r[22]=RS+0x94;break;
 case 6:case 18:r[3]=rd(h,0x8009e860,4);r[2]=rd(h,0x8009e888,4)<r[3];if(!r[2])next=0x80032018;break;
 case 7:p=0x801575a0+104u*(uint32_t)(int32_t)(int16_t)r[4];if(!guest(p+70,2,2)||!stack_writable(sp+80,4))return 0;light_matrix(h,0x801014c8,pc);r[4]=(uint32_t)(int32_t)(int16_t)r[4];r[3]=0x801575a0;r[18]=p;r[15]=rd(h,sp+80,4)+2;r[2]=rd(h,p+70,2)&0x1000;room_store(h,pc+108,sp+80,r[15],4);next=r[2]?0x80030360:0x80030370;break;
 case 8:r[31]=0x80030368;r[5]=r[18];next=0x8002ffdc;break;
 case 9:next=0x80030374;break;
 case 10:if(!guest(m+56,1,1))return 0;ld=2;lv=rd(h,m+56,1);break;
 case 11:if(!light_write(gp+0x16f4,2,2)||!guest(m+47,1,1))return 0;if(h->ldreg==2)r[2]=h->ldval;room_store(h,pc+4,gp+0x16f4,r[2],2);r[3]=r[2]=light_s8(h,m+47);next=r[2]?0x8003038c:0x800303cc;break;
 case 12:if(!light_write(m+47,1,1)||!guest(m+46,1,1)||!guest(gp+0x16f4,2,2))return 0;r[2]=r[3]-1;v=rd(h,m+46,1);room_store(h,pc+8,m+47,r[2],1);r[3]=v;r[2]=(int32_t)light_s16(h,gp+0x16f4)<(int32_t)r[3];r[4]=m+60;next=r[2]?0x800303ac:0x800303d8;break;
 case 13:if(!light_write(gp+0x16f4,2,2))return 0;room_store(h,pc,gp+0x16f4,r[3],2);r[4]=0x8009d0dc;next=0x800303d8;break;
 case 14:if(!guest(r[3],4,4))return 0;r[12]=rd(h,r[3],4);r[17]=r[10]-1;next=0x80030510;break;
 case 15:if(!guest(gp+0x16f4,2,2)||!light_write(m+46,1,1))return 0;r[2]=rd(h,gp+0x16f4,2);r[4]=m+60;room_store(h,pc+8,m+46,r[2],1);break;
 case 16:
  if(!light_write(gp+0x16f4,2,2)||!guest(sp+72,4,4)||!guest(r[4],3,1)||!light_write(gp+0x17f8,1,1))return 0;
  r[15]=rd(h,sp+72,4);r[3]=rd(h,gp+0x16f4,2)+r[15];room_store(h,pc+16,gp+0x16f4,r[3],2);r[3]=(uint32_t)(int32_t)(int16_t)r[3];
  for(unsigned i=0;i<3;i++){light_mul(h,r[3],rd(h,r[4]+i,1));r[15]=h->lo;r[2]=(uint32_t)((int32_t)r[15]>>8);if(i)r[1]=0x800a0000;room_store(h,i==0?0x80030404:i==1?0x80030420:0x8003043c,i==0?gp+0x17f8:0x8009e84c+i,r[2],1);}
  next=(r[2]&255)<24?0x80030450:0x80030458;r[2]=16;break;
 case 17:r[1]=0x800a0000;room_store(h,pc+4,0x8009e84e,r[2],1);break;
 case 19:if(!guest(sp+88,4,4))return 0;p=rd(h,sp+88,4);if(!guest(p,1,1))return 0;r[15]=p;r[2]=light_s8(h,p);r[12]=0;next=r[2]?0x800305c4:0x80030490;break;
 case 20:if(!guest(m+100,4,4))return 0;r[3]=rd(h,m+100,4);r[10]=0;next=r[3]?0x800304a0:0x8003050c;break;
 case 21:r[8]=128;r[4]=0x800a05c0;r[7]=light_s16(h,0x8009e8c4);r[6]=0x800a0000;ld=6;lv=light_s16(h,0x8009e8ca);break;
 case 22:if(!guest(r[3]+20,4,2)||!writable(r[4],8))return 0;if(h->ldreg==6)r[6]=h->ldval;p=light_s16(h,r[3]+20)-r[7];light_mul(h,p,p);r[5]=h->lo;q=light_s16(h,r[3]+22)-r[6];light_mul(h,q,q);r[10]++;room_store(h,pc+40,r[4],r[3],4);r[9]=h->lo;r[2]=r[5]+r[9];room_store(h,pc+52,r[4]+4,r[2],4);r[4]+=8;next=r[10]==r[8]?0x800303c0:0x800304fc;break;
 case 23:if(!guest(r[3],4,4))return 0;r[3]=rd(h,r[3],4);next=r[3]?0x800304bc:0x8003050c;break;
 case 24:r[17]=r[10]-1;break;
 case 25:next=(int32_t)r[17]<0?0x800305b0:0x80030518;r[4]=UINT32_MAX;break;
 case 26:r[11]=0x800a05c8;break;
 case 27:next=(int32_t)r[17]<=0?0x800305a4:0x80030528;r[8]=0;break;
 case 28:r[6]=r[8]<<3;break;
 case 29:p=0x800a05c0+r[6];q=0x800a05c0+((r[8]+1)<<3);if(!guest(p+4,4,4)||!guest(q+4,4,4))return 0;r[15]=0x800a05c0;r[7]=p;r[9]=r[8]+1;r[3]=rd(h,p+4,4);r[2]=(int32_t)rd(h,q+4,4)<(int32_t)r[3];next=r[2]?0x8003055c:0x80030594;break;
 case 30:p=r[7];q=r[6]+r[11];if(!writable(p,8)||!writable(q,8)||!writable(gp+0x1544,8)||!disjoint(p,8,gp+0x1544,8)||!disjoint(q,8,gp+0x1544,8))return 0;r[2]=rd(h,p,4);r[3]=rd(h,p+4,4);room_store(h,pc+8,gp+0x1544,r[2],4);room_store(h,pc+12,gp+0x1548,r[3],4);r[2]=q;r[3]=rd(h,q,4);r[4]=rd(h,q+4,4);room_store(h,pc+28,p,r[3],4);room_store(h,pc+32,p+4,r[4],4);r[3]=rd(h,gp+0x1544,4);r[4]=rd(h,gp+0x1548,4);room_store(h,pc+44,q,r[3],4);room_store(h,pc+48,q+4,r[4],4);r[4]=r[8];break;
 case 31:r[8]=r[9];r[2]=(int32_t)r[9]<(int32_t)r[17];r[6]=r[8]<<3;next=r[2]?0x8003052c:0x800305a4;break;
 case 32:r[17]=r[4];r[4]=UINT32_MAX;next=(int32_t)r[17]>=0?0x80030520:0x800305b0;break;
 case 33:r[4]=0x800a05c0;r[5]=r[10];r[6]=r[12];r[31]=0x800305c4;next=0x8002f748;break;
 case 34:p=0x8008a3c4+(light_s16(h,0x8009e824)<<2);if(!guest(p,4,4)||!guest(m+57,2,1)||!light_write(sp+24,6,2)||!disjoint(sp+24,6,RS+0x134,16))return 0;r[4]=sp+24;r[5]=sp+32;r[1]=RS;r[2]=rd(h,p,4);room_store(h,pc+36,RS+0x140,r[2],4);r[2]=rd(h,m+57,1);room_store(h,pc+52,RS+0x134,r[2],4);r[3]=rd(h,m+58,1);r[2]=rd(h,0x8009e7b8,4);room_store(h,pc+68,sp+26,0,2);room_store(h,pc+72,sp+28,0,2);room_store(h,pc+76,sp+24,r[2],2);room_store(h,pc+84,RS+0x138,r[3],4);r[17]=0;r[31]=0x80030624;next=0x8006e8ac;break;
 case 35:p=r[22]+(r[17]<<3)+4;if(!guest(sp+32,20,4)||!guest(m+64,4,4)||!guest(p,2,2)||!writable(gp+0x154c,4))return 0;
  /* This matrix load begins one instruction earlier than the shared entry. */
  for(unsigned i=0;i<5;i++){static const unsigned sites[]={12,16,32,36,40};v=rd(h,sp+32+4*i,4);h->at=pc+sites[i];gte_write(h,i,1,v);}r[12]=rd(h,sp+40,4);r[13]=rd(h,sp+44,4);r[14]=rd(h,sp+48,4);
  r[4]=light_s16(h,p);r[17]=1;r[5]=r[22]+8;v=rd(h,m+64,4);r[3]=(v>>12)&255;r[2]=(v>>8)&15;r[1]=RS;room_store(h,pc+92,RS+0x130,r[2],4);r[2]=(r[2]<<4)|15;room_store(h,pc+108,RS+0x12c,r[3],4);r[3]&=r[2];room_store(h,pc+120,RS+0x12c,r[3],4);room_store(h,pc+124,gp+0x154c,r[4],4);break;
 case 36:case 38:p=gp+(k==36?0x1550:0x1554);if(!guest(p,4,4))return 0;r[2]=rd(h,p,4);next=k==36?((int32_t)r[2]<0?0x800308a4:0x80030894):((int32_t)r[2]>0?0x800308dc:0x800308b4);break;
 case 37:case 40:r[4]=RS+(k==37?0x94:0xb4);r[5]=0;r[31]=next;next=0x8003213c;break;
 case 39:if(!guest(m+37,1,1))return 0;r[3]=light_s8(h,m+37);r[2]=room_word(h,0x140);next=r[3]==r[2]?0x800308dc:0x800308cc;break;
 case 41:r[2]=room_word(h,0x12c);if(!r[2])next=0x80031f84;break;
 case 42:r[21]=RS+0xf4;r[23]=sp+64;r[16]=RS+0xd4;r[20]=RS+0xb4;r[19]=m;r[2]=0x8008a3f0;r[30]=r[17]=r[2]+4;r[18]=r[2];break;
 case 43:case 44:case 45:r[2]=room_word(h,0x12c)&(k==43?0x11:k==44?1:16);if(k==43)r[15]=0;if(!r[2])next=k==44?0x80030a94:0x80030b70;break;
 case 46:if(!guest(r[19]+2,2,2)||!light_write(r[16]+2,2,2)||!light_write(r[16]+10,2,2))return 0;r[2]=rd(h,0x8009e8c6,2);r[3]=rd(h,r[19]+2,2)-r[2];room_store(h,pc+20,r[16]+10,r[3],2);room_store(h,pc+24,r[16]+2,r[3],2);break;
 case 47:next=0x80031ff0;break;
 case 48:r[19]+=8;r[17]+=4;r[2]=room_word(h,0x12c)>>1;r[3]=room_word(h,0x130)>>1;r[1]=RS;room_store(h,pc+36,RS+0x12c,r[2],4);r[2]=(int32_t)r[17]<(int32_t)(r[30]+16);room_store(h,pc+52,RS+0x130,r[3],4);r[18]+=4;next=r[2]?0x80030924:0x80030bb0;break;
 case 49:
  if(!guest(r[18],4,4)||!guest(r[17],4,4)||!stack_writable(r[23],4)||!guest(sp+64,4,4))return 0;
  p=r[21]+(rd(h,r[18],4)<<2);q=r[21]+(rd(h,r[17],4)<<2);if(!guest(p,4,4)||!guest(q,4,4))return 0;
  r[2]=rd(h,p,4);r[3]=rd(h,q,4);h->at=pc+32;gte_write(h,12,0,r[2]);h->at=pc+36;gte_write(h,14,0,r[15]);h->at=pc+40;gte_write(h,13,0,r[3]);h->at=pc+52;gte_cmd(h,0x01400006u);room_store(h,pc+56,r[23],gte_read(h,24,0),4);r[2]=rd(h,sp+64,4);next=(int32_t)r[2]>=0?0x80030b70:0x80030988;break;
 case 50:case 51:case 52:{
  if(r[16]!=RS+0xd4||r[20]!=RS+0xb4||r[22]!=RS+0x94||!ram(r[18],4,4)||!ram(r[17],4,4))return 0;
  unsigned a=rd(h,r[18],4),b=rd(h,r[17],4);if(a>=4||b>=4)return 0;
  uint32_t src=(k==51?r[22]:r[20]);p=src+8*a;q=src+8*b;
  if(k==52&&(!guest(r[19]+6,2,2)||!writable(gp+0x1558,4)))return 0;
  uint32_t x=rd(h,p,4),y=rd(h,p+4,4),z=rd(h,q,4),w=rd(h,q+4,4);
  if(k==50){light_copy_pair(h,r[16],pc+32,x,y);light_copy_pair(h,r[16]+8,pc+84,z,w);r[2]=q;r[3]=room_word(h,0x130)&1;r[4]=z;r[5]=w;next=r[3]?0x80030a10:0x80030a2c;}
  else if(k==51){light_copy_pair(h,r[16]+16,pc+32,x,y);light_copy_pair(h,r[16]+24,pc+80,z,w);r[2]=q;r[3]=z;r[4]=r[16];r[5]=0;r[6]=w;r[31]=0x80030a94;next=0x8003213c;}
  else{light_copy_pair(h,r[16],pc+32,x,y);light_copy_pair(h,r[16]+16,pc+64,x,y);light_copy_pair(h,r[16]+8,pc+112,z,w);light_copy_pair(h,r[16]+24,pc+144,z,w);r[4]=r[16];r[5]=0;r[3]=light_s16(h,0x8009e8c6);r[2]=light_s16(h,r[19]+6)-r[3];room_store(h,pc+180,gp+0x1558,r[2],4);room_store(h,pc+184,r[16]+18,r[2],2);room_store(h,pc+192,r[16]+26,r[2],2);r[31]=0x80030b70;next=0x8003213c;}
  break;}
 case 53:if(!stack_writable(sp+16,4)||!disjoint(sp+16,4,0x8009e888,4))return 0;r[5]=r[6]=1;r[16]=rd(h,0x8009e888,4);r[7]=0;room_store(h,pc+20,sp+16,0,4);r[2]=r[16]+12;r[1]=0x800a0000;room_store(h,pc+32,0x8009e888,r[2],4);r[31]=0x80031fb0;r[4]=r[16];next=0x80070bdc;break;
 case 54:p=rd(h,0x8009e78c,4);q=r[16];if(!writable(p+128,4)||!writable(q,4))return 0;r[5]=0xffffff;r[6]=0xff000000;r[4]=p;r[3]=(rd(h,q,4)&r[6])|(rd(h,p+128,4)&r[5]);room_store(h,pc+40,q,r[3],4);r[16]&=r[5];r[2]=(rd(h,p+128,4)&r[6])|r[16];room_store(h,pc+60,p+128,r[2],4);break;
 case 55:if(!stack_writable(sp+88,4)||!guest(sp+80,4,4))return 0;p=rd(h,sp+80,4);if(!guest(p,2,2)||!disjoint(p,2,sp+88,4))return 0;r[15]=rd(h,sp+88,4)+1;room_store(h,pc+12,sp+88,r[15],4);r[15]=p;r[4]=rd(h,p,2);r[2]=(uint32_t)(int32_t)(int16_t)r[4];next=(int32_t)r[2]>=0?0x800302d0:0x80032018;break;
 case 56:if(!guest(sp+128,40,4))return 0;r[15]=0x801014c8;light_matrix(h,r[15],pc);r[31]=rd(h,sp+164,4);r[30]=rd(h,sp+160,4);for(unsigned i=0;i<8;i++)r[23-i]=rd(h,sp+156-4*i,4);r[29]=sp+168;next=r[31];break;
 default:return 0;}
 finish(h,n,pc+4*(n-1),next);h->ldreg=ld;h->ldval=lv;lighting_hits[k]++;return 1;
}
#undef RS

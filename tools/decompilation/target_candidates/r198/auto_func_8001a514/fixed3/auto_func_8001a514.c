extern int libapi_open(int,int),libapi_lseek(int,int,int),libapi_write(int,const unsigned char*,int),libapi_read(int,unsigned char*,int),libapi_close(int);
extern unsigned short xbuild_8006a038(unsigned short,unsigned char);
extern void auto_func_800194bc(const char*,const unsigned char*);
extern const char mismatch_message[];
int auto_func_8001a514(int filename,const unsigned char *data,int sector){
 unsigned char written[128],readback[128];
 volatile int first=1,outer,attempt,fd,result,i;
 unsigned short crc;
 unsigned char *p; register unsigned char *rb __asm__("$23")=readback;
 p=written;
 do{*p++=*data++;}while(p<written+128);
 if(sector>=2){sector=sector*2-2;crc=0;p=written;do{crc=xbuild_8006a038(crc,*p++);}while(p<written+126);written[126]=crc;written[127]=crc>>8;}
 for(;;){
  __asm__ volatile("" : "=r"(rb):"0"(rb)); outer=9;
  do{
   --outer;attempt=5;
   do{--attempt;result=-1;fd=libapi_open(filename,2);if(fd!=-1&&libapi_lseek(fd,sector<<7,0)!=-1){result=libapi_write(fd,written,128);libapi_close(fd);}}while(result!=128&&attempt>0);
   attempt=9;
   do{--attempt;result=-1;for(i=127;i>=0;i--)rb[i]=225;fd=libapi_open(filename,1);if(fd!=-1&&libapi_lseek(fd,sector<<7,0)!=-1){result=libapi_read(fd,readback,128);libapi_close(fd);}}while(result!=128&&attempt>0);
   p=rb; for(i=0;i<128;i++){if(written[i]!=*p++){auto_func_800194bc(mismatch_message,p);break;}}
  }while(i!=128&&outer>0);
  if(i!=128)return -1;
  sector++;if(!first)return 0;first=0;
 }
}

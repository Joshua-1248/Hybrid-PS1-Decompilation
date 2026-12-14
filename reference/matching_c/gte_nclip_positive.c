int gte_nclip_positive(unsigned a,unsigned b,unsigned c){
 int result;
 __asm__ volatile("mtc2 %1,$12\n\tmtc2 %3,$14\n\tmtc2 %2,$13\n\tnop\n\tnop\n\t.word 0x4b400006\n\tswc2 $24,%0" : "=m"(result):"r"(a),"r"(b),"r"(c));
 return result>0;
}

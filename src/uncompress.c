/* Adapted from Ken Silverman's CACHE1D.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
extern char *lzwbuf1;
extern short *lzwbuf2,*lzwbuf3;
typedef char cache_lzw_long_is_32[(sizeof(long)==4)?1:-1];
typedef char cache_lzw_short_is_16[(sizeof(short)==2)?1:-1];
long uncompress(char *lzwinbuf, long compleng, char *lzwoutbuf);
#pragma aux uncompress modify exact [eax ebx edx]
long uncompress(char *lzwinbuf,long compleng,char *lzwoutbuf) {
 long strtot,currstr,numbits,oneupnumbits;
 long i,dat,leng,bitcnt,outbytecnt,*longptr;
 short *shortptr;
 shortptr=(short *)lzwinbuf;
 strtot=(*(long *)lzwinbuf)>>16;
 if(strtot==0) goto raw_copy;
 for(i=255;i>=0;i--) {lzwbuf2[i]=i;lzwbuf3[i]=i;}
 currstr=256;bitcnt=32;outbytecnt=0;numbits=8;oneupnumbits=256;
decode:
 longptr=(long *)&lzwinbuf[bitcnt>>3];
 dat=(longptr[0]>>(bitcnt&7))&(oneupnumbits-1);
 bitcnt+=numbits;
 if((dat&((oneupnumbits>>1)-1))>((currstr-1)&((oneupnumbits>>1)-1))) goto shorten;
record:
 lzwbuf3[currstr]=dat;leng=0;
expand_test:
 if(dat<256) goto write_output;
 lzwbuf1[leng]=lzwbuf2[dat];++leng;dat=lzwbuf3[dat];goto expand_test;
raw_copy:
 /* Preserve the original forward DWORD copy and padded byte count. */
 {long *source=(long *)(lzwinbuf+4),*destination=(long *)lzwoutbuf;
  long words=(compleng-1)>>2;while(words--) *destination++=*source++;}
 goto return_length;
shorten:
 dat&=(oneupnumbits>>1)-1;--bitcnt;goto record;
write_output:
 lzwoutbuf[outbytecnt++]=dat;
 i=leng-1;
reverse_test:
 if(i<0) goto dictionary;
 lzwoutbuf[outbytecnt++]=lzwbuf1[i];--i;goto reverse_test;
dictionary:
 lzwbuf2[currstr-1]=dat;lzwbuf2[currstr]=dat;++currstr;
 if(currstr>oneupnumbits) {++numbits;oneupnumbits<<=1;}
 if(currstr<strtot) goto decode;
return_length:
 return (long)shortptr[0];
}

/* Adapted from Ken Silverman's CACHE1D.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
void *memset(void *,int,unsigned long);
#pragma intrinsic(memset)
extern char *lzwbuf1;
extern short *lzwbuf2,*lzwbuf3;
typedef char cache_lzw_long_is_32[(sizeof(long)==4)?1:-1];
typedef char cache_lzw_short_is_16[(sizeof(short)==2)?1:-1];
long compress(char *lzwinbuf, long uncompleng, char *lzwoutbuf);
#pragma aux compress modify exact [eax ebx edx]
long compress(char *lzwinbuf,long uncompleng,char *lzwoutbuf) {
 long i,addr,newaddr,addrcnt,zx,*longptr;
 long bytecnt1,bitcnt,numbits,oneupnumbits;
 short *shortptr,prefix;
 for(i=255;i>=0;i--) {lzwbuf1[i]=i;lzwbuf3[i]=(i+1)&255;}
 memset(lzwbuf2,-1,512);
 memset(lzwoutbuf,0,((uncompleng+18)>>2)<<2);
 addrcnt=256;bytecnt1=0;bitcnt=32;numbits=8;oneupnumbits=256;
next_string:
 addr=lzwinbuf[bytecnt1];
next_character:
 ++bytecnt1;
 if(bytecnt1!=uncompleng) goto search_prefix;
record:
 lzwbuf1[addrcnt]=lzwinbuf[bytecnt1];lzwbuf2[addrcnt]=-1;lzwbuf3[addrcnt]=-1;
 longptr=(long *)&lzwoutbuf[bitcnt>>3];longptr[0]|=addr<<(bitcnt&7);
 bitcnt+=numbits;
 if((addr&((oneupnumbits>>1)-1))>((addrcnt-1)&((oneupnumbits>>1)-1))) --bitcnt;
 ++addrcnt;
 if(addrcnt>oneupnumbits) {++numbits;oneupnumbits<<=1;}
 if(bytecnt1<uncompleng && bitcnt<(uncompleng<<3)) goto next_string;
 longptr=(long *)&lzwoutbuf[bitcnt>>3];longptr[0]|=addr<<(bitcnt&7);
 bitcnt+=numbits;
 if((addr&((oneupnumbits>>1)-1))>((addrcnt-1)&((oneupnumbits>>1)-1))) --bitcnt;
 shortptr=(short *)lzwoutbuf;shortptr[0]=(short)uncompleng;
 if(((bitcnt+7)>>3)<uncompleng) goto compressed;
 shortptr[1]=0;
 for(i=0;i<uncompleng;i++) lzwoutbuf[i+4]=lzwinbuf[i];
 return uncompleng+4;
search_prefix:
 /* Keep dictionary byte offsets explicit for the original addressing. */
 if((prefix=(*(short *)((long)lzwbuf2+(addr<<1))))<0) {(*(short *)((long)lzwbuf2+(addr<<1)))=addrcnt;goto record;}
 newaddr=prefix;
search_sibling:
 if(lzwbuf1[newaddr]==lzwinbuf[bytecnt1]) goto sibling_found;
 zx=(*(short *)((long)lzwbuf3+(newaddr<<1)));
 if(zx<0) {(*(short *)((long)lzwbuf3+(newaddr<<1)))=addrcnt;goto sibling_found;}
 newaddr=zx;goto search_sibling;
sibling_found:
 if((*(short *)((long)lzwbuf3+(newaddr<<1)))==addrcnt) goto record;
 addr=newaddr;if(addr>=0) goto next_character;
 goto record;
compressed:
 shortptr[1]=(short)addrcnt;return (bitcnt+7)>>3;
}

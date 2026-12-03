/* Adapted from Ken Silverman's ENGINE.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
#define max(a,b) (((a)>(b))?(a):(b))
#define tile_size(a,i) ((*(long *)((char *)&a[i]-2))>>16)
typedef char tile_view_long_is_32[(sizeof(long)==4)?1:-1];
typedef char tile_view_char_is_unsigned[(((char)255)==255)?1:-1];
extern short tilesizx[],tilesizy[],startumost[],startdmost[],bakumost[],bakdmost[];
extern long setviewcnt,bakxsiz[4],bakysiz[4],bakvidoption[4],bakframeplace[4];
extern long bakwindowx1[4],bakwindowy1[4],bakwindowx2[4],bakwindowy2[4];
extern long frameplace,waloff[],windowx1,windowx2,windowy1,windowy2,ylookup[],bytesperline;
extern char vidoption;
void *memcpy(void *,const void *,unsigned long);
#pragma intrinsic(memcpy)
#define copybufbyte(s,d,n) memcpy((void *)(d),(const void *)(s),(unsigned long)(n))
#define swapchar(a,b) {char va=*(a),vb=*(b);*(b)=va;*(a)=vb;}
#define swapchar2(a,b,n) {unsigned short pair=*(unsigned short *)(a);char lo=*(b),hi;*(b)=(char)pair;hi=(b)[n];(b)[n]=(char)(pair>>8);*(unsigned short *)(a)=(unsigned short)((unsigned char)lo|((unsigned short)(unsigned char)hi<<8));}
void setview(long,long,long,long);
#pragma aux setview modify exact [eax ebx ecx edx]
void setaspect(long,long);
#pragma aux setaspect modify exact [eax edx]
void setvlinebpl(long);
#pragma aux setvlinebpl modify exact []
void setviewback(void);
#pragma aux setviewback modify exact [eax]
void setviewback(void)
{
	long i, j, k, xsiz, ysiz;

	if (setviewcnt <= 0) return;
	setviewcnt--;

	setview(bakwindowx1[setviewcnt],bakwindowy1[setviewcnt],
			  bakwindowx2[setviewcnt],bakwindowy2[setviewcnt]);
	copybufbyte(&bakumost[windowx1],&startumost[windowx1],(windowx2-windowx1+1)*sizeof(startumost[0]));
	copybufbyte(&bakdmost[windowx1],&startdmost[windowx1],(windowx2-windowx1+1)*sizeof(startdmost[0]));
	vidoption = bakvidoption[setviewcnt];
	frameplace = bakframeplace[setviewcnt];
	if (setviewcnt == 0)
		k = bakxsiz[0];
	else
		k = max(bakxsiz[setviewcnt-1],bakxsiz[setviewcnt]);
	j = 0; for(i=0;i<=k;i++) ylookup[i] = j, j += bytesperline;
	setvlinebpl(bytesperline);
}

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
void *memcpy(void *,const void *,unsigned int);
#pragma intrinsic(memcpy)
#define copybufbyte(s,d,n) memcpy((void *)(d),(const void *)(s),(unsigned int)(n))
#define swapchar(a,b) {char va=*(a),vb=*(b);*(b)=va;*(a)=vb;}
#define swapchar2(a,b,n) {unsigned short pair=*(unsigned short *)(a);char lo=*(b),hi;*(b)=(char)pair;hi=(b)[n];(b)[n]=(char)(pair>>8);*(unsigned short *)(a)=(unsigned short)((unsigned char)lo|((unsigned short)(unsigned char)hi<<8));}
void setview(long,long,long,long);
#pragma aux setview modify exact [eax ebx ecx edx]
void setaspect(long,long);
#pragma aux setaspect modify exact [eax edx]
void setvlinebpl(long);
#pragma aux setvlinebpl modify exact []
void squarerotatetile(short);
#pragma aux squarerotatetile modify exact [eax]
void squarerotatetile(short tilenume)
{
	long i, j, k, xsiz, ysiz;
	char *ptr1, *ptr2;

	xsiz = tile_size(tilesizx,tilenume); ysiz = tile_size(tilesizy,tilenume);

		//supports square tiles only for rotation part
	if (xsiz == ysiz)
	{
		k = (xsiz<<1);
		for(i=xsiz-1;i>=0;i--)
		{
			ptr1 = (char *)(waloff[tilenume]+i*(xsiz+1)); ptr2 = ptr1;
			if ((i&1) != 0) { ptr1--; ptr2 -= xsiz; swapchar(ptr1,ptr2); }
			for(j=(i>>1)-1;j>=0;j--)
				{ ptr1 -= 2; ptr2 -= k; swapchar2(ptr1,ptr2,xsiz); }
		}
	}
}

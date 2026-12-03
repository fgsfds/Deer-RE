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
void copy_boundary(void);
#pragma aux copy_boundary = modify exact [eax ebx ecx esi edi]
#define copybufbyte(s,d,n) (memcpy((void *)(d),(const void *)(s),(unsigned long)(n)),copy_boundary())
#define swapchar(a,b) {char va=*(a),vb=*(b);*(b)=va;*(a)=vb;}
#define swapchar2(a,b,n) {unsigned short pair=*(unsigned short *)(a);char lo=*(b),hi;*(b)=(char)pair;hi=(b)[n];(b)[n]=(char)(pair>>8);*(unsigned short *)(a)=(unsigned short)((unsigned char)lo|((unsigned short)(unsigned char)hi<<8));}
void setview(long,long,long,long);
#pragma aux setview modify exact [eax ebx ecx edx]
void setaspect(long,long);
#pragma aux setaspect modify exact [eax edx]
void setvlinebpl(long);
#pragma aux setvlinebpl modify exact []
void setviewtotile(short,long,long);
#pragma aux setviewtotile modify exact [eax ebx edx]
void setviewtotile(short tilenume, long xsiz, long ysiz)
{
	long i, j;

		//DRAWROOMS TO TILE BACKUP&SET CODE
	tilesizx[tilenume] = xsiz; tilesizy[tilenume] = ysiz;
	bakxsiz[setviewcnt] = xsiz; bakysiz[setviewcnt] = ysiz;
	bakvidoption[setviewcnt] = vidoption; vidoption = 2;
	bakframeplace[setviewcnt] = frameplace; frameplace = waloff[tilenume];
	bakwindowx1[setviewcnt] = windowx1; bakwindowy1[setviewcnt] = windowy1;
	bakwindowx2[setviewcnt] = windowx2; bakwindowy2[setviewcnt] = windowy2;
	copybufbyte(&startumost[windowx1],&bakumost[windowx1],(windowx2-windowx1+1)*sizeof(bakumost[0]));
	copybufbyte(&startdmost[windowx1],&bakdmost[windowx1],(windowx2-windowx1+1)*sizeof(bakdmost[0]));
	setview(0,0,ysiz-1,xsiz-1);
	setaspect(65536,65536);
	j = 0; for(i=0;i<=xsiz;i++) { ylookup[i] = j, j += ysiz; }
	setvlinebpl(ysiz);
	setviewcnt++;
}

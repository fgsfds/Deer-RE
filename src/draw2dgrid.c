/* Adapted from Ken Silverman's ENGINE.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char grid_long_is_32[(sizeof(long)==4)?1:-1];
typedef char grid_char_is_unsigned[(((char)255)==255)?1:-1];
extern long ydim16,pageoffset;
extern char pow2char[];
void draw2dgrid(long posxe,long posye,short ange,long zoome,short gride);
#pragma aux draw2dgrid modify exact [eax ebx ecx edx]
extern void drawline16(long,long,long,long,char);
#pragma aux drawline16 modify exact [eax ebx ecx edx]
#pragma aux mulscale14 =\
	"imul edx",\
	"shrd eax, edx, 14",\
	parm nomemory [eax][edx]\
	modify exact [eax edx]\

#pragma aux grid_out16 = "out dx, ax" parm [edx][eax] modify exact []
#define setcolor16(c) grid_out16(0x3ce,(unsigned short)((c)<<8))
#pragma aux koutp =\
	"out dx, al",\
	parm [edx][eax]\
	modify exact \

volatile unsigned char *grid_addr(long);
#pragma aux grid_addr = parm [edi] value [edi] modify exact []
/* The first read loads VGA latches; stores use the length byte. */
#define vlin16first(p,n) {volatile unsigned char *vp=grid_addr(p);unsigned long vn=(n),vq=vn>>2;unsigned char vb=(unsigned char)vn;(void)*vp;do{vp[0]=vb;vp[80]=vb;vp[160]=vb;vp[240]=vb;vp=grid_addr((long)vp+320);}while(--vq);vq=vn&3;if(vq)do{*vp=vb;vp=grid_addr((long)vp+80);}while(--vq);}
void draw2dgrid(long posxe, long posye, short ange, long zoome, short gride)
{
	long i, xp1, yp1, xp2, yp2, tempy, templong;
	char mask;

	if (gride > 0)
	{
		yp1 = 200-mulscale14(posye+131072,zoome);
		if (yp1 < 0) yp1 = 0;
		yp2 = 200-mulscale14(posye-131072,zoome);
		if (yp2 >= ydim16) yp2 = ydim16-1;

		if ((yp1 < ydim16) && (yp2 >= 0) && (yp2 >= yp1))
		{
			setcolor16(8);
			koutp(0x3ce,0x8);

			templong = ((yp1*640+pageoffset)>>3)+0xa0000;
			tempy = yp2-yp1+1;
			mask = 0;
			xp1 = 320-mulscale14(posxe+131072,zoome);

			for(i=-131072;i<=131072;i+=(2048>>gride))
			{
				xp2 = xp1;
				xp1 = 320-mulscale14(posxe-i,zoome);

				if (xp1 >= 640) break;
				if (xp1 >= 0)
				{
					if ((xp1|7) != (xp2|7))
					{
						koutp(0x3cf,mask);
						if (((xp2>>3) >= 0) && ((xp2>>3) < 80))
							vlin16first(templong+(xp2>>3),tempy);
						mask = 0;
					}
					mask |= pow2char[xp1&7^7];
				}
			}
			if ((i >= 131072) && (xp1 < 640))
				xp2 = xp1;
			if ((mask != 0) && ((xp2>>3) >= 0) && ((xp2>>3) < 80))
			{
				koutp(0x3cf,mask);
				vlin16first(templong+(xp2>>3),tempy);
			}
		}

		xp1 = mulscale14(posxe+131072,zoome);
		xp2 = mulscale14(posxe-131072,zoome);
		tempy = 0x80000000;
		for(i=-131072;i<=131072;i+=(2048>>gride))
		{
			yp1 = (((posye-i)*zoome)>>14);
			if (yp1 != tempy)
			{
				if ((yp1 > 200-ydim16) && (yp1 <= 200))
				{
					drawline16(320-xp1,200-yp1,320-xp2,200-yp1,8);
					tempy = yp1;
				}
			}
		}
	}
}

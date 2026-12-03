/* Adapted from Ken Silverman's ENGINE.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char view_setup_long_is_32[(sizeof(long)==4)?1:-1];
extern long windowx1,windowx2,windowy1,windowy2,wx1,wx2,wy1,wy2;
extern long xdimen,halfxdimen,xdimenrecip,ydimen,xdim,ydim,bytesperline,viewoffset;
extern long stereomode,stereopixelwidth,ostereopixelwidth,viewingrange,viewingrangerecip,yxaspect,xyaspect,xdimenscale,xdimscale;
extern short startumost[],startdmost[];
extern char vidoption;
void setaspect(long,long);
#pragma aux setaspect modify exact [eax edx]
void setview(long,long,long,long);
#pragma aux setview modify exact [eax ebx ecx edx]
#pragma aux divscale32 = "xor eax, eax" "idiv ebx" parm nomemory [edx] [ebx] modify exact [eax edx]
#pragma aux divscale16 = "mov edx, eax" "sar edx, 16" "shl eax, 16" "idiv ebx" parm nomemory [eax] [ebx] modify exact [eax edx]
void setview(long x1, long y1, long x2, long y2)
{
	long i, j;

	windowx1 = x1; wx1 = (x1<<12);
	windowy1 = y1; wy1 = (y1<<12);
	windowx2 = x2; wx2 = ((x2+1)<<12);
	windowy2 = y2; wy2 = ((y2+1)<<12);

	xdimen = (x2-x1)+1; halfxdimen = (xdimen>>1);
	xdimenrecip = divscale32(1L,xdimen);
	ydimen = (y2-y1)+1;

	setaspect(65536L,(long)divscale16(ydim*320L,xdim*200L));

	for(i=0;i<windowx1;i++) { startumost[i] = 1, startdmost[i] = 0; }
	for(i=windowx1;i<=windowx2;i++)
		{ startumost[i] = windowy1, startdmost[i] = windowy2+1; }
	for(i=windowx2+1;i<xdim;i++) { startumost[i] = 1, startdmost[i] = 0; }

	viewoffset = windowy1*bytesperline + windowx1;

	if ((stereomode) || (vidoption == 6))
	{
		ostereopixelwidth = stereopixelwidth;
		xdimen = (windowx2-windowx1+1)+(stereopixelwidth<<1); halfxdimen = (xdimen>>1);
		xdimenrecip = divscale32(1L,xdimen);
		setaspect((long)divscale16(xdimen,windowx2-windowx1+1),yxaspect);
	}
}

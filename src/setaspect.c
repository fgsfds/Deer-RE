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
#pragma aux divscale32 = "xor eax, eax" "idiv ebx" parm nomemory [edx] [ebx] modify exact [eax edx]
#pragma aux scale = "imul edx" "idiv ecx" parm nomemory [eax] [edx] [ecx] modify exact [eax edx]
void setaspect(long daxrange, long daaspect)
{
	viewingrange = daxrange;
	viewingrangerecip = divscale32(1L,daxrange);

	yxaspect = daaspect;
	xyaspect = divscale32(1,yxaspect);
	xdimenscale = scale(xdimen,yxaspect,320);
	xdimscale = scale(320,xyaspect,xdimen);
}

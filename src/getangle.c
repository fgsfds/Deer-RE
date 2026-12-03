/* Adapted from Ken Silverman's ENGINE.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char engine_math_long_is_32[(sizeof(long)==4)?1:-1];
extern short radarang[];
#pragma aux klabs =\
	"test eax, eax",\
	"jns skipnegate",\
	"neg eax",\
	"skipnegate:",\
	parm nomemory [eax]\
 modify exact [eax]
#define radar_value(i) ((*(long *)((char *)&radarang[(i)]-2))>>16)
long getangle(long xvect, long yvect);
#pragma aux getangle modify exact [eax edx]
#pragma aux scale = "imul edx" "idiv ecx" parm nomemory [eax] [edx] [ecx] modify exact [eax edx]
long getangle(long xvect, long yvect)
{
	if ((xvect|yvect) == 0) return(0);
	if (xvect == 0) return(512+((yvect<0)<<10));
	if (yvect == 0) return(((xvect<0)<<10));
	if (xvect == yvect) return(256+((xvect<0)<<10));
	if (xvect == -yvect) return(768+((xvect>0)<<10));
	if (klabs(xvect) > klabs(yvect))
		return(((radar_value(640+scale(160,yvect,xvect))>>6)+((xvect<0)<<10))&2047);
	return(((radar_value(640-scale(160,xvect,yvect))>>6)+512+((yvect<0)<<10))&2047);
}

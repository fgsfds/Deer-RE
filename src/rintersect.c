/* Adapted from Ken Silverman's ENGINE.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char intersection_long_is_32[(sizeof(long)==4)?1:-1];
#define INTER_BITS 16
long divscale16(long,long);
#pragma aux divscale16 = "mov edx,eax" "sar edx,16" "shl eax,16" "idiv ebx" parm nomemory [eax][ebx] value [eax] modify exact [eax edx]
long mulscale16(long,long);
#pragma aux mulscale16 = "imul edx" "shrd eax,edx,16" parm nomemory [eax][edx] value [eax] modify exact [eax edx]
long rintersect(long x1,long y1,long z1,long vx,long vy,long vz,long x3,long y3,long x4,long y4,long *intx,long *inty,long *intz);
#pragma aux rintersect parm [eax][edx][ebx][ecx] value [eax] modify exact [eax ebx ecx edx]
long rintersect(long x1,long y1,long z1,long vx,long vy,long vz,long x3,long y3,long x4,long y4,long *intx,long *inty,long *intz)
{     //p1 towards p2 is a ray
	long x34, y34, x31, y31, bot, topt, topu, t;

	x34 = x3-x4; y34 = y3-y4;
	bot = vx*y34 - vy*x34;
	if (bot >= 0)
	{
		if (bot == 0) return(0);
		x31 = x3-x1; y31 = y3-y1;
		topt = x31*y34 - y31*x34; if (topt < 0) return(0);
		topu = vx*y31 - vy*x31; if ((topu < 0) || (topu >= bot)) return(0);
	}
	else
	{
		x31 = x3-x1; y31 = y3-y1;
		topt = x31*y34 - y31*x34; if (topt > 0) return(0);
		topu = vx*y31 - vy*x31; if ((topu > 0) || (topu <= bot)) return(0);
	}
	t = divscale16(topt,bot);
	*intx = x1 + mulscale16(vx,t);
	*inty = y1 + mulscale16(vy,t);
	*intz = z1 + mulscale16(vz,t);
	return(1);
}

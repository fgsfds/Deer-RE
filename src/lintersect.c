/* Adapted from Ken Silverman's ENGINE.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char intersection_long_is_32[(sizeof(long)==4)?1:-1];
#define INTER_BITS 24
long divscale24(long,long);
#pragma aux divscale24 = "mov edx,eax" "sar edx,8" "shl eax,24" "idiv ebx" parm nomemory [eax][ebx] value [eax] modify exact [eax edx]
long mulscale24(long,long);
#pragma aux mulscale24 = "imul edx" "shrd eax,edx,24" parm nomemory [eax][edx] value [eax] modify exact [eax edx]
long lintersect(long x1,long y1,long z1,long x2,long y2,long z2,long x3,long y3,long x4,long y4,long *intx,long *inty,long *intz);
#pragma aux lintersect parm [eax][edx][ebx][ecx] value [eax] modify exact [eax ebx ecx edx]
long lintersect(long x1,long y1,long z1,long x2,long y2,long z2,long x3,long y3,long x4,long y4,long *intx,long *inty,long *intz)
{     //p1 to p2 is a line segment
	long x21, y21, x34, y34, x31, y31, bot, topt, topu, t;

	x21 = x2-x1; x34 = x3-x4;
	y21 = y2-y1; y34 = y3-y4;
	bot = x21*y34 - y21*x34;
	if (bot >= 0)
	{
		if (bot == 0) return(0);
		x31 = x3-x1; y31 = y3-y1;
		topt = x31*y34 - y31*x34; if ((topt < 0) || (topt >= bot)) return(0);
		topu = x21*y31 - y21*x31; if ((topu < 0) || (topu >= bot)) return(0);
	}
	else
	{
		x31 = x3-x1; y31 = y3-y1;
		topt = x31*y34 - y31*x34; if ((topt > 0) || (topt <= bot)) return(0);
		topu = x21*y31 - y21*x31; if ((topu > 0) || (topu <= bot)) return(0);
	}
	t = divscale24(topt,bot);
	*intx = x1 + mulscale24(x21,t);
	*inty = y1 + mulscale24(y21,t);
	*intz = z1 + mulscale24(z2-z1,t);
	return(1);
}

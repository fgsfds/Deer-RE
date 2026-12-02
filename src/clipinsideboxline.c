/* Adapted from Ken Silverman's ENGINE.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char engine_helper_long_is_32[(sizeof(long)==4)?1:-1];
long clipinsideboxline(long,long,long,long,long,long,long);
#pragma aux clipinsideboxline modify exact [eax ebx ecx edx]
long clipinsideboxline(long x, long y, long x1, long y1, long x2, long y2, long walldist)
{
	long r,side1,side2,farx;

	r = (walldist<<1);

	x1 += walldist-x; x2 += walldist-x;
	if ((x1 < 0) && (x2 < 0)) return(0);
	if ((x1 >= r) && (x2 >= r)) return(0);

	y1 += walldist-y; y2 += walldist-y;
	if ((y1 < 0) && (y2 < 0)) return(0);
	if ((y1 >= r) && (y2 >= r)) return(0);

	x2 -= x1; y2 -= y1;
 side1=(long)((unsigned long)x2*(unsigned long)(walldist-y1));side2=(long)((unsigned long)y2*(unsigned long)(walldist-x1));farx=(long)((unsigned long)x2*(unsigned long)(r-y1));
 if(side1<side2) goto back;
 if(x2<=0) goto front_nonpositive_x;
 x2*= -y1;
front_y:
 if(y2<=0) goto front_nonpositive_y;
 y2*=r-x1;
front_compare:
 if(x2>=y2) goto zero;
 return 1;
zero:
 return 0;
front_nonpositive_x:
 x2=farx;goto front_y;
front_nonpositive_y:
 y2*= -x1;goto front_compare;
back:
 if(x2<=0) goto back_nonpositive_x;
 x2=farx;
back_y:
 if(y2<=0) goto back_nonpositive_y;
 y2*= -x1;
back_compare:
 return (x2>=y2)<<1;
back_nonpositive_x:
 x2*= -y1;goto back_y;
back_nonpositive_y:
 y2*=r-x1;goto back_compare;
}

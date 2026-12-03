/* Adapted from Ken Silverman's ENGINE.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char engine_rotate_long_is_32[(sizeof(long)==4)?1:-1];
extern short sintable[2048];
#define sine_value(i) ((*(long *)((char *)&sintable[(i)]-2))>>16)
long dmulscale14(long,long,long,long);
#pragma aux dmulscale14 = \
 "imul edx" \
 "mov ebx,eax" \
 "mov eax,esi" \
 "mov esi,edx" \
 "imul edi" \
 "add eax,ebx" \
 "adc edx,esi" \
 "shrd eax,edx,14" \
 parm nomemory [eax][edx][esi][edi] modify exact [eax ebx edx esi]

#define angle_value(a) ((*(long *)((char *)&(a)-2))>>16)
void rotatepoint(long xpivot,long ypivot,long x,long y,short angle,long *x2,long *y2);
#pragma aux rotatepoint parm [eax][edx][ebx][ecx] modify exact [eax ebx ecx edx]
void rotatepoint(long xpivot,long ypivot,long x,long y,short angle,long *x2,long *y2)
{
    long dacos,dasin;
    dacos=sine_value((angle_value(angle)+2560)&2047);
    dasin=sine_value((angle_value(angle)+2048)&2047);
    x-=xpivot;y-=ypivot;
    *x2=dmulscale14(x,dacos,-y,dasin)+xpivot;
    *y2=dmulscale14(y,dacos,x,dasin)+ypivot;
}

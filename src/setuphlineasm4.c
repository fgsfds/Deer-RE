/* Adapted from Ken Silverman's A.ASM (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char renderer_shift_long_is_32[(sizeof(long)==4)?1:-1];
extern volatile unsigned long a_patch_02ac;
extern volatile unsigned long a_patch_02cb;
extern volatile unsigned long a_patch_02f6;
extern volatile unsigned long a_patch_0312;
extern volatile unsigned long a_patch_02b2;
extern volatile unsigned long a_patch_02d1;
extern volatile unsigned long a_patch_02fc;
extern volatile unsigned long a_patch_0318;
void setuphlineasm4(unsigned long xstep,unsigned long ystep);
#pragma aux setuphlineasm4 parm [eax][ebx] modify exact [eax ebx]
/* sethlinesizes patches the emitted rotate immediate at A+0x182. */
#ifndef HLINE_XBITS
#define HLINE_XBITS 6
#endif
void setuphlineasm4(unsigned long xstep,unsigned long ystep)
{
    xstep=(xstep<<(HLINE_XBITS&31))|(xstep>>((32-HLINE_XBITS)&31));
    a_patch_02ac = xstep;
    a_patch_02cb = xstep;
    ystep=(ystep&0xffffff00UL)|(xstep&255);
    a_patch_02f6 = xstep;
    a_patch_0312 = xstep;
    a_patch_02b2 = ystep;
    a_patch_02d1 = ystep;
    a_patch_02fc = ystep;
    a_patch_0318 = ystep;
}

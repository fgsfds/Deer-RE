/* Adapted from Ken Silverman's A.ASM (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char renderer_shift_long_is_32[(sizeof(long)==4)?1:-1];
extern volatile unsigned char a_patch_04c8;
extern volatile unsigned char a_patch_04ee;
extern volatile unsigned char a_patch_0805;
extern volatile unsigned char a_patch_082a;
extern volatile unsigned char a_patch_0884;
extern volatile unsigned char a_patch_0889;
extern volatile unsigned char a_patch_0897;
extern volatile unsigned char a_patch_0892;
extern volatile unsigned char a_patch_0762;
extern volatile unsigned char a_patch_0765;
extern volatile unsigned char a_patch_07cd;
extern volatile unsigned char a_patch_07d0;
extern volatile unsigned long a_patch_080a;
extern volatile unsigned long a_patch_083e;
void setupvlineasm(unsigned char xbits);
/* ECX is conservative here; the guarded native frame restores it. */
#pragma aux setupvlineasm parm [eax] modify exact [eax ecx]
void setupvlineasm(unsigned char xbits)
{
    /* DOS/x86 shifts use the low five count bits. */
    unsigned long mask;
    a_patch_04c8 = (unsigned char)xbits;
    a_patch_04ee = (unsigned char)xbits;
    a_patch_0805 = (unsigned char)xbits;
    a_patch_082a = (unsigned char)xbits;
    a_patch_0884 = (unsigned char)xbits;
    a_patch_0889 = (unsigned char)xbits;
    a_patch_0897 = (unsigned char)(xbits-16);
    xbits=(unsigned char)(0UL-xbits);
    a_patch_0892 = (unsigned char)xbits;
    a_patch_0762 = (unsigned char)xbits;
    a_patch_0765 = (unsigned char)xbits;
    a_patch_07cd = (unsigned char)xbits;
    a_patch_07d0 = (unsigned char)xbits;
    mask=(1UL<<xbits)-1;
    a_patch_080a = mask;
    a_patch_083e = mask;
}

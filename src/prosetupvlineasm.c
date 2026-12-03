/* Adapted from Ken Silverman's A.ASM (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char renderer_shift_long_is_32[(sizeof(long)==4)?1:-1];
extern volatile unsigned char a_patch_04c8;
extern volatile unsigned char a_patch_04ee;
extern volatile unsigned char a_patch_09f5;
extern volatile unsigned char a_patch_0a28;
extern volatile unsigned char a_patch_0a8b;
extern volatile unsigned char a_patch_0a90;
extern volatile unsigned char a_patch_0a9e;
extern volatile unsigned char a_patch_0a99;
extern volatile unsigned char a_patch_0957;
extern volatile unsigned char a_patch_095a;
extern volatile unsigned char a_patch_09bf;
extern volatile unsigned char a_patch_09c2;
extern volatile unsigned long a_patch_09fa;
extern volatile unsigned long a_patch_0a39;
void prosetupvlineasm(unsigned char xbits);
/* ECX is conservative here; the guarded native frame restores it. */
#pragma aux prosetupvlineasm parm [eax] modify exact [eax ecx]
void prosetupvlineasm(unsigned char xbits)
{
    /* DOS/x86 shifts use the low five count bits. */
    unsigned long mask;
    a_patch_04c8 = (unsigned char)xbits;
    a_patch_04ee = (unsigned char)xbits;
    a_patch_09f5 = (unsigned char)xbits;
    a_patch_0a28 = (unsigned char)xbits;
    a_patch_0a8b = (unsigned char)xbits;
    a_patch_0a90 = (unsigned char)xbits;
    a_patch_0a9e = (unsigned char)(xbits-16);
    xbits=(unsigned char)(0UL-xbits);
    a_patch_0a99 = (unsigned char)xbits;
    a_patch_0957 = (unsigned char)xbits;
    a_patch_095a = (unsigned char)xbits;
    a_patch_09bf = (unsigned char)xbits;
    a_patch_09c2 = (unsigned char)xbits;
    mask=(1UL<<xbits)-1;
    a_patch_09fa = mask;
    a_patch_0a39 = mask;
}

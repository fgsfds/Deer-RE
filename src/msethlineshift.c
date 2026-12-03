/* Adapted from Ken Silverman's A.ASM (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char renderer_shift_long_is_32[(sizeof(long)==4)?1:-1];
extern volatile unsigned char a_patch_0f2f;
extern volatile unsigned char a_patch_0f33;
extern volatile unsigned char a_patch_0f8d;
extern volatile unsigned char a_patch_0f91;
extern volatile unsigned char a_patch_0fa6;
extern volatile unsigned char a_patch_0faa;
void msethlineshift(unsigned char xbits,unsigned char ybits);
#pragma aux msethlineshift parm [eax][ebx] modify exact [eax]
void msethlineshift(unsigned char xbits,unsigned char ybits)
{
    xbits=(unsigned char)(0UL-xbits);
    a_patch_0f2f = (unsigned char)xbits;
    a_patch_0f33 = (unsigned char)ybits;
    a_patch_0f8d = (unsigned char)xbits;
    a_patch_0f91 = (unsigned char)ybits;
    a_patch_0fa6 = (unsigned char)xbits;
    a_patch_0faa = (unsigned char)ybits;
}

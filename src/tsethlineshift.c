/* Adapted from Ken Silverman's A.ASM (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char renderer_shift_long_is_32[(sizeof(long)==4)?1:-1];
extern volatile unsigned char a_patch_1091;
extern volatile unsigned char a_patch_1095;
extern volatile unsigned char a_patch_10e3;
extern volatile unsigned char a_patch_10e7;
extern volatile unsigned char a_patch_10fc;
extern volatile unsigned char a_patch_1100;
void tsethlineshift(unsigned char xbits,unsigned char ybits);
#pragma aux tsethlineshift parm [eax][ebx] modify exact [eax]
void tsethlineshift(unsigned char xbits,unsigned char ybits)
{
    xbits=(unsigned char)(0UL-xbits);
    a_patch_1091 = (unsigned char)xbits;
    a_patch_1095 = (unsigned char)ybits;
    a_patch_10e3 = (unsigned char)xbits;
    a_patch_10e7 = (unsigned char)ybits;
    a_patch_10fc = (unsigned char)xbits;
    a_patch_1100 = (unsigned char)ybits;
}

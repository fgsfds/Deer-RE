/* Adapted from Ken Silverman's A.ASM (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char renderer_init_long_is_32[(sizeof(long)==4)?1:-1];
extern volatile unsigned char a_patch_122a;
extern volatile unsigned char a_patch_122f;
extern volatile unsigned long a_patch_125d;
extern volatile unsigned long a_patch_1263;
extern volatile unsigned long a_patch_11f8;
extern volatile unsigned long a_patch_128c;
void setuptvlineasm2(unsigned long shift,unsigned long palette1,unsigned long palette2);
#pragma aux setuptvlineasm2 parm [eax][ebx][ecx] modify exact []
void setuptvlineasm2(unsigned long shift,unsigned long palette1,unsigned long palette2)
{
    a_patch_122a = (unsigned char)shift;
    a_patch_122f = (unsigned char)shift;
    a_patch_125d = palette1;
    a_patch_1263 = palette2;
    a_patch_11f8 = palette1;
    a_patch_128c = palette2;
}

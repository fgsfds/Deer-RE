/* Adapted from Ken Silverman's A.ASM (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char renderer_init_long_is_32[(sizeof(long)==4)?1:-1];
extern volatile unsigned long a_patch_0de4;
extern volatile unsigned long a_patch_0dd2;
extern volatile unsigned long a_patch_0dfd;
extern volatile unsigned long a_patch_0dda;
extern volatile unsigned long a_patch_0e05;
extern volatile unsigned long a_patch_0df2;
void msetupspritevline(unsigned long palette,unsigned long base_step,unsigned long fraction_step,unsigned long carry_step,long packed_step,unsigned long unused);
#pragma aux msetupspritevline parm [eax][ebx][ecx][edx][esi][edi] modify exact [eax]
void msetupspritevline(unsigned long palette,unsigned long base_step,unsigned long fraction_step,unsigned long carry_step,long packed_step,unsigned long unused)
{
    a_patch_0de4 = palette;
    palette=(unsigned long)packed_step<<16;
    a_patch_0dd2 = palette;
    a_patch_0dfd = palette;
    palette=(packed_step>>16)+base_step;
    a_patch_0dda = palette;
    palette+=carry_step;
    a_patch_0e05 = palette;
    a_patch_0df2 = fraction_step;
}

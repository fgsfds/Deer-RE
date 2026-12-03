/* Adapted from Ken Silverman's A.ASM (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char renderer_init_long_is_32[(sizeof(long)==4)?1:-1];
extern volatile unsigned long a_patch_0d70;
extern volatile unsigned long a_patch_0d62;
extern volatile unsigned long a_patch_0d89;
extern volatile unsigned long a_patch_0d6a;
extern volatile unsigned long a_patch_0d91;
extern volatile unsigned long a_patch_0d7e;
void setupspritevline(unsigned long palette,unsigned long base_step,unsigned long fraction_step,unsigned long carry_step,long packed_step,unsigned long unused);
#pragma aux setupspritevline parm [eax][ebx][ecx][edx][esi][edi] modify exact [eax]
void setupspritevline(unsigned long palette,unsigned long base_step,unsigned long fraction_step,unsigned long carry_step,long packed_step,unsigned long unused)
{
    a_patch_0d70 = palette;
    palette=(unsigned long)packed_step<<16;
    a_patch_0d62 = palette;
    a_patch_0d89 = palette;
    palette=(packed_step>>16)+base_step;
    a_patch_0d6a = palette;
    palette+=carry_step;
    a_patch_0d91 = palette;
    a_patch_0d7e = fraction_step;
}

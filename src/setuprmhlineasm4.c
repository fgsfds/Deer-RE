/* Adapted from Ken Silverman's A.ASM (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char renderer_init_long_is_32[(sizeof(long)==4)?1:-1];
extern volatile unsigned long a_patch_16c4;
extern volatile unsigned long a_patch_16cc;
extern volatile unsigned long a_patch_16d2;
extern volatile unsigned long a_patch_16e3;
extern volatile unsigned long a_patch_16d8;
void setuprmhlineasm4(unsigned long x_fraction,unsigned long y_fraction,unsigned long integer_step,unsigned long palette,unsigned long tile_height,unsigned long unused);
#pragma aux setuprmhlineasm4 parm [eax][ebx][ecx][edx][esi][edi] modify exact []
void setuprmhlineasm4(unsigned long x_fraction,unsigned long y_fraction,unsigned long integer_step,unsigned long palette,unsigned long tile_height,unsigned long unused)
{
    a_patch_16c4 = x_fraction;
    a_patch_16cc = y_fraction;
    a_patch_16d2 = integer_step;
    a_patch_16e3 = palette;
    a_patch_16d8 = tile_height;
}

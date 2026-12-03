/* Adapted from Ken Silverman's A.ASM (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char renderer_init_long_is_32[(sizeof(long)==4)?1:-1];
extern volatile unsigned long a_patch_187f;
extern volatile unsigned long a_patch_18a1;
extern volatile unsigned long a_patch_18d2;
extern volatile unsigned long a_patch_1903;
extern volatile unsigned long a_patch_1939;
extern volatile unsigned long a_patch_1975;
extern volatile unsigned long a_patch_19b0;
extern volatile unsigned long a_patch_19d8;
extern volatile unsigned long a_patch_1877;
extern volatile unsigned long a_patch_1896;
extern volatile unsigned long a_patch_18be;
extern volatile unsigned long a_patch_18fb;
extern volatile unsigned long a_patch_192e;
extern volatile unsigned long a_patch_1961;
extern volatile unsigned long a_patch_19a5;
extern volatile unsigned long a_patch_19d0;
void setupdrawslab(unsigned long row_stride,unsigned long palette);
#pragma aux setupdrawslab parm [eax][ebx] modify exact []
void setupdrawslab(unsigned long row_stride,unsigned long palette)
{
    a_patch_187f = row_stride;
    a_patch_18a1 = row_stride;
    a_patch_18d2 = row_stride;
    a_patch_1903 = row_stride;
    a_patch_1939 = row_stride;
    a_patch_1975 = row_stride;
    a_patch_19b0 = row_stride;
    a_patch_19d8 = row_stride;
    a_patch_1877 = palette;
    a_patch_1896 = palette;
    a_patch_18be = palette;
    a_patch_18fb = palette;
    a_patch_192e = palette;
    a_patch_1961 = palette;
    a_patch_19a5 = palette;
    a_patch_19d0 = palette;
}

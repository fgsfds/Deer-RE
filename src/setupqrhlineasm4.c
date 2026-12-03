/* Adapted from Ken Silverman's A.ASM (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char renderer_init_long_is_32[(sizeof(long)==4)?1:-1];
extern volatile unsigned long a_patch_1785;
extern volatile unsigned long a_patch_178c;
extern volatile unsigned long a_patch_17b2;
extern volatile unsigned long a_patch_17d8;
extern volatile unsigned long a_patch_17b8;
extern volatile unsigned long a_patch_17de;
extern volatile unsigned long a_patch_17be;
extern volatile unsigned long a_patch_17e4;
extern volatile unsigned long a_patch_17c4;
extern volatile unsigned long a_patch_17ca;
extern volatile unsigned long a_patch_17ea;
extern volatile unsigned long a_patch_17f0;
extern volatile unsigned long a_patch_1792;
void setupqrhlineasm4(unsigned long unused_eax,unsigned long y_fraction,unsigned long integer_step,unsigned long palette,unsigned long unused_esi,unsigned long unused);
#pragma aux setupqrhlineasm4 parm [eax][ebx][ecx][edx][esi][edi] modify exact [ebx ecx edi]
unsigned long renderer_scratch(unsigned long);
#pragma aux renderer_scratch = parm [edi] value [edi] modify exact []

void setupqrhlineasm4(unsigned long unused_eax,unsigned long y_fraction,unsigned long integer_step,unsigned long palette,unsigned long unused_esi,unsigned long unused)
{
    unsigned long negative_step,old_fraction;
    a_patch_1785 = y_fraction;
    a_patch_178c = integer_step;
    negative_step=renderer_scratch(0);negative_step-=integer_step;
    a_patch_17b2 = negative_step;
    a_patch_17d8 = negative_step;
    old_fraction=y_fraction;y_fraction+=y_fraction;integer_step=integer_step+integer_step+(y_fraction<old_fraction);
    a_patch_17b8 = y_fraction;
    a_patch_17de = y_fraction;
    a_patch_17be = integer_step;
    a_patch_17e4 = integer_step;
    a_patch_17c4 = palette;
    a_patch_17ca = palette;
    a_patch_17ea = palette;
    a_patch_17f0 = palette;
    a_patch_1792 = palette;
}

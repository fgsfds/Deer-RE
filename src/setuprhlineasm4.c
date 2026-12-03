/* Adapted from Ken Silverman's A.ASM (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char renderer_init_long_is_32[(sizeof(long)==4)?1:-1];
extern volatile unsigned long a_patch_15df;
extern volatile unsigned long a_patch_15fb;
extern volatile unsigned long a_patch_162a;
extern volatile unsigned long a_patch_1646;
extern volatile unsigned long a_patch_15a4;
extern volatile unsigned long a_patch_15e7;
extern volatile unsigned long a_patch_160b;
extern volatile unsigned long a_patch_1632;
extern volatile unsigned long a_patch_1656;
extern volatile unsigned long a_patch_15ac;
extern volatile unsigned long a_patch_15ed;
extern volatile unsigned long a_patch_1611;
extern volatile unsigned long a_patch_1638;
extern volatile unsigned long a_patch_165c;
extern volatile unsigned long a_patch_15b2;
extern volatile unsigned long a_patch_1603;
extern volatile unsigned long a_patch_161d;
extern volatile unsigned long a_patch_164e;
extern volatile unsigned long a_patch_1668;
extern volatile unsigned long a_patch_15b8;
extern volatile unsigned long a_patch_15f3;
extern volatile unsigned long a_patch_1617;
extern volatile unsigned long a_patch_163e;
extern volatile unsigned long a_patch_1662;
extern volatile unsigned long a_patch_15be;
void setuprhlineasm4(unsigned long x_fraction,unsigned long y_fraction,unsigned long integer_step,unsigned long palette,unsigned long tile_height,unsigned long unused);
#pragma aux setuprhlineasm4 parm [eax][ebx][ecx][edx][esi][edi] modify exact []
void setuprhlineasm4(unsigned long x_fraction,unsigned long y_fraction,unsigned long integer_step,unsigned long palette,unsigned long tile_height,unsigned long unused)
{
    a_patch_15df = x_fraction;
    a_patch_15fb = x_fraction;
    a_patch_162a = x_fraction;
    a_patch_1646 = x_fraction;
    a_patch_15a4 = x_fraction;
    a_patch_15e7 = y_fraction;
    a_patch_160b = y_fraction;
    a_patch_1632 = y_fraction;
    a_patch_1656 = y_fraction;
    a_patch_15ac = y_fraction;
    a_patch_15ed = integer_step;
    a_patch_1611 = integer_step;
    a_patch_1638 = integer_step;
    a_patch_165c = integer_step;
    a_patch_15b2 = integer_step;
    a_patch_1603 = palette;
    a_patch_161d = palette;
    a_patch_164e = palette;
    a_patch_1668 = palette;
    a_patch_15b8 = palette;
    a_patch_15f3 = tile_height;
    a_patch_1617 = tile_height;
    a_patch_163e = tile_height;
    a_patch_1662 = tile_height;
    a_patch_15be = tile_height;
}

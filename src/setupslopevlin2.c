/* Adapted from Ken Silverman's A.ASM (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char renderer_init_long_is_32[(sizeof(long)==4)?1:-1];
extern volatile unsigned long a_patch_132c;
extern volatile unsigned long a_patch_1349;
extern volatile unsigned long a_patch_1334;
extern volatile unsigned long a_patch_1355;
extern volatile unsigned char a_patch_131d;
extern volatile unsigned char a_patch_1340;
extern volatile unsigned long a_patch_1360;
extern volatile unsigned long a_patch_1317;
extern volatile unsigned long a_patch_133a;
void setupslopevlin2(unsigned long packed_bits,unsigned long unused_ebx,unsigned long unused_ecx,unsigned long texture,unsigned long palette,unsigned long pixel_step);
#pragma aux setupslopevlin2 parm [eax][ebx][ecx][edx][esi][edi] modify exact [ecx edx]
void setupslopevlin2(unsigned long packed_bits,unsigned long unused_ebx,unsigned long unused_ecx,unsigned long texture,unsigned long palette,unsigned long pixel_step)
{
    unsigned long mask;unsigned char count;
    a_patch_132c = texture;
    a_patch_1349 = texture;
    a_patch_1334 = palette;
    a_patch_1355 = palette;
    a_patch_131d = (unsigned char)(packed_bits>>8);
    a_patch_1340 = (unsigned char)(packed_bits>>8);
    a_patch_1360 = pixel_step;
    count=(unsigned char)((unsigned char)packed_bits+(unsigned char)(packed_bits>>8));
    mask=(1UL<<(count&31))-1;
    count=(unsigned char)(packed_bits>>8);
    mask=(mask>>(count&31))|(mask<<((32-count)&31));
    a_patch_1317 = mask;
    a_patch_133a = mask;
}

/* Adapted from Ken Silverman's A.ASM (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char renderer_init_long_is_32[(sizeof(long)==4)?1:-1];
extern volatile unsigned long a_patch_148a;
extern volatile unsigned long a_patch_1483;
extern volatile unsigned long a_patch_13dc;
extern volatile unsigned long a_patch_147b;
extern volatile unsigned char a_patch_1478;
extern volatile unsigned char a_patch_1473;
/* asm1 is signed integer input; asm2 receives binary32 bits. */
extern volatile long renderer_slope_input;
extern volatile float renderer_slope_float;
typedef char renderer_float_is_32[(sizeof(float)==4)?1:-1];
void setupslopevlin(unsigned long packed_bits,unsigned long texture,unsigned long pixel_step);
#pragma aux setupslopevlin parm [eax][ebx][ecx] modify exact [eax ecx edx]
void setupslopevlin(unsigned long packed_bits,unsigned long texture,unsigned long pixel_step)
{
    unsigned long mask;unsigned char x,y;
    a_patch_148a = texture;
    a_patch_1483 = pixel_step;
    pixel_step=0UL-pixel_step;
    a_patch_13dc = pixel_step;
    x=(unsigned char)packed_bits;y=(unsigned char)(packed_bits>>8);
    mask=((1UL<<(x&31))-1)<<(y&31);
    a_patch_147b = mask;
    y=(unsigned char)(0U-y);
    a_patch_1478 = y;
    y=(unsigned char)(y-x);
    a_patch_1473 = y;
    renderer_slope_float = (float)renderer_slope_input;
}

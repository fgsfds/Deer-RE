/* Adapted from Ken Silverman's A.ASM (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char renderer_slope_long_is_32[(sizeof(long)==4)?1:-1];
extern volatile unsigned long renderer_slope_x1,renderer_slope_y1,renderer_slope_x2,renderer_slope_y2;
/* A+0x1317: independently patched operand. */
#ifndef SLOPE_MASK_1
#define SLOPE_MASK_1 0x88000088UL
#endif
/* A+0x131d: independently patched operand. */
#ifndef SLOPE_ROTATE_1
#define SLOPE_ROTATE_1 0x6UL
#endif
/* A+0x132c: independently patched operand. */
#ifndef SLOPE_TEXTURE_1
#define SLOPE_TEXTURE_1 0x88888888UL
#endif
/* A+0x1334: independently patched operand. */
#ifndef SLOPE_PALETTE_1
#define SLOPE_PALETTE_1 0x88888888UL
#endif
/* A+0x133a: independently patched operand. */
#ifndef SLOPE_MASK_2
#define SLOPE_MASK_2 0x88000088UL
#endif
/* A+0x1340: independently patched operand. */
#ifndef SLOPE_ROTATE_2
#define SLOPE_ROTATE_2 0x6UL
#endif
/* A+0x1349: independently patched operand. */
#ifndef SLOPE_TEXTURE_2
#define SLOPE_TEXTURE_2 0x88888888UL
#endif
/* A+0x1355: independently patched operand. */
#ifndef SLOPE_PALETTE_2
#define SLOPE_PALETTE_2 0x88888888UL
#endif
/* A+0x1360: independently patched operand. */
#ifndef SLOPE_STRIDE
#define SLOPE_STRIDE 0x88888888UL
#endif
#define slope_rotate(v,n) (((v)<<((n)&31))|((v)>>((-(n))&31)))
unsigned long slopevlin2(unsigned long phase1,unsigned long phase2,unsigned long unused,unsigned long coord1,unsigned long coord2,unsigned long dest);
#pragma aux slopevlin2 parm [eax][ebx][ecx][edx][esi][edi] modify exact [eax ebx ecx edx esi edi]
unsigned long slopevlin2(unsigned long phase1,unsigned long phase2,unsigned long unused,unsigned long coord1,unsigned long coord2,unsigned long dest)
{
    unsigned long index,previous,carry,color;
    do {
        index=coord1&SLOPE_MASK_1;index=slope_rotate(index,SLOPE_ROTATE_1);
        previous=phase1;phase1+=renderer_slope_x1;carry=phase1<previous;
        coord1+=renderer_slope_y1+carry;
        color=*(volatile unsigned char *)(SLOPE_TEXTURE_1+index);
        color=*(volatile unsigned char *)(SLOPE_PALETTE_1+color);
        phase1=(phase1&0xffffff00UL)|color;
        index=coord2&SLOPE_MASK_2;index=slope_rotate(index,SLOPE_ROTATE_2);
        previous=phase2;phase2+=renderer_slope_x2;carry=phase2<previous;
        color=*(volatile unsigned char *)(SLOPE_TEXTURE_2+index);
        coord2+=renderer_slope_y2+carry;
        color=*(volatile unsigned char *)(SLOPE_PALETTE_2+color);
        phase1=(phase1&0xffff00ffUL)|(color<<8);
        /* BL is both a counter and part of the second phase. */
        phase2=(phase2&0xffffff00UL)|((phase2-1)&255UL);
        *(volatile unsigned short *)dest=phase1;
        dest+=SLOPE_STRIDE;
    } while ((unsigned char)phase2);
    return dest;
}

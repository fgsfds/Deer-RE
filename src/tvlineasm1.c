/* Adapted from Ken Silverman's A.ASM (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char renderer_column_long_is_32[(sizeof(long)==4)?1:-1];
extern volatile unsigned long tv_palette_patch;
/* Defaults below are emitted instruction operands patched by setup code. */
/* A+0x6a4 */
#ifndef COLUMN_SHIFT
#define COLUMN_SHIFT 32
#endif
/* A+0x6c1 */
#ifndef COLUMN_STRIDE
#define COLUMN_STRIDE 320
#endif
/* A+0x6b7 */
#ifndef COLUMN_TRANSLUC
#define COLUMN_TRANSLUC 0x88888888UL
#endif
/* A+0x6ae (ModRM) */
#ifndef COLUMN_REVERSE
#define COLUMN_REVERSE 0
#endif
unsigned long tvlineasm1(unsigned long inc,unsigned long palette,unsigned long count,unsigned long plc,unsigned long texture,unsigned long dest);
#pragma aux tvlineasm1 parm [eax][ebx][ecx][edx][esi][edi] modify exact [eax ebx ecx edx edi]
unsigned long tvlineasm1(unsigned long inc,unsigned long palette,unsigned long count,unsigned long plc,unsigned long texture,unsigned long dest)
{
    unsigned long index;
    unsigned long pair;
    ++count;tv_palette_patch=palette;
    do {
        index=plc>>(COLUMN_SHIFT&31);
        /* MOV BL preserves the index above its low byte. */
        index=(index&0xffffff00UL)|*(volatile unsigned char *)(texture+index);
        if ((unsigned char)index!=255) {
            pair=*(volatile unsigned char *)(palette+index);
            if(COLUMN_REVERSE) pair=(pair<<8)|*(volatile unsigned char *)dest;
            else pair|=(unsigned long)*(volatile unsigned char *)dest<<8;
            *(volatile unsigned char *)dest=*(volatile unsigned char *)(COLUMN_TRANSLUC+pair);
        }
        plc+=inc;dest+=COLUMN_STRIDE;
    } while(--count);
    return plc;
}

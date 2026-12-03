/* Adapted from Ken Silverman's A.ASM (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char renderer_column_long_is_32[(sizeof(long)==4)?1:-1];
extern volatile unsigned long renderer_hline_xinc,renderer_hline_yinc;
/* Defaults below are emitted instruction operands patched by setup code. */
/* A+0x393 */
#ifndef HLINE_PALETTE
#define HLINE_PALETTE 0x88888888UL
#endif
/* A+0x3a2 */
#ifndef HLINE_XSHIFT
#define HLINE_XSHIFT 20
#endif
/* A+0x3a7 */
#ifndef HLINE_YSHIFT
#define HLINE_YSHIFT 26
#endif
/* A+0x3a9 */
#ifndef HLINE_MASK
#define HLINE_MASK 0x88888888UL
#endif
/* A+0x3b1 */
#ifndef HLINE_TEXTURE
#define HLINE_TEXTURE 0x88888888UL
#endif
unsigned long prohlineasm4(unsigned long count,unsigned long unused,unsigned long shade,unsigned long yplc,unsigned long xplc,unsigned long dest);
#pragma aux prohlineasm4 parm [eax][ebx][ecx][edx][esi][edi] modify exact [eax ebx ecx edx esi edi]
unsigned long prohlineasm4(unsigned long count,unsigned long unused,unsigned long shade,unsigned long yplc,unsigned long xplc,unsigned long dest)
{
    unsigned long index;
    unsigned long color;
    shade+=HLINE_PALETTE;++count;dest-=count;
    do {
        index=(xplc>>(HLINE_XSHIFT&31))&HLINE_MASK;
        index+=yplc>>(HLINE_YSHIFT&31);
        color=*(volatile unsigned char *)(HLINE_TEXTURE+index);
        color=*(volatile unsigned char *)(shade+color);
        xplc-=renderer_hline_xinc;yplc-=renderer_hline_yinc;
        *(volatile unsigned char *)(dest+count)=color;
    } while(--count);
    return color;
}

/* Adapted from Ken Silverman's A.ASM (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char renderer_column_long_is_32[(sizeof(long)==4)?1:-1];
/* Defaults below are emitted instruction operands patched by setup code. */
/* A+0x517 */
#ifndef COLUMN_SHIFT
#define COLUMN_SHIFT 32
#endif
/* A+0x52a */
#ifndef COLUMN_STRIDE
#define COLUMN_STRIDE 320
#endif
unsigned long mvlineasm1(unsigned long inc,unsigned long palette,unsigned long count,unsigned long plc,unsigned long texture,unsigned long dest);
#pragma aux mvlineasm1 parm [eax][ebx][ecx][edx][esi][edi] modify exact [eax ebx ecx edx edi]
unsigned long mvlineasm1(unsigned long inc,unsigned long palette,unsigned long count,unsigned long plc,unsigned long texture,unsigned long dest)
{
    unsigned long index;
    do {
        index=plc>>(COLUMN_SHIFT&31);
        /* MOV BL preserves the index above its low byte. */
        index=(index&0xffffff00UL)|*(volatile unsigned char *)(texture+index);
        if ((unsigned char)index!=255)
            *(volatile unsigned char *)dest=*(volatile unsigned char *)(palette+index);
        plc+=inc;dest+=COLUMN_STRIDE;
    } while(count--);
    return plc;
}

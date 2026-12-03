/* Adapted from Ken Silverman's A.ASM (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char renderer_column_long_is_32[(sizeof(long)==4)?1:-1];
/* Defaults below are emitted instruction operands patched by setup code. */
/* A+0x4ee */
#ifndef COLUMN_SHIFT
#define COLUMN_SHIFT 32
#endif
/* A+0x4f1 */
#ifndef COLUMN_STRIDE
#define COLUMN_STRIDE 320
#endif
/* A+0x4e6 */
#ifndef COLUMN_INITIAL_STRIDE
#define COLUMN_INITIAL_STRIDE 320
#endif
unsigned long vlineasm1(unsigned long inc,unsigned long palette,unsigned long count,unsigned long plc,unsigned long texture,unsigned long dest);
#pragma aux vlineasm1 parm [eax][ebx][ecx][edx][esi][edi] modify exact [eax ebx ecx edx edi]
unsigned long vlineasm1(unsigned long inc,unsigned long palette,unsigned long count,unsigned long plc,unsigned long texture,unsigned long dest)
{
    unsigned long index;
    ++count;dest-=COLUMN_INITIAL_STRIDE;
    do {
        index=plc>>(COLUMN_SHIFT&31);
        dest+=COLUMN_STRIDE;
        /* MOV BL preserves the index above its low byte. */
        index=(index&0xffffff00UL)|*(const unsigned char *)(texture+index);
        plc+=inc;--count;
        *(volatile unsigned char *)dest=*(const unsigned char *)(palette+index);
    } while(count);
    return plc;
}

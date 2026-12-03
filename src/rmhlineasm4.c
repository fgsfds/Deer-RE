/* Adapted from Ken Silverman's A.ASM (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char renderer_rotate_long_is_32[(sizeof(long)==4)?1:-1];
extern volatile unsigned long rm_dest_patch;
/* Defaults are instruction operands changed by setuprmhlineasm4. */
#ifndef ROT_XSTEP
#define ROT_XSTEP 0x88888888UL
#endif
#ifndef ROT_YSTEP
#define ROT_YSTEP 0x88888888UL
#endif
#ifndef ROT_ISTEP
#define ROT_ISTEP 0x88888888UL
#endif
#ifndef ROT_HEIGHT
#define ROT_HEIGHT 0x88888888UL
#endif
#ifndef ROT_PALETTE
#define ROT_PALETTE 0x88888888UL
#endif
unsigned long rotate_count(unsigned long);
#pragma aux rotate_count = parm [edi] value [edi] modify exact []
unsigned long rmhlineasm4(unsigned long count,unsigned long texture,unsigned long index,unsigned long xplc,unsigned long yplc,unsigned long dest);
#pragma aux rmhlineasm4 parm [eax][ebx][ecx][edx][esi][edi] modify exact [eax ebx ecx edx esi edi]
unsigned long rmhlineasm4(unsigned long count,unsigned long texture,unsigned long index,unsigned long xplc,unsigned long yplc,unsigned long dest)
{
    unsigned long result=count;
    unsigned long remaining;
    unsigned long xborrow,yborrow,offset;
    if ((long)count<=0) return result;
    offset=dest-1-count;rm_dest_patch=offset;remaining=rotate_count(count);
    do {
        /* MOV CL preserves the incoming upper palette-index bits. */
        index=(index&0xffffff00UL)|*(volatile unsigned char *)texture;
        xborrow=xplc<ROT_XSTEP;xplc-=ROT_XSTEP;
        yborrow=yplc<ROT_YSTEP;yplc-=ROT_YSTEP;
        texture-=ROT_ISTEP+yborrow;
        if ((unsigned char)index!=255) {
            result=(result&0xffffff00UL)|*(volatile unsigned char *)(ROT_PALETTE+index);
            *(volatile unsigned char *)(remaining+offset)=result;
        }
        texture-=(-xborrow)&ROT_HEIGHT;
    } while(--remaining);
    return result;
}

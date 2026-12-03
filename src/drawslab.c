/* Adapted from Ken Silverman's A.ASM (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char renderer_slab_long_is_32[(sizeof(long)==4)?1:-1];
/* A+0x187f: independently patched operand. */
#ifndef SLAB_STRIDE_1
#define SLAB_STRIDE_1 0x88888888UL
#endif
/* A+0x1877: independently patched operand. */
#ifndef SLAB_PALETTE_1
#define SLAB_PALETTE_1 0x88888888UL
#endif
/* A+0x18a1: independently patched operand. */
#ifndef SLAB_STRIDE_2
#define SLAB_STRIDE_2 0x88888888UL
#endif
/* A+0x1896: independently patched operand. */
#ifndef SLAB_PALETTE_2
#define SLAB_PALETTE_2 0x88888888UL
#endif
/* A+0x18d2: independently patched operand. */
#ifndef SLAB_STRIDE_3
#define SLAB_STRIDE_3 0x88888888UL
#endif
/* A+0x18be: independently patched operand. */
#ifndef SLAB_PALETTE_3
#define SLAB_PALETTE_3 0x88888888UL
#endif
/* A+0x1903: independently patched operand. */
#ifndef SLAB_STRIDE_4
#define SLAB_STRIDE_4 0x88888888UL
#endif
/* A+0x18fb: independently patched operand. */
#ifndef SLAB_PALETTE_4
#define SLAB_PALETTE_4 0x88888888UL
#endif
/* A+0x1939: independently patched operand. */
#ifndef SLAB_STRIDE_5
#define SLAB_STRIDE_5 0x88888888UL
#endif
/* A+0x192e: independently patched operand. */
#ifndef SLAB_PALETTE_5
#define SLAB_PALETTE_5 0x88888888UL
#endif
/* A+0x1975: independently patched operand. */
#ifndef SLAB_STRIDE_6
#define SLAB_STRIDE_6 0x88888888UL
#endif
/* A+0x1961: independently patched operand. */
#ifndef SLAB_PALETTE_6
#define SLAB_PALETTE_6 0x88888888UL
#endif
/* A+0x19b0: independently patched operand. */
#ifndef SLAB_STRIDE_7
#define SLAB_STRIDE_7 0x88888888UL
#endif
/* A+0x19a5: independently patched operand. */
#ifndef SLAB_PALETTE_7
#define SLAB_PALETTE_7 0x88888888UL
#endif
/* A+0x19d8: independently patched operand. */
#ifndef SLAB_STRIDE_8
#define SLAB_STRIDE_8 0x88888888UL
#endif
/* A+0x19d0: independently patched operand. */
#ifndef SLAB_PALETTE_8
#define SLAB_PALETTE_8 0x88888888UL
#endif
unsigned long drawslab(unsigned long width,unsigned long phase,unsigned long rows,unsigned long step,unsigned long texture,unsigned long dest);
#pragma aux drawslab parm [eax][ebx][ecx][edx][esi][edi] modify exact [eax ebx ecx edi]
unsigned long drawslab(unsigned long width,unsigned long phase,unsigned long rows,unsigned long step,unsigned long texture,unsigned long dest)
{
    unsigned long color,index,end,p,h,d;
    /* The native width-zero path also draws one byte per row. */
    if (width<2) {
        do {
            index=phase>>16;phase+=step;
            --rows;
            color=0;*(unsigned char *)&color=*(volatile unsigned char *)(texture+index);
            *(unsigned char *)&color=*(volatile unsigned char *)(SLAB_PALETTE_1+color);
            *(volatile unsigned char *)dest=color;
            dest+=SLAB_STRIDE_1;
        } while(rows);
        return color;
    }
    if (width==2) {
        do {
            index=phase>>16;phase+=step;
            --rows;
            color=0;*(unsigned char *)&color=*(volatile unsigned char *)(texture+index);
            *(unsigned char *)&color=*(volatile unsigned char *)(SLAB_PALETTE_2+color);
            /* Keep the native low-byte packing sequence. */
            *(unsigned char *)((char *)&color+1)=(unsigned char)color;
            *(volatile unsigned short *)dest=color;
            dest+=SLAB_STRIDE_2;
        } while(rows);
        return color;
    }
    if (width==4) {
        do {
            index=phase>>16;phase+=step;
            color=0;*(unsigned char *)&color=*(volatile unsigned char *)(texture+index);
            *(unsigned char *)&color=*(volatile unsigned char *)(SLAB_PALETTE_3+color);
            *(unsigned char *)((char *)&color+1)=(unsigned char)color;
            color<<=8;*(unsigned char *)&color=*((unsigned char *)&color+1);
            color<<=8;*(unsigned char *)&color=*((unsigned char *)&color+1);
            *(volatile unsigned long *)dest=color;
            dest+=SLAB_STRIDE_3;
        } while(--rows);
        return color;
    }
    end=dest+width;
    /* Native traversal is by aligned column groups, not by rows. */
    if ((dest&1) && dest!=end) {
        p=phase;h=rows;d=dest;
        do {
            index=p>>16;p+=step;
            color=0;*(unsigned char *)&color=*(volatile unsigned char *)(texture+index);
            *(unsigned char *)&color=*(volatile unsigned char *)(SLAB_PALETTE_4+color);
            *(volatile unsigned char *)d=color;
            d+=SLAB_STRIDE_4;
        } while(--h);
        ++dest;
    }
    if ((dest&2) && (long)dest<(long)(end-1)) {
        p=phase;h=rows;d=dest;
        do {
            index=p>>16;p+=step;
            color=0;*(unsigned char *)&color=*(volatile unsigned char *)(texture+index);
            *(unsigned char *)&color=*(volatile unsigned char *)(SLAB_PALETTE_5+color);
            *(unsigned char *)((char *)&color+1)=(unsigned char)color;
            *(volatile unsigned short *)d=color;
            d+=SLAB_STRIDE_5;
        } while(--h);
        dest+=2;
    }
    while ((long)dest<(long)(end-3)) {
        p=phase;h=rows;d=dest;
        do {
            index=p>>16;p+=step;
            color=0;*(unsigned char *)&color=*(volatile unsigned char *)(texture+index);
            *(unsigned char *)&color=*(volatile unsigned char *)(SLAB_PALETTE_6+color);
            *(unsigned char *)((char *)&color+1)=(unsigned char)color;
            color<<=8;*(unsigned char *)&color=*((unsigned char *)&color+1);
            color<<=8;*(unsigned char *)&color=*((unsigned char *)&color+1);
            *(volatile unsigned long *)d=color;
            d+=SLAB_STRIDE_6;
        } while(--h);
        dest+=4;
    }
    if ((long)dest<(long)(end-1)) {
        p=phase;h=rows;d=dest;
        do {
            index=p>>16;p+=step;
            color=0;*(unsigned char *)&color=*(volatile unsigned char *)(texture+index);
            *(unsigned char *)&color=*(volatile unsigned char *)(SLAB_PALETTE_7+color);
            *(unsigned char *)((char *)&color+1)=(unsigned char)color;
            *(volatile unsigned short *)d=color;
            d+=SLAB_STRIDE_7;
        } while(--h);
        dest+=2;
    }
    /* An exact group boundary returns the end pointer; a byte tail returns color. */
    if(dest==end) return end;
        do {
            index=phase>>16;phase+=step;
            color=0;*(unsigned char *)&color=*(volatile unsigned char *)(texture+index);
            *(unsigned char *)&color=*(volatile unsigned char *)(SLAB_PALETTE_8+color);
            *(volatile unsigned char *)dest=color;
            dest+=SLAB_STRIDE_8;
        } while(--rows);
    return color;
}

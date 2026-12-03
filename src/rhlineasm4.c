/* Adapted from Ken Silverman's A.ASM (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char renderer_rotate_long_is_32[(sizeof(long)==4)?1:-1];
extern volatile unsigned long rotate_quad_patch,rotate_tail_patch;
/* Operand stages a,b,c,d,e; e is the scalar tail. */
/* A offsets: 0x15df,0x15fb,0x162a,0x1646,0x15a4 */
#ifndef RH_XSTEP
#define RH_XSTEP(stage) 0x88888888UL
#endif
/* A offsets: 0x15e7,0x160b,0x1632,0x1656,0x15ac */
#ifndef RH_YSTEP
#define RH_YSTEP(stage) 0x88888888UL
#endif
/* A offsets: 0x15ed,0x1611,0x1638,0x165c,0x15b2 */
#ifndef RH_ISTEP
#define RH_ISTEP(stage) 0x88888888UL
#endif
/* A offsets: 0x1603,0x161d,0x164e,0x1668,0x15b8 */
#ifndef RH_PALETTE
#define RH_PALETTE(stage) 0x88888888UL
#endif
/* A offsets: 0x15f3,0x1617,0x163e,0x1662,0x15be */
#ifndef RH_HEIGHT
#define RH_HEIGHT(stage) 0x88888888UL
#endif
/* Keep each stage's operand slot distinct when modelling live setup values. */
#define RH_FETCH(stage) { \
    index=(index&0xffffff00UL)|*(volatile unsigned char *)texture; \
    xborrow=xplc<RH_XSTEP(stage);xplc-=RH_XSTEP(stage); \
    yborrow=yplc<RH_YSTEP(stage);yplc-=RH_YSTEP(stage); \
    texture-=RH_ISTEP(stage)+yborrow; \
    color=*(volatile unsigned char *)(RH_PALETTE(stage)+index); \
    texture-=(-xborrow)&RH_HEIGHT(stage); \
}
unsigned long rhlineasm4(unsigned long count,unsigned long texture,unsigned long index,unsigned long xplc,unsigned long yplc,unsigned long dest);
#pragma aux rhlineasm4 parm [eax][ebx][ecx][edx][esi][edi] modify exact [eax ebx ecx edx esi edi]
unsigned long rhlineasm4(unsigned long count,unsigned long texture,unsigned long index,unsigned long xplc,unsigned long yplc,unsigned long dest)
{
    unsigned long result=count,color,xborrow,yborrow,quad,tail;
    if((long)count<=0) return result;
    quad=dest-4-count;rotate_quad_patch=quad;
    tail=quad+3;rotate_tail_patch=tail;
    while(count&3) {
        RH_FETCH(4);
        result=(result&0xffffff00UL)|color;
        *(volatile unsigned char *)(count+tail)=result;
        --count;
    }
    if(!count) return result;
    do {
        RH_FETCH(0);result=(result&0xffff00ffUL)|(color<<8);
        RH_FETCH(1);result=(result&0xffffff00UL)|color;
        result<<=16;
        RH_FETCH(2);result=(result&0xffff00ffUL)|(color<<8);
        RH_FETCH(3);result=(result&0xffffff00UL)|color;
        *(volatile unsigned long *)(count+quad)=result;
        count-=4;
    } while(count);
    return result;
}

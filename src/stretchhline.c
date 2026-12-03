/* Adapted from Ken Silverman's A.ASM (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char renderer_stretch_long_is_32[(sizeof(long)==4)?1:-1];
extern volatile unsigned long stretch_low_1,stretch_low_2,stretch_low_3,stretch_low_4;
unsigned long stretchhline(unsigned long unused,unsigned long phase,unsigned long count,unsigned long step,unsigned long texture,unsigned long dest);
#pragma aux stretchhline parm [eax][ebx][ecx][edx][esi][edi] modify exact [eax ebx ecx edx esi edi]
unsigned long stretchhline(unsigned long unused,unsigned long phase,unsigned long count,unsigned long step,unsigned long texture,unsigned long dest)
{
    unsigned long first,second,other,low,high,previous,borrow,pixel;
    first=texture+((long)phase>>16);
    phase<<=16;
    /* Fractional steps have zero low bits, so separating the counter
     * preserves borrows. Native INC CH/DEC CL adds 256 groups when CL is zero. */
    other=phase;count=(count&0xffffUL)+((unsigned char)count?0:256);
    low=step<<16;high=(long)step>>16;
    previous=other;other+=low;
    second=first+high+(other<previous);
    previous=low;low+=low;high+=high+(low<previous);
    stretch_low_1=low;stretch_low_2=low;stretch_low_3=low;stretch_low_4=low;
    for (;;) {
        pixel=0;*(unsigned char *)&pixel=*(volatile unsigned char *)first;
        borrow=phase<low;phase-=low;first-=high+borrow;
        *((unsigned char *)&pixel+1)=*(volatile unsigned char *)second;
        borrow=other<low;other-=low;second-=high+borrow;
        dest-=4;pixel<<=16;
        borrow=phase<low;phase-=low;
        *(unsigned char *)&pixel=*(volatile unsigned char *)first;
        first-=high+borrow;
        *((unsigned char *)&pixel+1)=*(volatile unsigned char *)second;
        borrow=other<low;other-=low;second-=high+borrow;
        *(volatile unsigned long *)dest=pixel;
        if (!--count) break;
    }
    return pixel;
}

/* Adapted from Ken Silverman's A.ASM (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char renderer_shift_long_is_32[(sizeof(long)==4)?1:-1];
extern volatile unsigned long a_patch_03b1;
extern volatile unsigned char a_patch_03a2;
extern volatile unsigned long a_patch_03a9;
extern volatile unsigned char a_patch_03a7;
void prosethlinesizes(unsigned long xbits,unsigned long ybits,unsigned long buffer);
#pragma aux prosethlinesizes parm [eax][ebx][ecx] modify exact [eax ebx ecx]
void prosethlinesizes(unsigned long xbits,unsigned long ybits,unsigned long buffer)
{
    a_patch_03b1 = buffer;
    xbits=0UL-xbits;
    a_patch_03a2 = (unsigned char)(xbits-ybits);
    a_patch_03a9 = (0xffffffffUL>>(xbits&31))<<(ybits&31);
    a_patch_03a7 = (unsigned char)(0UL-ybits);
}

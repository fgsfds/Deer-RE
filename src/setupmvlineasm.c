/* Adapted from Ken Silverman's A.ASM (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char renderer_patch_long_is_32[(sizeof(long)==4)?1:-1];
extern volatile unsigned char a_patch_0517;
extern volatile unsigned char a_patch_0bd1;
extern volatile unsigned char a_patch_0bb3;
extern volatile unsigned char a_patch_0b81;
extern volatile unsigned char a_patch_0b7e;
void setupmvlineasm (unsigned long value);
#pragma aux setupmvlineasm parm [eax] modify exact []
void setupmvlineasm (unsigned long value)
{
    a_patch_0517 = (unsigned char)value;
    a_patch_0bd1 = (unsigned char)value;
    a_patch_0bb3 = (unsigned char)value;
    a_patch_0b81 = (unsigned char)value;
    a_patch_0b7e = (unsigned char)value;
}

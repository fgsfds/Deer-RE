/* Adapted from Ken Silverman's A.ASM (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char renderer_patch_long_is_32[(sizeof(long)==4)?1:-1];
extern volatile unsigned long a_patch_01e6;
extern volatile unsigned long a_patch_0213;
extern volatile unsigned long a_patch_0234;
extern volatile unsigned long a_patch_02d7;
extern volatile unsigned long a_patch_02e8;
extern volatile unsigned long a_patch_031e;
extern volatile unsigned long a_patch_0330;
extern volatile unsigned long a_patch_0371;
void setpalookupaddress (unsigned long value);
#pragma aux setpalookupaddress parm [eax] modify exact []
void setpalookupaddress (unsigned long value)
{
    a_patch_01e6 = value;
    a_patch_0213 = value;
    a_patch_0234 = value;
    a_patch_02d7 = value;
    a_patch_02e8 = value;
    a_patch_031e = value;
    a_patch_0330 = value;
    a_patch_0371 = value;
}

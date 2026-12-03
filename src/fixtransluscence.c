/* Adapted from Ken Silverman's A.ASM (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char renderer_patch_long_is_32[(sizeof(long)==4)?1:-1];
extern volatile unsigned long a_patch_06b7;
extern volatile unsigned long a_patch_10b6;
extern volatile unsigned long a_patch_1128;
extern volatile unsigned long a_patch_113f;
extern volatile unsigned long a_patch_0e6c;
extern volatile unsigned long a_patch_126f;
extern volatile unsigned long a_patch_1275;
extern volatile unsigned long a_patch_1204;
extern volatile unsigned long a_patch_1298;
void fixtransluscence (unsigned long value);
#pragma aux fixtransluscence parm [eax] modify exact []
void fixtransluscence (unsigned long value)
{
    a_patch_06b7 = value;
    a_patch_10b6 = value;
    a_patch_1128 = value;
    a_patch_113f = value;
    a_patch_0e6c = value;
    a_patch_126f = value;
    a_patch_1275 = value;
    a_patch_1204 = value;
    a_patch_1298 = value;
}

/* Adapted from Ken Silverman's A.ASM (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char renderer_patch_long_is_32[(sizeof(long)==4)?1:-1];
extern volatile unsigned long a_patch_04e6;
extern volatile unsigned long a_patch_04f1;
extern volatile unsigned long a_patch_052a;
extern volatile unsigned long a_patch_06c1;
extern volatile unsigned long a_patch_0d78;
extern volatile unsigned long a_patch_0dec;
extern volatile unsigned long a_patch_0e74;
extern volatile unsigned long a_patch_086e;
extern volatile unsigned long a_patch_0a71;
extern volatile unsigned long a_patch_0b61;
extern volatile unsigned long a_patch_0bef;
extern volatile unsigned long a_patch_11c7;
extern volatile unsigned long a_patch_121c;
extern volatile unsigned long a_patch_1269;
extern volatile unsigned long a_patch_11fe;
extern volatile unsigned long a_patch_1292;
void setvlinebpl (unsigned long value);
#pragma aux setvlinebpl parm [eax] modify exact []
void setvlinebpl (unsigned long value)
{
    a_patch_04e6 = value;
    a_patch_04f1 = value;
    a_patch_052a = value;
    a_patch_06c1 = value;
    a_patch_0d78 = value;
    a_patch_0dec = value;
    a_patch_0e74 = value;
    a_patch_086e = value;
    a_patch_0a71 = value;
    a_patch_0b61 = value;
    a_patch_0bef = value;
    a_patch_11c7 = value;
    a_patch_121c = value;
    a_patch_1269 = value;
    a_patch_11fe = value;
    a_patch_1292 = value;
}

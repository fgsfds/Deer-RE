/* Adapted from Ken Silverman's A.ASM (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char renderer_patch_long_is_32[(sizeof(long)==4)?1:-1];
extern volatile unsigned char a_patch_06ae;
extern volatile unsigned char a_patch_06b4;
extern volatile unsigned char a_patch_0e63;
extern volatile unsigned char a_patch_0e65;
extern volatile unsigned char a_patch_10ad;
extern volatile unsigned char a_patch_10b3;
extern volatile unsigned char a_patch_111f;
extern volatile unsigned short a_patch_1124;
extern volatile unsigned char a_patch_1136;
extern volatile unsigned short a_patch_113b;
extern volatile unsigned char a_patch_11f1;
extern volatile unsigned char a_patch_11f7;
extern volatile unsigned char a_patch_1254;
extern volatile unsigned short a_patch_1259;
extern volatile unsigned char a_patch_125c;
extern volatile unsigned char a_patch_1262;
extern volatile unsigned char a_patch_1285;
extern volatile unsigned char a_patch_128b;
void settransreverse (void);
#pragma aux settransreverse modify exact []
void settransreverse (void)
{
    a_patch_06ae = 0xa3;
    a_patch_06b4 = 0x7;
    a_patch_0e63 = 0x1f;
    a_patch_0e65 = 0xb8;
    a_patch_10ad = 0xb0;
    a_patch_10b3 = 0x17;
    a_patch_111f = 0xb0;
    a_patch_1124 = 0xd38a;
    a_patch_1136 = 0xb0;
    a_patch_113b = 0xd78a;
    a_patch_11f1 = 0x87;
    a_patch_11f7 = 0xa1;
    a_patch_1254 = 0x87;
    a_patch_1259 = 0xe388;
    a_patch_125c = 0xa1;
    a_patch_1262 = 0xba;
    a_patch_1285 = 0x87;
    a_patch_128b = 0xa2;
}

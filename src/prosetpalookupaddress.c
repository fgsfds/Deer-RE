/* Adapted from Ken Silverman's A.ASM (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char renderer_init_long_is_32[(sizeof(long)==4)?1:-1];
extern volatile unsigned long a_patch_0393;
void prosetpalookupaddress(unsigned long palette);
#pragma aux prosetpalookupaddress parm [eax] modify exact []
void prosetpalookupaddress(unsigned long palette)
{
    a_patch_0393 = palette;
}

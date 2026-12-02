/* Adapted from Ken Silverman's ENGINE.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char engine_helper_long_is_32[(sizeof(long)==4)?1:-1];
extern long permhead,permtail;
void flushperms(void);
#pragma aux flushperms modify exact []
void flushperms(void) {permhead=permtail=0;}

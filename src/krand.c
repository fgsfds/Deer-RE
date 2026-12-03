/* Adapted from Ken Silverman's ENGINE.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char engine_helper_long_is_32[(sizeof(long)==4)?1:-1];
/* The original generator wraps modulo 2^32 before returning the high half. */
extern unsigned long randomseed;
long krand(void);
#pragma aux krand modify exact [eax]
long krand(void) {
 randomseed=randomseed*27584621UL+1UL;
 return randomseed>>16;
}

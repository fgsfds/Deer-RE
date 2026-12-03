/* Adapted from Ken Silverman's Build sources (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
void engine_free(void *);
#pragma aux engine_free modify exact [eax]
void kfree(void *buffer);
#pragma aux kfree modify exact [eax]
void kfree(void *buffer) {engine_free(buffer);}

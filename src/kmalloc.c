/* Adapted from Ken Silverman's Build sources (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
void *engine_alloc(unsigned long);
#pragma aux engine_alloc modify exact [eax]
void *kmalloc(unsigned long size);
#pragma aux kmalloc modify exact [eax]
void *kmalloc(unsigned long size) {return engine_alloc(size);}

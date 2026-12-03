/* Adapted from Ken Silverman's CACHE1D.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef struct {long *hand,leng;char *lock;} cactype;
extern long cachestart,cachesize,cacnum,agecount;
extern char zerochar;
extern cactype cac[];
extern long lockrecip[];
extern unsigned char filegrp[];
extern long filehan[];
extern long *gfileoffs[];
long cache_filelength(long);
#pragma aux cache_filelength modify exact [eax]
int cache_close(long);
#pragma aux cache_close modify exact [eax]
void kclose(long handle);
#pragma aux kclose modify exact [eax]

void kclose(long handle) {
 if(handle<0) return;if(filegrp[handle]==255) goto native_file;
release: filehan[handle]=-1;return;
native_file: cache_close(filehan[handle]);goto release;
}

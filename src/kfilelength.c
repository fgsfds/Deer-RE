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
long kfilelength(long handle);
#pragma aux kfilelength modify exact [eax]

long kfilelength(long handle) {
 long i,groupnum;groupnum=filegrp[handle];if(groupnum==255) goto native_file;
 i=filehan[handle];return gfileoffs[groupnum][i+1]-gfileoffs[groupnum][i];
native_file: return cache_filelength(filehan[handle]);
}

/* Adapted from Ken Silverman's CACHE1D.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef struct {long *hand,leng;char *lock;} cactype;
typedef char cache_record_size_check[sizeof(cactype)==12?1:-1];
extern cactype cac[];
extern long cacnum,numgroupfiles;
extern char zerochar;
extern long groupfil[];
extern char *gfilelist[];
extern long *gfileoffs[];
void cache_free(void *);
#pragma aux cache_free modify exact [eax]
int cache_close(long);
#pragma aux cache_close modify exact [eax]
void uninitgroupfile(void);
#pragma aux uninitgroupfile modify exact [eax]

void uninitgroupfile(void) {
 long i;for(i=numgroupfiles;--i>=0;) if(groupfil[i]!=-1) {
  cache_free(gfilelist[i]);cache_free(gfileoffs[i]);cache_close(groupfil[i]);groupfil[i]=-1;
 }
}

/* Adapted from Ken Silverman's CACHE1D.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef struct {long *hand,leng;char *lock;} cactype;
extern long cachestart,cachesize,cacnum,agecount;
extern char zerochar;
extern cactype cac[];
extern long lockrecip[];
void initcache(long dacachestart,long dacachesize);
#pragma aux initcache modify exact [eax edx]

void initcache(long dacachestart,long dacachesize) {
 long i=1;do {lockrecip[i]=(1<<28)/(200-i);i++;} while(i<200);
 cachestart=dacachestart;cachesize=dacachesize;cac[0].leng=cachesize;cac[0].lock=&zerochar;cacnum=1;
}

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
void cache_copy_dwords(const void *,void *,unsigned long);
#pragma aux cache_copy_dwords = "rep movsd" parm [esi] [edi] [ecx] modify exact [ecx esi edi]
void suckcache(long *suckptr);
#pragma aux suckcache modify exact [eax]

void suckcache(long *suckptr) {
 long i;
 /* The original count is in DWORDs, including its oversized-copy behavior. */
 for(i=0;i<cacnum;i++) if(*cac[i].hand==(long)suckptr) {
  if(*cac[i].lock) *cac[i].hand=0;cac[i].lock=&zerochar;cac[i].hand=0;
  if(i>0 && *cac[i-1].lock==0) {
   cac[i-1].leng+=cac[i].leng;--cacnum;
   cache_copy_dwords(&cac[i+1],&cac[i],(cacnum-i)*sizeof(cactype));
  } else if(i<cacnum-1 && *cac[i+1].lock==0) {
   cac[i+1].leng+=cac[i].leng;--cacnum;
   cache_copy_dwords(&cac[i+1],&cac[i],(cacnum-i)*sizeof(cactype));
  }
 }
}

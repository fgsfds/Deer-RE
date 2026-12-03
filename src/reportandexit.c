/* Adapted from Ken Silverman's CACHE1D.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef struct {long *hand,leng;char *lock;} cactype;
typedef char cache_report_descriptor_is_12[(sizeof(cactype)==12)?1:-1];
extern cactype cac[];
extern long cacnum,cachesize;
extern char cache_report_index[],cache_report_pointer[],cache_report_length[],cache_report_lock[];
extern char cache_report_size[],cache_report_count[],cache_report_sum[],cache_report_error[];
int __cdecl cache_printf(const char *,...);
#pragma aux (__cdecl) cache_printf modify exact [eax]
void cache_exit(long);
#pragma aux cache_exit modify exact [eax]
void cache_text_mode(long);
#pragma aux cache_text_mode = "int 0x10" parm [eax] modify exact [eax]
void reportandexit(char *);
#pragma aux reportandexit modify exact [eax]
void reportandexit(char *errormessage) {
 long i,j;
 cache_text_mode(3);j=0;i=0;
report_test:
 if(i<cacnum) goto report_entry;
 cache_printf(cache_report_size,cachesize);
 cache_printf(cache_report_count,cacnum);
 cache_printf(cache_report_sum,j);
 cache_printf(cache_report_error,errormessage);
 cache_exit(0);return;
report_entry:
 cache_printf(cache_report_index,i);
 cache_printf(cache_report_pointer,*cac[i].hand);
 cache_printf(cache_report_length,cac[i].leng);
 cache_printf(cache_report_lock,*cac[i].lock);
 j+=cac[i].leng;++i;goto report_test;
}

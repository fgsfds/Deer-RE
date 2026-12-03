/* Adapted from Ken Silverman's CACHE1D.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
#define MAXCACHEOBJECTS 9216
typedef struct {long *hand,leng;char *lock;} cactype;
typedef char cache_descriptor_is_12[(sizeof(cactype)==12)?1:-1];
extern cactype cac[];
extern long cachesize,cachestart,cacnum,cachecount,lockrecip[];
extern char zerochar;
extern char cache_size_format[],cache_request_format[],cache_too_big[],cache_zero_lock[],cache_all_locked[],cache_too_many[];
int __cdecl cache_printf(const char *,...);
#pragma aux (__cdecl) cache_printf modify exact [eax]
void cache_report(char *);
#pragma aux cache_report modify exact [eax]
long cache_copy_bytes(void *,void *,long);
#pragma aux cache_copy_bytes =\
	"cmp ecx, 4",\
	"jae longcopy",\
	"test cl, 1",\
	"jz preskip",\
	"movsb",\
	"preskip: shr ecx, 1",\
	"rep movsw",\
	"jmp endit",\
	"longcopy: test edi, 1",\
	"jz skip1",\
	"movsb",\
	"dec ecx",\
	"skip1: test edi, 2",\
	"jz skip2",\
	"movsw",\
	"sub ecx, 2",\
	"skip2: mov ebx, ecx",\
	"shr ecx, 2",\
	"rep movsd",\
	"test bl, 2",\
	"jz skip3",\
	"movsw",\
	"skip3: test bl, 1",\
	"jz endit",\
	"movsb",\
	"endit:",\
	parm [esi][edi][ecx]\
	modify exact [eax ebx ecx edx esi edi]\


void allocache(long *,long,char *);
#pragma aux allocache modify exact [eax ebx edx]
long cache_high_product(long,long);
#pragma aux cache_high_product = "imul edx" parm nomemory [eax] [edx] modify exact [eax edx] value [edx]
void allocache(long *newhandle,long newbytes,char *newlockptr) {
 long i,j,z,zz,bestz,daval,bestval,besto,o1,o2,sucklen,suckz;
 newbytes=(newbytes+15)&0xfffffff0;
 if((unsigned)newbytes>(unsigned)cachesize) goto oversized_request;
check_lock:
 if(*newlockptr==0) goto zero_lock;
find_best:
 bestval=0x7fffffff;o1=cachesize;z=cacnum-1;
outer_test:
 if(z<0) goto chosen;
 o1-=cac[z].leng;o2=o1+newbytes;
 if(o2<=cachesize) goto cost_start;
previous_candidate:
 --z;goto outer_test;
oversized_request:
 cache_printf(cache_size_format,cachesize);
 cache_printf(cache_request_format,newhandle,newbytes,*newlockptr);
 cache_report(cache_too_big);goto check_lock;
zero_lock:
 cache_report(cache_zero_lock);goto find_best;
cost_start:
 daval=0;i=o1;zz=z;
cost_test:
 if(i>=o2) goto finish_cost;
 if(*cac[zz].lock!=0) goto locked_cost;
advance_cost:
 i+=cac[zz].leng;++zz;goto cost_test;
locked_cost:
 if(*cac[zz].lock<200) goto add_cost;
 daval=0x7fffffff;
finish_cost:
 if(daval>=bestval) goto previous_candidate;
 bestval=daval;besto=o1;bestz=z;
 if(bestval!=0) goto previous_candidate;
chosen:
 if(bestval==0x7fffffff) goto all_locked;
evict_setup:
 sucklen=-newbytes;suckz=bestz;
evict_test:
 if(sucklen>=0) goto compact_cache;
 if(*cac[suckz].lock) goto release_handle;
advance_evict:
 sucklen+=cac[suckz].leng;++suckz;goto evict_test;
add_cost:
 daval+=cache_high_product(cac[zz].leng+65536,lockrecip[*cac[zz].lock]);
 if(daval<bestval) goto advance_cost;
 goto finish_cost;
all_locked:
 cache_report(cache_all_locked);goto evict_setup;
release_handle:
 *cac[suckz].hand=0;goto advance_evict;
compact_cache:
 suckz-=bestz+1;cacnum-=suckz;
 cache_copy_bytes(&cac[bestz+suckz],&cac[bestz],(cacnum-bestz)*sizeof(cactype));
 cac[bestz].hand=newhandle;*newhandle=cachestart+besto;
 cac[bestz].leng=newbytes;cac[bestz].lock=newlockptr;++cachecount;
 if(sucklen>0) goto leftover;
 return;
leftover:
 ++bestz;if(bestz!=cacnum) goto existing_block;
 ++cacnum;if(cacnum>MAXCACHEOBJECTS) goto capacity_at_end;
add_end:
 cac[bestz].leng=sucklen;cac[bestz].lock=&zerochar;return;
existing_block:
 if(*cac[bestz].lock==0) goto append_free;
 ++cacnum;if(cacnum>MAXCACHEOBJECTS) goto capacity_before_shift;
shift_start:
 z=cacnum-1;
shift_test:
 if(z<=bestz) goto record_empty;
 cac[z]=cac[z-1];--z;goto shift_test;
append_free:
 cac[bestz].leng+=sucklen;return;
capacity_before_shift:
 cache_report(cache_too_many);goto shift_start;
record_empty:
 cac[bestz].leng=sucklen;cac[bestz].lock=&zerochar;return;
capacity_at_end:
 cache_report(cache_too_many);goto add_end;
}

/* Adapted from Ken Silverman's CACHE1D.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
/* Keep the original unsigned filename bytes, 13-byte prefix comparison,
 * stack-based native calls and Deer binary-open flag. */
typedef char cache_char_is_unsigned[(((char)255)==255)?1:-1];
#define MAXOPENFILES 64
#define O_BINARY 0x200
#define O_RDONLY 0
extern long filehan[],filepos[],numgroupfiles,groupfil[],gnumfiles[];
extern unsigned char filegrp[];
extern char *gfilelist[];
extern char toupperlookup[],cache_many_files[];
int __cdecl cache_printf(const char *,...);
#pragma aux (__cdecl) cache_printf modify exact [eax]
long __cdecl cache_open(const char *,int,...);
#pragma aux (__cdecl) cache_open modify exact [eax]
void cache_exit(long);
#pragma aux cache_exit modify exact [eax]
long kopen4load(char *,char);
#pragma aux kopen4load modify exact [eax edx]
long kopen4load(char *filename,char searchfirst) {
 long i,j,k,fil,newhandle;char bad,*gfileptr;
 newhandle=MAXOPENFILES-1;
 while(filehan[newhandle]!=-1) {
  --newhandle;if(newhandle<0) {cache_printf(cache_many_files);cache_exit(0);}
 }
 if(searchfirst==0) goto native_file;
group_search:k=numgroupfiles-1;
group_test:
 if(k<0) return -1;
 if(searchfirst!=0) goto first_group;
group_body:
 if(groupfil[k]==-1) goto previous_group;
 i=gnumfiles[k];
previous_file:
 --i;if(i<0) goto previous_group;
 gfileptr=&gfilelist[k][i<<4];bad=0;j=0;
compare_byte:
 if(filename[j]) goto compare_case;
comparison_done:
 if(bad) goto previous_file;
 goto found_file;
native_file:
 fil=cache_open(filename,O_BINARY|O_RDONLY);
 if(fil==-1) goto group_search;
 filegrp[newhandle]=255;filehan[newhandle]=fil;filepos[newhandle]=0;
 return newhandle;
first_group:
 k=0;goto group_body;
next_byte:
 ++j;if(j<13) goto compare_byte;
 goto comparison_done;
compare_case:
 if(toupperlookup[filename[j]]==toupperlookup[gfileptr[j]]) goto next_byte;
 bad=1;goto comparison_done;
found_file:
 filegrp[newhandle]=k;filehan[newhandle]=i;filepos[newhandle]=0;
 return newhandle;
previous_group:
 --k;goto group_test;
}

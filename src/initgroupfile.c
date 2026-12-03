/* Adapted from Ken Silverman's CACHE1D.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
#define MAXGROUPFILES 4
#define O_BINARY 0x200
#define O_RDWR 2
#define S_IREAD 0x100
extern long numgroupfiles,groupfil[],groupfilpos[],gnumfiles[];
extern char *gfilelist[];
extern long *gfileoffs[];
extern char cache_group_memory_error[];
long __cdecl cache_open(const char *,int,...);
#pragma aux (__cdecl) cache_open modify exact [eax]
int __cdecl cache_printf(const char *,...);
#pragma aux (__cdecl) cache_printf modify exact [eax]
long cache_read(long,void *,long);
#pragma aux cache_read modify exact [eax ebx edx]
long cache_close(long);
#pragma aux cache_close modify exact [eax]
void *cache_alloc(unsigned long);
#pragma aux cache_alloc modify exact [eax]
void cache_exit(long);
#pragma aux cache_exit modify exact [eax]
long initgroupfile(char *);
#pragma aux initgroupfile modify exact [eax]
long initgroupfile(char *filename) {
 char buf[16];long i,j,k;
 if(numgroupfiles>=MAXGROUPFILES) return -1;
 groupfil[numgroupfiles]=cache_open(filename,O_BINARY|O_RDWR,S_IREAD);
 if(groupfil[numgroupfiles]!=-1) goto load_group;
/* Preserve the original count increment even when native open fails. */
finish_group:
 ++numgroupfiles;return groupfil[numgroupfiles-1];
load_group:
 groupfilpos[numgroupfiles]=0;
 cache_read(groupfil[numgroupfiles],buf,16);
 if(buf[0]!='K'||buf[1]!='e'||buf[2]!='n'||buf[3]!='S'||buf[4]!='i'||buf[5]!='l'||buf[6]!='v'||buf[7]!='e'||buf[8]!='r'||buf[9]!='m'||buf[10]!='a'||buf[11]!='n') goto bad_signature;
 gnumfiles[numgroupfiles]=*(long *)&buf[12];
 if((gfilelist[numgroupfiles]=(char *)cache_alloc(gnumfiles[numgroupfiles]<<4))==0) {cache_printf(cache_group_memory_error);cache_exit(0);}
 if((gfileoffs[numgroupfiles]=(long *)cache_alloc((gnumfiles[numgroupfiles]+1)<<2))==0) goto offset_memory_error;
read_directory:
 cache_read(groupfil[numgroupfiles],gfilelist[numgroupfiles],gnumfiles[numgroupfiles]<<4);
 j=0;i=0;
next_entry:
 if(i>=gnumfiles[numgroupfiles]) goto directory_complete;
 k=*(long *)&gfilelist[numgroupfiles][(i<<4)+12];
 gfilelist[numgroupfiles][(i<<4)+12]=0;
 gfileoffs[numgroupfiles][i]=j;
 j+=k;++i;goto next_entry;
bad_signature:
 cache_close(groupfil[numgroupfiles]);groupfil[numgroupfiles]=-1;return -1;
/* Retain the original continuation if the exit helper returns. */
offset_memory_error:
 cache_printf(cache_group_memory_error);cache_exit(0);goto read_directory;
directory_complete:
 gfileoffs[numgroupfiles][gnumfiles[numgroupfiles]]=j;goto finish_group;
}

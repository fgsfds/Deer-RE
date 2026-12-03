/* Adapted from Ken Silverman's Build sources (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
extern unsigned char filegrp[];
extern long filehan[],filepos[],groupfil[],groupfilpos[],gnumfiles[];
extern long *gfileoffs[];
long cache_lseek(long,long,long);
#pragma aux cache_lseek modify exact [eax ebx edx]
#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2
long klseek(long handle, long offset, long whence);
#pragma aux klseek modify exact [eax ebx edx]
long klseek(long handle,long offset,long whence) {
 long i,groupnum;
 groupnum=filegrp[handle];
 if(groupnum==255) goto native_file;
 if(groupfil[groupnum]==-1) goto missing_file;
 if((unsigned long)whence>=1) goto relative_seek;
 if(whence!=0) goto current_position;
set_position:
 filepos[handle]=offset;
current_position:
 return filepos[handle];
native_file:
 return cache_lseek(filehan[handle],offset,whence);
relative_seek:
 if((unsigned long)whence>1) goto end_seek;
 filepos[handle]+=offset;
 goto current_position;
end_seek:
 if(whence!=2) goto current_position;
 i=filehan[handle];
 offset+=(gfileoffs[groupnum][i+1]-gfileoffs[groupnum][i]);
 goto set_position;
missing_file:
 return -1;
}

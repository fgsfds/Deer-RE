/* Adapted from Ken Silverman's Build sources (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
extern unsigned char filegrp[];
extern long filehan[],filepos[],groupfil[],groupfilpos[],gnumfiles[];
extern long *gfileoffs[];
long cache_read(long,void *,long);
#pragma aux cache_read modify exact [eax ebx edx]
long cache_lseek(long,long,long);
#pragma aux cache_lseek modify exact [eax ebx edx]
long cache_min(long,long);
#pragma aux cache_min modify exact [eax]
#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2
#define min cache_min
#define read cache_read
#define lseek cache_lseek
long kread(long handle, void *buffer, long leng);
#pragma aux kread modify exact [eax ebx edx]
long kread(long handle, void *buffer, long leng)
{
	long groupnum, filenum, j, i;

	filenum = filehan[handle];
	groupnum = filegrp[handle];
	if (groupnum == 255) goto native_file;

	if (groupfil[groupnum] != -1)
	{
		i = gfileoffs[groupnum][filenum]+filepos[handle];
		if (i != groupfilpos[groupnum])
		{
			lseek(groupfil[groupnum],i+((gnumfiles[groupnum]+1)<<4),SEEK_SET);
			groupfilpos[groupnum] = i;
		}
		leng = min(leng,(gfileoffs[groupnum][filenum+1]-gfileoffs[groupnum][filenum])-filepos[handle]);
		leng = read(groupfil[groupnum],buffer,leng);
		filepos[handle] += leng;
		groupfilpos[groupnum] += leng;
		return(leng);
	}

	return(0);
native_file: return read(filenum,buffer,leng);
}

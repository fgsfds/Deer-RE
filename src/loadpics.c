/* Adapted from Ken Silverman's ENGINE.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
#define art_short(v) ((*(long *)((char *)&(v)-2))>>16)
#define MAXTILES 9216
#define NULL ((void *)0)
#define max(a,b) ((a)>(b)?(a):(b))
#define art_size(a,i) ((*(long *)((char *)&a[i]-2))>>16)
typedef char art_long_is_32[(sizeof(long)==4)?1:-1];
extern char artfilename[],tilefilenum[],gotpic[],picsiz[];
extern short tilesizx[],tilesizy[];
extern long picanm[],tilefileoffs[],artsize,artversion,numtiles,numtilefiles,cachesize,pow2long[],artfil,artfilnum,artfilplc;
extern char *pic;
char *art_copy_name(char *,const char *);
#pragma aux art_copy_name modify exact [eax edx]
long kopen4load(const char *,long);
#pragma aux kopen4load modify exact [eax edx]
long kread(long,void *,long);
#pragma aux kread modify exact [eax ebx edx]
void kclose(long);
#pragma aux kclose modify exact [eax]
void *kmalloc(unsigned long);
#pragma aux kmalloc modify exact [eax]
void initcache(long,long);
#pragma aux initcache modify exact [eax edx]
long loadpics(char *);
#pragma aux loadpics modify exact [eax]
#pragma aux clearbuf = "rep stosd" parm [edi][ecx][eax] modify exact [edi ecx]
long loadpics(char *filename)
{
	long offscount, siz, localtilestart, localtileend, dasiz;
	short fil, i, j, k;

	art_copy_name(artfilename,filename);

	for(i=0;i<MAXTILES;i++)
	{
		tilesizx[i] = 0;
		tilesizy[i] = 0;
		picanm[i] = 0L;
	}

	artsize = 0L;

	numtilefiles = 0;
art_next_file:
		k = numtilefiles;

		artfilename[7] = (art_short(k)%10)+48;
		artfilename[6] = ((art_short(k)/10)%10)+48;
		artfilename[5] = ((art_short(k)/100)%10)+48;
	fil=kopen4load(artfilename,0);
	if(fil!=-1)goto art_read_file;
art_loop_check:
	if(art_short(k) != numtilefiles)goto art_next_file;

	clearbuf((long)(&gotpic[0]),(long)((MAXTILES+31)>>5),0L);

	cachesize = max(artsize,1048576);
	while ((pic = (char *)kmalloc(cachesize)) == NULL)
	{
		cachesize -= 65536L;
		if (cachesize < 65536) return(-1);
	}
	initcache((((unsigned long)pic)+15)&0xfffffff0,(cachesize-((-((unsigned long)pic))&15))&0xfffffff0);

	for(i=0;i<MAXTILES;i++)
	{
		j = 15;
		while ((j > 1) && (pow2long[j] > art_size(tilesizx,i))) j--;
		picsiz[i] = ((char)j);
		j = 15;
		while ((j > 1) && (pow2long[j] > art_size(tilesizy,i))) j--;
		picsiz[i] += ((char)(j<<4));
	}

	artfil = -1;
	artfilnum = -1;
	artfilplc = 0L;

	return(0);
art_read_file:

			kread(fil,&artversion,4);
			if (artversion != 1) return(-1);
			kread(fil,&numtiles,4);
			kread(fil,&localtilestart,4);
			kread(fil,&localtileend,4);
			kread(fil,&tilesizx[localtilestart],(localtileend-localtilestart+1)<<1);
			kread(fil,&tilesizy[localtilestart],(localtileend-localtilestart+1)<<1);
			kread(fil,&picanm[localtilestart],(localtileend-localtilestart+1)<<2);

			offscount = 4+4+4+4+((localtileend-localtilestart+1)<<3);
			for(i=localtilestart;i<=localtileend;i++)
			{
				tilefilenum[i] = k;
				tilefileoffs[i] = offscount;
				dasiz = (long)(art_size(tilesizx,i)*art_size(tilesizy,i));
				offscount += dasiz;
				artsize += ((dasiz+15)&0xfffffff0);
			}
			kclose(fil);

			numtilefiles++;

	goto art_loop_check;
}

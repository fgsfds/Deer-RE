/* Adapted from Ken Silverman's ENGINE.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
#define MAXTILES 9216
#define SEEK_CUR 1
#define tile_size(a,i) ((*(long *)((char *)&a[i]-2))>>16)
typedef char tile_long_is_32[(sizeof(long)==4)?1:-1];
typedef char tile_char_is_unsigned[(((char)255)==255)?1:-1];
extern short tilesizx[MAXTILES],tilesizy[MAXTILES];
extern char tilefilenum[MAXTILES],walock[MAXTILES],picsiz[MAXTILES];
extern long waloff[MAXTILES],tilefileoffs[MAXTILES],picanm[MAXTILES],pow2long[];
extern long artfil,artfilnum,artfilplc;
extern char artfilename[20],cachedebug;
extern const char tile_debug_format[];
void kclose(long);
#pragma aux kclose modify exact [eax]
long kopen4load(const char *,long);
#pragma aux kopen4load modify exact [eax edx]
long kread(long,void *,long);
#pragma aux kread modify exact [eax ebx edx]
long klseek(long,long,long);
#pragma aux klseek modify exact [eax ebx edx]
void allocache(void *,long,void *);
#pragma aux allocache modify exact [eax ebx edx]
void faketimerhandler(void);
#pragma aux faketimerhandler modify exact [eax]
int __cdecl tile_printf(const char *,...);
#pragma aux (__cdecl) tile_printf modify exact [eax]
void loadtile(short);
#pragma aux loadtile modify exact [eax]
void loadtile (short tilenume)
{
	char *ptr;
	long i, dasiz;

	if ((unsigned)tilenume >= (unsigned)MAXTILES) return;
	dasiz = tile_size(tilesizx,tilenume)*tile_size(tilesizy,tilenume);
	if (dasiz <= 0) return;

	i = tilefilenum[tilenume];
	if (i != artfilnum)
	{
		if (artfil != -1) kclose(artfil);
		artfilnum = i;
		artfilplc = 0L;

		artfilename[7] = (i%10)+48;
		artfilename[6] = ((i/10)%10)+48;
		artfilename[5] = ((i/100)%10)+48;
		artfil = kopen4load(artfilename,0);
		faketimerhandler();
	}

	if (cachedebug) tile_printf(tile_debug_format,(long)tilenume);

	if (waloff[tilenume] == 0)
	{
		walock[tilenume] = 199;
		allocache(&waloff[tilenume],dasiz,&walock[tilenume]);
	}

	if (artfilplc != tilefileoffs[tilenume])
	{
		klseek(artfil,tilefileoffs[tilenume]-artfilplc,SEEK_CUR);
		faketimerhandler();
	}
	ptr = (char *)waloff[tilenume];
	kread(artfil,ptr,dasiz);
	faketimerhandler();
	artfilplc = tilefileoffs[tilenume]+dasiz;
}

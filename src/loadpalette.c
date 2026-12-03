/* Adapted from Ken Silverman's ENGINE.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
#define NULL ((void *)0)
#define MAXPALOOKUPS 256
#define min(a,b) (((a)<(b))?(a):(b))
#define max(a,b) (((a)>(b))?(a):(b))
#define mulscale10(a,b) (((a)*(b))>>10)
#define palette_count ((*(long *)((char *)&numpalookups-2))>>16)
typedef char palette_long_is_32[(sizeof(long)==4)?1:-1];
typedef char palette_char_is_unsigned[(((char)255)==255)?1:-1];
extern char tablesloaded,paletteloaded,vidoption,permanentlock;
extern char palette[768],textfont[1024],smalltextfont[1024],britable[1024];
extern const char tables_path[],palette_path[];
extern short sintable[2048],radarang[1280],numpalookups;
extern long reciptable[2048],globalpal;
extern char *palookup[256],*transluc,*globalpalwritten;
void initksqrt(void);
#pragma aux initksqrt modify exact [eax]
long kopen4load(const char *,long);
#pragma aux kopen4load modify exact [eax edx]
long kread(long,void *,long);
#pragma aux kread modify exact [eax ebx edx]
void kclose(long);
#pragma aux kclose modify exact [eax]
void *kmalloc(unsigned long);
#pragma aux kmalloc modify exact [eax]
void allocache(void *,long,void *);
#pragma aux allocache modify exact [eax ebx edx]
void setpalookupaddress(char *);
#pragma aux setpalookupaddress modify exact []
void fixtransluscence(char *);
#pragma aux fixtransluscence modify exact []
void initfastcolorlookup(long,long,long);
#pragma aux initfastcolorlookup modify exact [eax ebx edx]
void loadpalette(void);
#pragma aux loadpalette modify exact [eax]
void loadpalette(void)
{
	long i, j, k, dist, fil;
	char *ptr;

	if (paletteloaded != 0) return;
	if ((fil = kopen4load(palette_path,0)) == -1) return;

	kread(fil,palette,768);
	kread(fil,&numpalookups,2);

	if ((palookup[0] = (char *)kmalloc(palette_count<<8)) == NULL)
		allocache(&palookup[0],palette_count<<8,&permanentlock);
	if ((transluc = (char *)kmalloc(65536L)) == NULL)
		allocache(&transluc,65536,&permanentlock);

	globalpalwritten = palookup[0]; globalpal = 0;
	setpalookupaddress(globalpalwritten);

	fixtransluscence(transluc);

	kread(fil,palookup[globalpal],palette_count<<8);
	kread(fil,transluc,65536);
	kclose(fil);

	initfastcolorlookup(30L,59L,11L);

	paletteloaded = 1;

	if (vidoption == 6)
	{
		for(k=0;k<MAXPALOOKUPS;k++)
			if (palookup[k] != NULL)
				for(i=0;i<256;i++)
				{
					dist = palette[i*3]*3+palette[i*3+1]*5+palette[i*3+2]*2;
					ptr = (char *)(palookup[k]+i);
					for(j=0;j<32;j++)
						ptr[j<<8] = (char)min(max(mulscale10(dist,32-j),0),15);
				}

		if (transluc != NULL)
		{
			for(i=0;i<16;i++)
				for(j=0;j<16;j++)
					transluc[(i<<8)+j] = ((i+j+1)>>1);
		}
	}
}

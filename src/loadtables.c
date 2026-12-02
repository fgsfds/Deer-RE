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
void loadtables(void);
#pragma aux loadtables modify exact [eax]
void loadtables(void)
{
	long i, fil;

	if (tablesloaded == 0)
	{
		initksqrt();

		for(i=0;i<2048;i++) reciptable[i] = (0x40000000UL/(i+2048))*2048UL+((0x40000000UL%(i+2048))*2048UL)/(i+2048);

		if ((fil = kopen4load(tables_path,0)) != -1)
		{
			kread(fil,sintable,2048*2);
			kread(fil,radarang,640*2);
			for(i=0;i<640;i++) radarang[1279-i] = -radarang[i];
			kread(fil,textfont,1024);
			kread(fil,smalltextfont,1024);
			kread(fil,britable,1024);
			kclose(fil);
		}
		tablesloaded = 1;
	}
}

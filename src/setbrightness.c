/* Adapted from Ken Silverman's ENGINE.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
#define NULL ((void *)0)
#define min(a,b) (((a)<(b))?(a):(b))
#define max(a,b) (((a)>(b))?(a):(b))
#define palette_count ((*(long *)((char *)&numpalookups-2))>>16)
#define mulscale16(a,b) (((a)*(b))>>16)
#define mulscale10(a,b) (((a)*(b))>>10)
#define divscale16(a,b) (((a)<<16)/(b))
typedef char palette_build_long_is_32[(sizeof(long)==4)?1:-1];
typedef char palette_build_char_is_unsigned[(((char)255)==255)?1:-1];
extern char paletteloaded,vidoption,permanentlock,palette[768],britable[16][64],tempbuf[];
extern char *palookup[256];
extern short numpalookups;
extern long qsetmode,curbrightness;
void *kmalloc(unsigned long);
#pragma aux kmalloc modify exact [eax]
void allocache(void *,long,void *);
#pragma aux allocache modify exact [eax ebx edx]
long getclosestcol(long,long,long);
#pragma aux getclosestcol modify exact [eax ebx edx]
void VBE_setPalette(long,long,char *);
#pragma aux VBE_setPalette modify exact [eax ebx edx]
void setbrightness(char,char *);
#pragma aux setbrightness modify exact [eax edx]
void setbrightness(char dabrightness, char *dapal)
{
	char *ptr;
	long i, j, k, dist, daval;

	curbrightness = min(max((long)dabrightness,0),15);

	k = 0;
	if (vidoption == 6)
	{
		for(j=0;j<16;j++)
			for(i=0;i<16;i++)
			{
				tempbuf[k++] = britable[curbrightness][j<<2];
				tempbuf[k++] = 0;
				tempbuf[k++] = britable[curbrightness][i<<2];
				tempbuf[k++] = 0;
			}
	}
	else
	{
		for(i=0;i<256;i++)
		{
			tempbuf[k++] = britable[curbrightness][dapal[i*3+2]];
			tempbuf[k++] = britable[curbrightness][dapal[i*3+1]];
			tempbuf[k++] = britable[curbrightness][dapal[i*3+0]];
			tempbuf[k++] = 0;
		}
	}

	VBE_setPalette(0,256,tempbuf);
}

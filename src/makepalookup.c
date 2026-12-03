/* Adapted from Ken Silverman's ENGINE.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
#define color_byte(v) ((*(long *)((char *)&(v)-3))>>24)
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
void makepalookup(long,char *,signed char,signed char,signed char,char);
#pragma aux makepalookup modify exact [eax ebx ecx edx]
void makepalookup(long palnum, char *remapbuf, signed char r, signed char g, signed char b, char dastat)
{
	long i, j, dist, palscale;
	char *ptr, *ptr2;

	if (paletteloaded == 0) return;

	if (palookup[palnum] == NULL)
	{
			//Allocate palookup buffer
		if ((palookup[palnum] = (char *)kmalloc(palette_count<<8)) == NULL)
			allocache(&palookup[palnum],palette_count<<8,&permanentlock);
	}

	if (dastat == 0) return;
	if ((color_byte(r)|color_byte(g)|color_byte(b)|63) != 63) return;

	if ((color_byte(r)|color_byte(g)|color_byte(b)) == 0)
	{
		for(i=0;i<256;i++)
		{
			ptr = (char *)(palookup[0]+remapbuf[i]);
			ptr2 = (char *)(palookup[palnum]+i);
			for(j=0;j<palette_count;j++)
				{ *ptr2 = *ptr; ptr += 256; ptr2 += 256; }
		}
	}
	else
	{
		ptr2 = (char *)palookup[palnum];
		for(i=0;i<palette_count;i++)
		{
			palscale = divscale16(i,numpalookups);
			for(j=0;j<256;j++)
			{
				ptr = (char *)&palette[remapbuf[j]*3];
				*ptr2++ = getclosestcol((long)ptr[0]+mulscale16(color_byte(r)-ptr[0],palscale),
												(long)ptr[1]+mulscale16(color_byte(g)-ptr[1],palscale),
												(long)ptr[2]+mulscale16(color_byte(b)-ptr[2],palscale));
			}
		}
	}

	if ((vidoption == 6) && (qsetmode == 200))
	{
		for(i=0;i<256;i++)
		{
			dist = palette[i*3]*3+palette[i*3+1]*5+palette[i*3+2]*2;
			ptr = (char *)(palookup[palnum]+i);
			for(j=0;j<32;j++)
				ptr[j<<8] = (char)min(max(mulscale10(dist,32-j),0),15);
		}
	}
}

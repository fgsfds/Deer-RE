/* Adapted from Ken Silverman's ENGINE.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char render_clear_long_is_32[(sizeof(long)==4)?1:-1];
typedef char render_clear_char_is_unsigned[(((char)255)==255)?1:-1];
extern long qsetmode,windowx1,windowx2,windowy1,windowy2,frameplace,ylookup[],numpages,activepage,imageSize,xdim,ydim;
extern char vidoption,*screen;
void faketimerhandler(void);
#pragma aux faketimerhandler modify exact [eax]
void setactivepage(long);
#pragma aux setactivepage modify exact [eax]
#define drawpixel(p,c) (*(char *)(p)=(char)(c))
#define readpixel(p) (*(char *)(p))
/* Keep the reference alignment and byte/word/DWORD pattern for any color. */
#pragma aux clearbuf =\
	"rep stosd",\
	parm [edi][ecx][eax]\
	modify exact [edi ecx]\

#pragma aux clearbufbyte =\
	"cmp ecx, 4",\
	"jae longcopy",\
	"test cl, 1",\
	"jz preskip",\
	"stosb",\
	"preskip: shr ecx, 1",\
	"rep stosw",\
	"jmp endit",\
	"longcopy: test edi, 1",\
	"jz skip1",\
	"stosb",\
	"dec ecx",\
	"skip1: test edi, 2",\
	"jz skip2",\
	"stosw",\
	"sub ecx, 2",\
	"skip2: mov ebx, ecx",\
	"shr ecx, 2",\
	"rep stosd",\
	"test bl, 2",\
	"jz skip3",\
	"stosw",\
	"skip3: test bl, 1",\
	"jz endit",\
	"stosb",\
	"endit:",\
	parm [edi][ecx][eax]\
	modify [ebx]\

void clearview(long);
#pragma aux clearview modify exact [eax]
void clearview(long dacol)
{
	long i, p, y, x1, x2, dx;
	char *ptr;

	if (qsetmode != 200) return;

	dx = windowx2-windowx1+1;
	dacol=(long)((unsigned long)dacol+((unsigned long)dacol<<8)); dacol=(long)((unsigned long)dacol+((unsigned long)dacol<<16));
	if (vidoption == 6)
	{
		p = (long)screen+ylookup[windowy1]+windowx1;
		for(y=windowy1;y<=windowy2;y++)
		{
			clearbufbyte(p,dx,dacol);
			clearbufbyte(p+65536,dx,dacol);
			p += ylookup[1];
		}
		faketimerhandler();
		return;
	}
	p = frameplace+ylookup[windowy1]+windowx1;
	for(y=windowy1;y<=windowy2;y++)
		{ clearbufbyte(p,dx,dacol); p += ylookup[1]; }
	faketimerhandler();
}

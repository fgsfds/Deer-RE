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

void clearallviews(long);
#pragma aux clearallviews modify exact [eax]
void clearallviews(long dacol)
{
	long i;

	if (qsetmode != 200) return;
	dacol=(long)((unsigned long)dacol+((unsigned long)dacol<<8)); dacol=(long)((unsigned long)dacol+((unsigned long)dacol<<16));

	switch(vidoption)
	{
		case 1:
			for(i=0;i<numpages;i++)
			{
				setactivepage(i);
				clearbufbyte(frameplace,imageSize,0L);
			}
			setactivepage(activepage);
		case 2:
			clearbuf(frameplace,((long)((unsigned long)xdim*(unsigned long)ydim))>>2,0L);
			break;
		case 6:
			clearbuf(screen,128000L>>2,dacol);
			break;
	}
	faketimerhandler();
}

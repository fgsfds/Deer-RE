/* Adapted from Ken Silverman's ENGINE.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char draw2d_long_is_32[(sizeof(long)==4)?1:-1];
typedef char draw2d_char_is_unsigned[(((char)255)==255)?1:-1];
extern long wx1,wx2,wy1,wy2,frameplace,ylookup[];
extern short startumost[],startdmost[];
extern char *palookup[];
extern char textfont[],smalltextfont[],pow2char[];
void printext256(long xpos, long ypos, short col, short backcol, char name[82], char fontsize);
#pragma aux printext256 modify exact [eax ebx ecx edx]
void printext256(long xpos, long ypos, short col, short backcol, char name[82], char fontsize)
{
	long stx, i, x, y, charxsiz;
	char *fontptr, *letptr, *ptr;

	stx = xpos;

	if (fontsize) { fontptr = smalltextfont; charxsiz = 4; }
				else { fontptr = textfont; charxsiz = 8; }

	for(i=0;name[i];i++)
	{
		letptr = &fontptr[name[i]<<3];
		ptr = (char *)(ylookup[ypos+7]+(stx-fontsize)+frameplace);
		for(y=7;y>=0;y--)
		{
			for(x=charxsiz-1;x>=0;x--)
			{
				if (letptr[y]&pow2char[7-fontsize-x])
					ptr[x] = (char)col;
				else if (backcol >= 0)
					ptr[x] = (char)backcol;
			}
			ptr -= ylookup[1];
		}
		stx += charxsiz;
	}
}

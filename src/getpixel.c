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
char *pixel_address(long);
#pragma aux pixel_address = parm [edi] value [edi] modify exact []
long pixel_color(long);
#pragma aux pixel_color = parm [eax] value [eax] modify exact []
#define drawpixel(p,c) (*pixel_address(p)=(char)pixel_color(c))
#define readpixel(p) (*pixel_address(p))
/* Keep the reference alignment and byte/word/DWORD pattern for any color. */
#define clearbufbyte(p,n,v) {unsigned long clear_n=(unsigned long)(n),clear_v=(unsigned long)(v),clear_t;char *clear_p=(char *)(p);if(clear_n<4){if(clear_n&1){*clear_p++=(char)clear_v;}clear_n>>=1;while(clear_n--){*(unsigned short *)clear_p=(unsigned short)clear_v;clear_p+=2;}}else{if((unsigned long)clear_p&1){*clear_p++=(char)clear_v;--clear_n;}if((unsigned long)clear_p&2){*(unsigned short *)clear_p=(unsigned short)clear_v;clear_p+=2;clear_n-=2;}clear_t=clear_n;clear_n>>=2;while(clear_n--){*(unsigned long *)clear_p=clear_v;clear_p+=4;}if(clear_t&2){*(unsigned short *)clear_p=(unsigned short)clear_v;clear_p+=2;}if(clear_t&1)*clear_p=(char)clear_v;}}
#define clearbuf(p,n,v) {unsigned long clear_n=(unsigned long)(n),clear_v=(unsigned long)(v);unsigned long *clear_p=(unsigned long *)(p);while(clear_n--)*clear_p++=clear_v;}
char getpixel(long,long);
#pragma aux getpixel modify exact [eax edx]
char getpixel(long x, long y)
{
	return(readpixel(ylookup[y]+x+frameplace));
}

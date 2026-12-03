/* Adapted from Ken Silverman's ENGINE.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char engine_init_long_is_32[(sizeof(long)==4)?1:-1];
extern long dommxoverlay,xyaspect,parallaxyoffs,parallaxyscale;
extern short pskyoff[],pskybits,searchit,searchstat,pointhighlight,linehighlight,highlightcnt;
extern char parallaxtype,showinvisibility,paletteloaded,automapping;
extern long lowrecip[],voxoff[512][5],voxlock[512][5],palookup[];
extern long waloff[],show2dsector[],show2dsprite[],show2dwall[];
extern long validmodecnt,totalclock,visibility,parallaxvisibility;
void mmxoverlay(void);
#pragma aux mmxoverlay parm [] modify exact [eax ebx ecx edx]
void loadtables(void);
#pragma aux loadtables parm [] modify exact [eax]
void loadpalette(void);
#pragma aux loadpalette parm [] modify exact [eax]
void clearbuf(void *,long,long);
#pragma aux clearbuf = "rep stosd" parm [edi][ecx][eax] modify exact [edi ecx]
void initengine(void);
#pragma aux initengine parm [] modify exact [eax]
void initengine(void)
{
    long i,j;
    if(dommxoverlay) goto overlay;
after_overlay:
    loadtables();
    xyaspect=-1;
    pskyoff[0]=0;pskybits=0;
    parallaxtype=2;parallaxyoffs=0;parallaxyscale=65536;
    showinvisibility=0;
    i=1;do {lowrecip[i]=((1L<<24)-1)/i;i++;} while(i<1024);
    i=0;do {j=0;do {voxoff[i][j]=0;voxlock[i][j]=200;j++;} while(j<5);i++;} while(i<512);
    paletteloaded=0;
    searchit=0;searchstat=-1;
    i=0;do {palookup[i]=0;i++;} while(i<256);
    clearbuf(waloff,9216,0);
    clearbuf(show2dsector,32,0);
    clearbuf(show2dsprite,128,0);
    clearbuf(show2dwall,256,0);
    automapping=0;validmodecnt=0;
    pointhighlight=-1;linehighlight=-1;highlightcnt=0;
    totalclock=0;visibility=512;parallaxvisibility=512;
    loadpalette();return;
overlay:
    mmxoverlay();goto after_overlay;
}

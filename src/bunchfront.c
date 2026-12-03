/* Adapted from Ken Silverman's ENGINE.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
#pragma pack(push,1)
typedef struct
{
	short wallptr, wallnum;
	long ceilingz, floorz;
	short ceilingstat, floorstat;
	short ceilingpicnum, ceilingheinum;
	signed char ceilingshade;
	char ceilingpal, ceilingxpanning, ceilingypanning;
	short floorpicnum, floorheinum;
	signed char floorshade;
	char floorpal, floorxpanning, floorypanning;
	char visibility, filler;
	short lotag, hitag, extra;
} sectortype;
typedef struct
{
	long x, y;
	short point2, nextwall, nextsector, cstat;
	short picnum, overpicnum;
	signed char shade;
	char pal, xrepeat, yrepeat, xpanning, ypanning;
	short lotag, hitag, extra;
} walltype;
#pragma pack(pop)
typedef char slope_sector_size_is_40[(sizeof(sectortype)==40)?1:-1];
typedef char slope_wall_size_is_32[(sizeof(walltype)==32)?1:-1];
extern sectortype sector[];
extern walltype wall[];
typedef char visibility_long_is_32[(sizeof(long)==4)?1:-1];
extern short clipsectorlist[],thewall[],bunchfirst[],bunchlast[],p2[];
extern long xb1[],xb2[],globalposx,globalposy;
#define visibility_short(v) ((*(long *)((char *)&(v)-2))>>16)
void getzsofslope(short,long,long,long *,long *);
#pragma aux getzsofslope modify exact [eax ebx ecx edx]
int wallfront(long,long);
#pragma aux wallfront modify exact [eax edx]
int bunchfront (long b1, long b2);
#pragma aux bunchfront modify exact [eax edx]
int bunchfront (long b1, long b2)
{
	long x1b1, x2b1, x1b2, x2b2, b1f, b2f, i;

	b1f = visibility_short(bunchfirst[b1]); x1b1 = xb1[b1f]; x2b2 = xb2[visibility_short(bunchlast[b2])]+1;
	if (x1b1 >= x2b2) return(-1);
	b2f = visibility_short(bunchfirst[b2]); x1b2 = xb1[b2f]; x2b1 = xb2[visibility_short(bunchlast[b1])]+1;
	if (x1b2 >= x2b1) return(-1);

	if (x1b1 >= x1b2)
	{
		for(i=b2f;xb2[i]<x1b1;i=visibility_short(p2[i]));
		return(wallfront(b1f,i));
	}
	for(i=b1f;xb2[i]<x1b2;i=visibility_short(p2[i]));
	return(wallfront(i,b2f));
}

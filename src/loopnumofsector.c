/* Adapted from Ken Silverman's ENGINE.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
/* Preserve the original DWORD reads and signed high-half extraction. */
#define wide_field(a,i,f) ((*(long *)((char *)&(a)[i].f-2))>>16)
#define wide_short(v) ((*(long *)((char *)&(v)-2))>>16)
#define MAXWALLS 8192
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
extern sectortype sector[];
extern walltype wall[];
extern short numwalls,numsectors;
typedef char sector_size_is_40[(sizeof(sectortype)==40)?1:-1];
typedef char wall_size_is_32[(sizeof(walltype)==32)?1:-1];
long loopnumofsector(short sectnum, short wallnum);
#pragma aux loopnumofsector modify exact [eax edx]
long loopnumofsector(short sectnum, short wallnum)
{
	long i, numloops, startwall, endwall;

	numloops = 0;
	startwall = wide_field(sector,sectnum,wallptr);
	endwall = startwall + wide_field(sector,sectnum,wallnum);
	for(i=startwall;i<endwall;i++)
	{
		if (i == wallnum) return(numloops);
		if (wide_field(wall,i,point2) < i) numloops++;
	}
	return(-1);
}

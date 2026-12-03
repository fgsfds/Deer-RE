/* Adapted from Ken Silverman's ENGINE.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
#define wide_field(a,i,f) ((*(long *)((char *)&(a)[i].f-2))>>16)
#define wide_short(v) ((*(long *)((char *)&(v)-2))>>16)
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
extern short numwalls;
typedef char wall_order_sector_size[(sizeof(sectortype)==40)?1:-1];
typedef char wall_order_wall_size[(sizeof(walltype)==32)?1:-1];
void *wall_copy(void *,const void *,unsigned long);
#pragma aux wall_copy modify exact [eax]
long loopnumofsector(short,short);
#pragma aux loopnumofsector modify exact [eax edx]
void setfirstwall(short,short);
#pragma aux setfirstwall modify exact [eax edx]
void setfirstwall(short sectnum, short newfirstwall)
{
	long i, j, k, numwallsofloop;
	long startwall, endwall, danumwalls, dagoalloop;

	startwall = wide_field(sector,sectnum,wallptr);
	danumwalls = wide_field(sector,sectnum,wallnum);
	endwall = startwall+danumwalls;
	if ((newfirstwall < startwall) || (newfirstwall >= startwall+danumwalls)) return;
	for(i=0;i<danumwalls;i++)
		wall_copy(&wall[i+wide_short(numwalls)],&wall[i+startwall],sizeof(walltype));

	numwallsofloop = 0;
	i = newfirstwall;
	do
	{
		numwallsofloop++;
		i = wide_field(wall,i,point2);
	} while (i != newfirstwall);

		//Put correct loop at beginning
	dagoalloop = loopnumofsector(sectnum,newfirstwall);
	if (dagoalloop > 0)
	{
		j = 0;
		while (loopnumofsector(sectnum,j+startwall) != dagoalloop) j++;
		for(i=0;i<danumwalls;i++)
		{
			k = i+j; if (k >= danumwalls) k -= danumwalls;
			wall_copy(&wall[startwall+i],&wall[wide_short(numwalls)+k],sizeof(walltype));

			wall[startwall+i].point2 += danumwalls-startwall-j;
			if (wide_field(wall,startwall+i,point2) >= danumwalls)
				wall[startwall+i].point2 -= danumwalls;
			wall[startwall+i].point2 += startwall;
		}
		newfirstwall += danumwalls-j;
		if (newfirstwall >= startwall+danumwalls) newfirstwall -= danumwalls;
	}

	for(i=0;i<numwallsofloop;i++)
		wall_copy(&wall[i+wide_short(numwalls)],&wall[i+startwall],sizeof(walltype));
	for(i=0;i<numwallsofloop;i++)
	{
		k = i+newfirstwall-startwall;
		if (k >= numwallsofloop) k -= numwallsofloop;
		wall_copy(&wall[startwall+i],&wall[wide_short(numwalls)+k],sizeof(walltype));

		wall[startwall+i].point2 += numwallsofloop-newfirstwall;
		if (wide_field(wall,startwall+i,point2) >= numwallsofloop)
			wall[startwall+i].point2 -= numwallsofloop;
		wall[startwall+i].point2 += startwall;
	}

	for(i=startwall;i<endwall;i++)
		if (wall[i].nextwall >= 0) wall[wide_field(wall,i,nextwall)].nextwall = i;
}

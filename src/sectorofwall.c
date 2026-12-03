/* Adapted from Ken Silverman's ENGINE.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
/* Preserve the original DWORD reads and signed high-half extraction. */
#define wide_field(a,i,f) ((*(volatile long *)((char *)&(a)[i].f-2))>>16)
#define wide_short(v) ((*(volatile long *)((char *)&(v)-2))>>16)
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
long sectorofwall(short theline);
#pragma aux sectorofwall modify exact [eax]
long sectorofwall(short theline) {
 long i,j,gap;
 if(theline<0 || theline>=wide_short(numwalls)) goto invalid_wall;
 i=wide_field(wall,theline,nextwall);
 if(i<0) goto search_sector;
 return wide_field(wall,i,nextsector);
invalid_wall:return -1;
search_sector:
 gap=wide_short(numsectors)>>1;i=gap;
search_test:
 if(gap>1) goto search_step;
 while(wide_field(sector,i,wallptr)>theline) --i;
 goto search_end;
search_step:
 j=wide_field(sector,i,wallptr);gap>>=1;
 if(j<theline) i+=gap;else i-=gap;
 goto search_test;
search_end:
 while(wide_field(sector,i,wallnum)+wide_field(sector,i,wallptr)<=theline) ++i;
 return i;
}

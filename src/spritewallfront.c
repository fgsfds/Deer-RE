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
typedef struct
{
	long x, y, z;
	short cstat, picnum;
	signed char shade;
	char pal, clipdist, filler;
	unsigned char xrepeat, yrepeat;
	signed char xoffset, yoffset;
	short sectnum, statnum;
	short ang, owner, xvel, yvel, zvel;
	short lotag, hitag, extra;
} spritetype;
#pragma pack(pop)
typedef char mask_long_is_32[(sizeof(long)==4)?1:-1];
typedef char mask_sprite_size_is_44[(sizeof(spritetype)==44)?1:-1];
extern walltype wall[];
#define mask_short(v) ((*(long *)((char *)&(v)-2))>>16)
long spritewallfront(spritetype *,long);
#pragma aux spritewallfront modify exact [eax edx]
long spritewallfront (spritetype *s, long w);
#pragma aux spritewallfront modify exact [eax edx]
#define SLOPE_PRODUCT(h,l,a,b) {unsigned long pa=(unsigned long)(a),pb=(unsigned long)(b),pt,pw0,pw1,pw2;pt=(pa&65535UL)*(pb&65535UL);pw0=pt&65535UL;pt=(pa>>16)*(pb&65535UL)+(pt>>16);pw1=pt&65535UL;pw2=pt>>16;pt=(pa&65535UL)*(pb>>16)+pw1;(h)=(pa>>16)*(pb>>16)+pw2+(pt>>16);(l)=(pt<<16)+pw0;if((long)pa<0)(h)-=pb;if((long)pb<0)(h)-=pa;}
long spritewallfront (spritetype *s, long w)
{
	walltype *wal;
	long x1, y1;

	wal = &wall[w]; x1 = wal->x; y1 = wal->y;
	wal = &wall[mask_short(wal->point2)];
	{unsigned long ah,al,bh,bl,lo,hi;SLOPE_PRODUCT(ah,al,wal->x-x1,s->y-y1);SLOPE_PRODUCT(bh,bl,-(s->x-x1),wal->y-y1);lo=al+bl;hi=ah+bh+(lo<al);return (long)hi>=0;}
}
